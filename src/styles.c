#include "fsa.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

void fsa_apply_op(FsaSoup *s, uint32_t ci, const FsaVerbOp *op, int32_t scale);

/* Seed catalog from docs/STYLES.csv. Combinations are not stored.
   Status: 2 a dedicated code path, 1 numeric params enter the generic mix,
   0 the id can be referenced and that is all. */

typedef struct {
    char id[12];
    uint8_t family;
    uint8_t status;
    uint16_t op_row; /* verb-catalog row, or 0xFFFF */
    uint32_t cp0;
    int32_t weight_q;
    uint32_t name_off;
} FsaGene;

static FsaGene *genes;
static int ngenes;
static char *filebuf;
static char *names;
static size_t name_used, name_cap;

static int fam_code(const char *s) {
    static const char *names[] = {
        "art styles", "media and", "render modes", "genres and", "color models",
        "light and", "textures and", "glyphs and", "body shape", "movement and",
        "change processes"
    };
    for (int i = 0; i < 11; i++) if (strncmp(s, names[i], strlen(names[i])) == 0) return i;
    return 0;
}

static int csv_field(const char **p, char *out, int cap) {
    const char *s = *p;
    int n = 0;
    if (*s == '"') {
        s++;
        while (*s) {
            if (*s == '"') {
                if (s[1] == '"') { if (n < cap - 1) out[n++] = '"'; s += 2; continue; }
                s++;
                break;
            }
            if (n < cap - 1) out[n++] = *s;
            s++;
        }
    } else {
        while (*s && *s != ',' && *s != '\n' && *s != '\r') {
            if (n < cap - 1) out[n++] = *s;
            s++;
        }
    }
    out[n] = 0;
    if (*s == ',') s++;
    *p = s;
    return 1;
}

static int parse_u(const char *s, uint32_t *o) {
    if (!s || s[0] != 'U' || s[1] != '+') return 0;
    unsigned v = 0;
    if (sscanf(s + 2, "%x", &v) != 1) return 0;
    *o = v;
    return 1;
}

static int find_op_row(const char *name) {
    const char *b = strchr(name, '[');
    if (!b || strlen(b) < 6) return -1;
    char id[8];
    if (!(isupper((unsigned char)b[1]) && isupper((unsigned char)b[2]) &&
          isdigit((unsigned char)b[3]) && isdigit((unsigned char)b[4]) && isdigit((unsigned char)b[5])))
        return -1;
    memcpy(id, b + 1, 5);
    id[5] = 0;
    int n = fsa_catalog_count();
    for (int i = 0; i < n; i++) {
        const FsaCatOp *op = fsa_catalog_at(i);
        if (op && strcmp(op->id, id) == 0) return i;
    }
    return -1;
}

static int dedicated(const char *name, const char *sub, const char *desc, int family, uint32_t *cp, int *op) {
    *cp = 0;
    *op = -1;
    if (strncmp(sub, "Unicode block", 13) == 0 || strncmp(name, "Block:", 6) == 0) {
        const char *u = strstr(desc, "U+");
        if (u && parse_u(u, cp)) return FSA_GENE_IMPL;
    }
    int row = find_op_row(name);
    if (row >= 0) { *op = row; return FSA_GENE_IMPL; }
    static const char *hit[] = {
        "OKLCH", "OKLab", "Blackbody", "Gray-Scott", "Reaction-diffusion",
        "Iridescence", "Roughness", "Metallic", "Subsurface", "Translucen",
        "Fluorescence", "Sparkle", "Shimmer", "Refraction", "Caustic", "Bloom",
        "Chromatic", "Supershape", "Metaball", "Wireframe", "Voxel", "Signed distance",
        0
    };
    for (int i = 0; hit[i]; i++) if (strstr(name, hit[i])) return FSA_GENE_IMPL;
    if (family == 10) {
        static const char *proc[] = {
            "prune", "morph", "adopt", "graft", "mutate", "die", "death",
            "duplicate", "emerge", "delete", 0
        };
        char low[96];
        int n = 0;
        for (; name[n] && n < 95; n++) low[n] = (char)tolower((unsigned char)name[n]);
        low[n] = 0;
        for (int i = 0; proc[i]; i++) if (strcmp(low, proc[i]) == 0) return FSA_GENE_IMPL;
        return FSA_GENE_NAME;
    }
    return FSA_GENE_PARAM;
}

static uint32_t intern(const char *s) {
    size_t n = strlen(s) + 1;
    if (name_used + n > name_cap) {
        size_t nc = name_cap ? name_cap * 2 : 1 << 20;
        while (nc < name_used + n) nc *= 2;
        char *p = (char *)realloc(names, nc);
        if (!p) return 0;
        names = p;
        name_cap = nc;
    }
    uint32_t off = (uint32_t)name_used;
    memcpy(names + name_used, s, n);
    name_used += n;
    return off;
}

int fsa_style_load(const char *path) {
    if (ngenes > 0) return ngenes;
    fsa_catalog_load(0);
    const char *tryv[3];
    int nt = 0;
    if (path) tryv[nt++] = path;
    tryv[nt++] = "docs/STYLES.csv";
    FILE *fp = 0;
    for (int i = 0; i < nt && !fp; i++) fp = fopen(tryv[i], "rb");
    if (!fp) return -1;
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 0 || sz > 40000000) { fclose(fp); return -1; }
    filebuf = (char *)malloc((size_t)sz + 1);
    if (!filebuf) { fclose(fp); return -1; }
    size_t rd = fread(filebuf, 1, (size_t)sz, fp);
    fclose(fp);
    filebuf[rd] = 0;
    const char *p = filebuf;
    while (*p && *p != '\n') p++;
    if (*p == '\n') p++;
    genes = (FsaGene *)calloc(30000, sizeof(FsaGene));
    if (!genes) return -1;
    while (*p && ngenes < 30000) {
        if (*p == '\n' || *p == '\r') { p++; continue; }
        char f[8][240];
        for (int i = 0; i < 8; i++) csv_field(&p, f[i], 240);
        while (*p && *p != '\n') p++;
        if (*p == '\n') p++;
        FsaGene *g = &genes[ngenes];
        {
            size_t k = 0;
            while (k + 1 < sizeof g->id && f[0][k]) {
                g->id[k] = f[0][k];
                k++;
            }
            g->id[k] = 0;
        }
        g->family = (uint8_t)fam_code(f[1]);
        g->name_off = intern(f[3]);
        uint32_t cp = 0;
        int op = -1;
        g->status = (uint8_t)dedicated(f[3], f[2], f[4], g->family, &cp, &op);
        g->cp0 = cp;
        g->op_row = op >= 0 ? (uint16_t)op : 0xFFFFu;
        g->weight_q = 32768;
        ngenes++;
    }
    return ngenes;
}

int fsa_style_count(void) { return ngenes; }
int fsa_style_status(int index) {
    if (index < 0 || index >= ngenes) return -1;
    return genes[index].status;
}
const char *fsa_style_id(int index) {
    if (index < 0 || index >= ngenes) return "";
    return genes[index].id;
}
int fsa_style_find_id(const char *id) {
    for (int i = 0; i < ngenes; i++) if (strcmp(genes[i].id, id) == 0) return i;
    return -1;
}
void fsa_style_status_counts(int *impl, int *param, int *name_only) {
    int a = 0, b = 0, c = 0;
    for (int i = 0; i < ngenes; i++) {
        if (genes[i].status == FSA_GENE_IMPL) a++;
        else if (genes[i].status == FSA_GENE_PARAM) b++;
        else c++;
    }
    if (impl) *impl = a;
    if (param) *param = b;
    if (name_only) *name_only = c;
}

int32_t fsa_mix_blend(const int32_t *v, const int32_t *w, int n) {
    if (!v || !w || n <= 0) return 0;
    int64_t acc = 0, sw = 0;
    for (int i = 0; i < n; i++) {
        int32_t wi = w[i] < 0 ? 0 : w[i];
        acc += (int64_t)v[i] * wi;
        sw += wi;
    }
    if (sw <= 0) return v[0];
    return (int32_t)(acc / sw);
}

int32_t fsa_mix_morph(int32_t a, int32_t b, int32_t t_q16) {
    if (t_q16 < 0) t_q16 = 0;
    if (t_q16 > 65536) t_q16 = 65536;
    return (int32_t)(((int64_t)a * (65536 - t_q16) + (int64_t)b * t_q16) >> 16);
}

int32_t fsa_mix_switch(int32_t energy, int32_t threshold, int32_t a, int32_t b) {
    return energy >= threshold ? b : a;
}

int32_t fsa_mix_csg(int32_t a, int32_t b, int smooth_q16) {
    int32_t mn = a < b ? a : b;
    int32_t mx = a > b ? a : b;
    if (smooth_q16 <= 0) return mn;
    int32_t d = mx - mn;
    if (d > smooth_q16) return mn;
    return mn - (int32_t)(((int64_t)(smooth_q16 - d) * (smooth_q16 - d)) / (smooth_q16 * 4 + 1));
}

static int32_t gene_L(int ix, int32_t energy) {
    if (ix < 0 || ix >= ngenes) return 0;
    if (genes[ix].status == FSA_GENE_NAME) return 0;
    if (genes[ix].status == FSA_GENE_IMPL && genes[ix].cp0) return 0;
    int32_t w = genes[ix].weight_q;
    if (strstr(names + genes[ix].name_off, "Blackbody")) {
        int t = energy < 0 ? 0 : energy;
        return 2000 + (t % 40000);
    }
    return (int32_t)(((int64_t)w * (energy > 0 ? energy : 1)) >> 16);
}

int fsa_mix_apply(FsaSoup *s, FsaSoupCreature *c, int node, int32_t *L, int32_t *C, int32_t *H) {
    if (!s || !c || node < 0 || (uint32_t)node >= c->nnode) return -1;
    FsaNode *n = &c->node[node];
    if (n->cls == FSA_NODE_MIX) {
        int32_t vs[32], ws[32];
        int m = 0;
        for (uint32_t i = 0; i < c->nnode && m < 32; i++) {
            if (c->node[i].parent == (uint32_t)node) {
                int32_t l = 0, cc = 0, h = 0;
                fsa_mix_apply(s, c, (int)i, &l, &cc, &h);
                vs[m] = l;
                ws[m] = 65536;
                m++;
                (void)cc; (void)h;
            }
        }
        int32_t out = 0;
        if (n->kind == FSA_MIX_BLEND || n->kind == FSA_MIX_STACK || n->kind == FSA_MIX_NEST)
            out = fsa_mix_blend(vs, ws, m);
        else if (n->kind == FSA_MIX_MORPH && m >= 2)
            out = fsa_mix_morph(vs[0], vs[1], c->age << 8);
        else if (n->kind == FSA_MIX_SWITCH && m >= 2)
            out = fsa_mix_switch(c->atp, 32, vs[0], vs[1]);
        else if (n->kind == FSA_MIX_CSG && m >= 2)
            out = fsa_mix_csg(vs[0], vs[1], 4096);
        else if (n->kind == FSA_MIX_ALTERNATE && m > 0)
            out = vs[(s->tick + (uint32_t)c->id) % (uint32_t)m];
        else if (n->kind == FSA_MIX_MASK && m >= 2)
            out = vs[0] > 1000 ? vs[1] : 0;
        else if (n->kind == FSA_MIX_WARP && m >= 1)
            out = vs[0] + 1024;
        else if (n->kind == FSA_MIX_DELETE)
            out = 0;
        else if (n->kind == FSA_MIX_SYMMETRY && m >= 1)
            out = vs[0];
        else if (m > 0)
            out = fsa_mix_blend(vs, ws, m);
        if (L) *L = out;
        if (C) *C = out >> 2;
        if (H) *H = out;
        return m;
    }
    int32_t v = gene_L(n->style_ix, c->atp);
    if (L) *L = v;
    if (C) *C = 8000;
    if (H) *H = n->style_ix >= 0 ? (int32_t)((n->style_ix * 97) & 65535) : 0;
    if (n->style_ix >= 0 && n->style_ix < ngenes && genes[n->style_ix].cp0 && c->nparts)
        c->parts[0].glyph = genes[n->style_ix].cp0;
    if (n->style_ix >= 0 && n->style_ix < ngenes && genes[n->style_ix].op_row != 0xFFFFu) {
        const FsaCatOp *op = fsa_catalog_at(genes[n->style_ix].op_row);
        if (op && c->atp > 0) {
            for (int k = 0; k < op->nverb; k++) {
                uint16_t w = fsa_verb_pack(op->verb[k], 1, 0, 0);
                FsaVerbOp one;
                fsa_verb_decode(w, &one);
                fsa_apply_op(s, (uint32_t)(c - s->c), &one, 65536);
            }
        }
    }
    return 1;
}
