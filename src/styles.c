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
    uint8_t action;
    uint16_t op_row; /* verb-catalog row, or 0xFFFF */
    uint32_t cp0;
    int32_t weight_q;
    int32_t rate_q;
    uint32_t name_off;
    uint32_t base_off;
} FsaGene;

enum {
    ACT_NONE = 0,
    ACT_PRUNE,
    ACT_MORPH,
    ACT_ADOPT,
    ACT_MUTATE,
    ACT_DEATH,
    ACT_EMERGE,
    ACT_HYBRID,
    ACT_DUP,
    ACT_DECAY,
    ACT_GROW,
    ACT_ADAPT,
    ACT_REACT,
    ACT_SWITCH
};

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

static int action_from_sub(const char *sub) {
    if (!sub || !sub[0]) return ACT_NONE;
    if (strstr(sub, "pruning") || strstr(sub, "separation")) return ACT_PRUNE;
    if (strstr(sub, "morph") || strstr(sub, "oscillation") || strstr(sub, "transformation")) return ACT_MORPH;
    if (strstr(sub, "adoption") || strstr(sub, "interaction")) return ACT_ADOPT;
    if (strstr(sub, "death")) return ACT_DEATH;
    if (strstr(sub, "emergence")) return ACT_EMERGE;
    if (strstr(sub, "hybrid")) return ACT_HYBRID;
    if (strstr(sub, "mutation") || strstr(sub, "evolution") || strstr(sub, "variation")) return ACT_MUTATE;
    if (strstr(sub, "decay") || strstr(sub, "loss") || strstr(sub, "destruction")) return ACT_DECAY;
    if (strstr(sub, "reproduction") || strstr(sub, "creation")) return ACT_DUP;
    if (strstr(sub, "adaptation") || strstr(sub, "regulation") || strstr(sub, "learning")) return ACT_ADAPT;
    if (strstr(sub, "reaction") || strstr(sub, "sensing") || strstr(sub, "signal")) return ACT_REACT;
    if (strstr(sub, "growth")) return ACT_GROW;
    if (strstr(sub, "state transition")) return ACT_SWITCH;
    if (strstr(sub, "change (cause)")) return ACT_MUTATE;
    if (strstr(sub, "change (undergo)")) return ACT_MORPH;
    return ACT_NONE;
}

static int action_from_base(const char *b) {
    if (!b) return ACT_NONE;
    if (!strcmp(b, "prune") || !strcmp(b, "delete") || !strcmp(b, "shed") || !strcmp(b, "moult")) return ACT_PRUNE;
    if (!strcmp(b, "morph") || !strcmp(b, "oscillate") || !strcmp(b, "pulse") || !strcmp(b, "flicker") ||
        !strcmp(b, "cycle") || !strcmp(b, "loop") || !strcmp(b, "ripple") || !strcmp(b, "rewind")) return ACT_MORPH;
    if (!strcmp(b, "adopt") || !strcmp(b, "inherit") || !strcmp(b, "compete") || !strcmp(b, "migrate")) return ACT_ADOPT;
    if (!strcmp(b, "die")) return ACT_DEATH;
    if (!strcmp(b, "emerge") || !strcmp(b, "explore") || !strcmp(b, "exploit")) return ACT_EMERGE;
    if (!strcmp(b, "hybridise") || !strcmp(b, "splice") || !strcmp(b, "swap") || !strcmp(b, "merge")) return ACT_HYBRID;
    if (!strcmp(b, "mutate") || !strcmp(b, "evolve") || !strcmp(b, "diverge") || !strcmp(b, "select")) return ACT_MUTATE;
    if (!strcmp(b, "decay") || !strcmp(b, "fade") || !strcmp(b, "forget")) return ACT_DECAY;
    if (!strcmp(b, "copy") || !strcmp(b, "reproduce") || !strcmp(b, "nest")) return ACT_DUP;
    if (!strcmp(b, "adapt") || !strcmp(b, "learn") || !strcmp(b, "remember") || !strcmp(b, "specialise")) return ACT_ADAPT;
    if (!strcmp(b, "react") || !strcmp(b, "respond") || !strcmp(b, "sense") || !strcmp(b, "signal") ||
        !strcmp(b, "attract") || !strcmp(b, "emit") || !strcmp(b, "glow") || !strcmp(b, "shimmer") ||
        !strcmp(b, "sparkle") || !strcmp(b, "glitter") || !strcmp(b, "fluoresce") || !strcmp(b, "phosphoresce") ||
        !strcmp(b, "luminesce") || !strcmp(b, "iridesce") || !strcmp(b, "diffract") || !strcmp(b, "recolour") ||
        !strcmp(b, "texture") || !strcmp(b, "mask") || !strcmp(b, "flow") || !strcmp(b, "sort") ||
        !strcmp(b, "recurse")) return ACT_REACT;
    if (!strcmp(b, "grow") || !strcmp(b, "differentiate") || !strcmp(b, "diversify")) return ACT_GROW;
    return ACT_NONE;
}

static uint32_t name_hash(const char *s) {
    uint32_t h = 5381;
    while (*s) h = h * 33u + (unsigned char)*s++;
    return h;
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
        g->rate_q = 4096;
        g->base_off = 0xFFFFFFFFu;
        g->action = 0;
        if (g->family == 10) {
            g->action = (uint8_t)action_from_sub(f[2]);
            if (!g->action) {
                const char *q = strstr(f[4], "applied to '");
                if (q) {
                    char base[80];
                    int bn = 0;
                    q += 12;
                    while (*q && *q != '\'' && bn < 79) base[bn++] = *q++;
                    base[bn] = 0;
                    if (bn) g->base_off = intern(base);
                }
            } else if (!(g->status == FSA_GENE_IMPL && (g->cp0 || g->op_row != 0xFFFFu))) {
                g->status = FSA_GENE_FAMILY;
            }
        }
        ngenes++;
    }
    {
        int slots = 65536;
        int *tab = (int *)malloc((size_t)slots * sizeof(int));
        if (tab) {
            for (int i = 0; i < slots; i++) tab[i] = -1;
            for (int i = 0; i < ngenes; i++) {
                if (!genes[i].action) continue;
                const char *nm = names + genes[i].name_off;
                uint32_t h = name_hash(nm) & (uint32_t)(slots - 1);
                for (int k = 0; k < slots; k++) {
                    int j = (int)((h + (uint32_t)k) & (uint32_t)(slots - 1));
                    if (tab[j] < 0) { tab[j] = i; break; }
                }
            }
            for (int i = 0; i < ngenes; i++) {
                if (genes[i].action || genes[i].base_off == 0xFFFFFFFFu) continue;
                const char *nm = names + genes[i].base_off;
                uint32_t h = name_hash(nm) & (uint32_t)(slots - 1);
                for (int k = 0; k < slots; k++) {
                    int j = (int)((h + (uint32_t)k) & (uint32_t)(slots - 1));
                    if (tab[j] < 0) break;
                    if (strcmp(names + genes[tab[j]].name_off, nm) == 0) {
                        genes[i].action = genes[tab[j]].action;
                        if (genes[i].status == FSA_GENE_NAME) genes[i].status = FSA_GENE_FAMILY;
                        break;
                    }
                }
                if (!genes[i].action) {
                    int act = action_from_base(nm);
                    if (act) {
                        genes[i].action = (uint8_t)act;
                        if (genes[i].status == FSA_GENE_NAME) genes[i].status = FSA_GENE_FAMILY;
                    }
                }
            }
            free(tab);
        }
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
void fsa_style_tier_counts(int *own, int *family, int *param, int *name_only) {
    int a = 0, f = 0, b = 0, c = 0;
    for (int i = 0; i < ngenes; i++) {
        if (genes[i].status == FSA_GENE_IMPL) a++;
        else if (genes[i].status == FSA_GENE_FAMILY) f++;
        else if (genes[i].status == FSA_GENE_PARAM) b++;
        else c++;
    }
    if (own) *own = a;
    if (family) *family = f;
    if (param) *param = b;
    if (name_only) *name_only = c;
}

void fsa_style_status_counts(int *impl, int *param, int *name_only) {
    int own = 0, family = 0, p = 0, n = 0;
    fsa_style_tier_counts(&own, &family, &p, &n);
    /* impl here is own physics only. Family-shared rows are not own physics. */
    if (impl) *impl = own;
    if (param) *param = p;
    if (name_only) *name_only = n + family;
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

int32_t fsa_mix_splice(int32_t a, int32_t b, int cut_bits) {
    int cut = cut_bits;
    if (cut < 0) cut = 0;
    if (cut > 31) cut = 31;
    uint32_t mask = cut == 31 ? 0xffffffffu : ((1u << cut) - 1u);
    return (int32_t)(((uint32_t)a & mask) | ((uint32_t)b & ~mask));
}

int32_t fsa_mix_part(int part, const int32_t *v, int n) {
    if (!v || n <= 0) return 0;
    if (part < 0) part = -part;
    return v[part % n];
}

int32_t fsa_mix_dup(int32_t a, int copies) {
    if (copies < 1) copies = 1;
    if (copies > 64) copies = 64;
    int64_t s = (int64_t)a * copies;
    if (s > 2147483647ll) return 2147483647;
    if (s < -2147483647ll) return -2147483647;
    return (int32_t)s;
}

int32_t fsa_mix_graft(int32_t host, int32_t donor, int shift) {
    if (shift < 0) shift = 0;
    if (shift > 16) shift = 16;
    return host + (donor >> shift);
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
        else if (n->kind == FSA_MIX_SPLICE && m >= 2)
            out = fsa_mix_splice(vs[0], vs[1], 16);
        else if (n->kind == FSA_MIX_PARTS && m >= 1) {
            int part = c->nparts ? (int)((c->id + s->tick) % c->nparts) : 0;
            out = fsa_mix_part(part, vs, m);
        } else if (n->kind == FSA_MIX_DUP && m >= 1) {
            int copies = n->nparam && n->param ? (int)n->param[0] : 2;
            out = fsa_mix_dup(vs[0], copies);
        } else if (n->kind == FSA_MIX_GRAFT && m >= 2)
            out = fsa_mix_graft(vs[0], vs[1], 4);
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

void fsa_style_tick(FsaSoup *s, FsaSoupCreature *c) {
    if (!s || !c || !c->alive || ngenes <= 0 || !c->node) return;
    for (uint32_t i = 0; i < c->nnode; i++) {
        int ix = c->node[i].style_ix;
        if (ix < 0 || ix >= ngenes || !genes[ix].action) continue;
        int32_t rate = genes[ix].rate_q;
        if (c->node[i].nparam && c->node[i].param) rate = c->node[i].param[0];
        if (rate < 0) rate = 0;
        if (rate > 65535) rate = 65535;
        uint32_t r = fsa_soup_rand(s, c->id, 80u + i);
        if ((r & 65535u) >= (uint32_t)rate) continue;
        uint8_t act = genes[ix].action;
        if (act == ACT_PRUNE && c->nnode > 1) {
            uint32_t drop = c->nnode - 1;
            if (drop == i && drop > 0) drop--;
            free(c->node[drop].param);
            c->node[drop].param = 0;
            if (drop + 1 < c->nnode) c->node[drop] = c->node[c->nnode - 1];
            c->nnode--;
        } else if (act == ACT_MUTATE && c->node[i].nparam && c->node[i].param) {
            c->node[i].param[0] += (int32_t)(r & 255u) - 128;
        } else if (act == ACT_MORPH && c->node[i].nparam && c->node[i].param) {
            c->node[i].param[0] = fsa_mix_morph(c->node[i].param[0], 20000, rate);
        } else if (act == ACT_DEATH && c->atp < 8) {
            c->starved += 40;
        } else if (act == ACT_DECAY && c->node[i].nparam && c->node[i].param) {
            c->node[i].param[0] = (c->node[i].param[0] * 7) / 8;
        } else if (act == ACT_GROW && c->atp > 2 && c->tissue < 80) {
            if (fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_TISSUE, 1) == 0) {
                c->atp -= 1;
                c->tissue += 1;
            }
        } else if (act == ACT_ADAPT && c->node[i].nparam && c->node[i].param) {
            int32_t p0 = c->node[i].param[0];
            c->node[i].param[0] = p0 + (32768 - p0) / 8;
        } else if (act == ACT_REACT) {
            c->osc = (uint16_t)(c->osc + (rate & 255));
        } else if (act == ACT_SWITCH && c->node[i].nparam && c->node[i].param) {
            c->node[i].param[0] = c->node[i].param[0] ? 0 : 65536;
        } else if (act == ACT_HYBRID && c->nnode >= 2) {
            for (uint32_t a = 0; a < c->nnode; a++) {
                if (!c->node[a].nparam || !c->node[a].param) continue;
                for (uint32_t b = a + 1; b < c->nnode; b++) {
                    if (!c->node[b].nparam || !c->node[b].param) continue;
                    c->node[a].param[0] = fsa_mix_splice(c->node[a].param[0], c->node[b].param[0], 16);
                    return;
                }
            }
        } else if (act == ACT_DUP && c->nnode < 12) {
            int32_t p = c->node[i].nparam && c->node[i].param ? c->node[i].param[0] : rate;
            int nn = fsa_node_add(c, c->node[i].cls, c->node[i].kind, c->node[i].parent,
                                  c->node[i].blend, c->node[i].flags, c->node[i].scope,
                                  c->node[i].scope_i, &p, 1);
            if (nn >= 0) c->node[nn].style_ix = ix;
        } else if (act == ACT_EMERGE && c->nnode > 0) {
            uint32_t n = c->nnode > 4 ? 4 : c->nnode;
            (void)fsa_node_macro(s, c, FSA_NODE_STYLE, "emerge", 0, n);
        } else if (act == ACT_ADOPT) {
            for (uint32_t k = 0; k < s->n; k++) {
                FsaSoupCreature *o = &s->c[k];
                if (o == c || !o->alive || !o->nnode) continue;
                FsaNode *src = &o->node[r % o->nnode];
                int nn = fsa_node_add(c, src->cls, src->kind, src->parent, src->blend,
                                      src->flags, src->scope, src->scope_i,
                                      src->param, src->nparam > 0 ? (int)src->nparam : 0);
                if (nn >= 0) c->node[nn].style_ix = src->style_ix;
                break;
            }
        }
        return;
    }
}
