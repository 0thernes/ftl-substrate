#include "fsa.h"
#include <stdlib.h>
#include <string.h>

static const char *const VNAME[48] = {
    "TRANSLATE","ROTATE","SCALE","SHEAR","REFLECT","TWIST","BEND","FOLD","INVERT","GLUE",
    "PROJECT4","GROW","CUT","SPLIT","MERGE","PHASE","DRIVE","DAMP","OSC","NOISE","DELAY",
    "FEEDBACK","THRESH","SMOOTH","SHARPEN","QUANT","SENSE","ATTRACT","REPEL","ADHERE",
    "ENCLOSE","EXCHANGE","EMIT","ABSORB","ALIGN","COUPLE","COLOR","BLEND","COPY","SELECT",
    "RANK","ACCUM","SCRAMBLE","COMPRESS","DECAY","ADAPT","SYMMETRIZE","CA"
};

const char *fsa_verb_name(int verb) {
    if (verb < 0 || verb >= 48) return "INV";
    return VNAME[verb];
}

int fsa_verb_is_local(int verb) {
    return (verb >= FSA_VB_SENSE && verb <= FSA_VB_COUPLE) || verb == FSA_VB_CA;
}

int fsa_verb_is_decorative_fx(int kind) {
    return kind == FSA_FX_BLOOM || kind == FSA_FX_CHROMA || kind == FSA_FX_IRID;
}

int fsa_verb_is_decorative_mat(int kind) {
    return kind == FSA_MAT_CAUSTIC || kind == FSA_MAT_BLOOM || kind == FSA_MAT_CHROMA;
}

uint16_t fsa_verb_pack(int verb, int a, int b, int c) {
    return (uint16_t)(((verb & 63) << 10) | ((a & 15) << 6) | ((b & 7) << 3) | (c & 7));
}

static int32_t sat32(int64_t x) {
    if (x > 2147483647ll) return 2147483647;
    if (x < -2147483648ll) return (int32_t)-2147483648ll;
    return (int32_t)x;
}

static int32_t posit_to_q(uint16_t p) {
    int64_t mag = 0;
    int exp2 = 0;
    if (fsa_posit16_decode(p, &mag, &exp2)) return 0;
    int sh = exp2 + 16;
    if (sh >= 31) return mag >= 0 ? 2147483647 : (int32_t)-2147483648ll;
    if (sh <= -32) return 0;
    if (sh >= 0) return sat32(mag << sh);
    return sat32(mag >> -sh);
}

static void axis8(int b, int32_t ax[4]) {
    static const int32_t t[8][2] = {
        {65536, 0}, {46341, 46341}, {0, 65536}, {-46341, 46341},
        {-65536, 0}, {-46341, -46341}, {0, -65536}, {46341, -46341}
    };
    ax[0] = t[b & 7][0];
    ax[1] = t[b & 7][1];
    ax[2] = 0;
    ax[3] = 0;
}

void fsa_verb_decode(uint16_t w, FsaVerbOp *o) {
    memset(o, 0, sizeof *o);
    o->raw = w;
    int verb = (w >> 10) & 63;
    int a = (w >> 6) & 15;
    int b = (w >> 3) & 7;
    int c = w & 7;
    if (a & 8) a -= 16;
    if (verb >= 48) {
        verb -= 48;
        o->inverse = 1;
        a = -a;
        if (a == 8) a = -8; /* 4-bit negation of -8 */
    }
    o->verb = verb;
    o->amount = (int32_t)a << (12 + c);
    if (o->inverse) {
        /* Wide-free compact inverse is the nibble rule above.
           The executed Q16.16 amount uses that nibble, so -8 stays -8. */
    }
    o->rate = (int32_t)(c + 1) << 14;
    axis8(b, o->axis);
    o->naxis = 2;
    o->local = fsa_verb_is_local(verb);
    o->identity = (a == 0);
}

static int rd_u16(const uint16_t *g, uint32_t glen, uint32_t *pc, uint16_t *o) {
    if (*pc >= glen) return -1;
    *o = g[(*pc)++];
    return 0;
}

static int attach_param(const uint16_t *g, uint32_t glen, uint32_t *pc, uint16_t tag, FsaVerbOp *o) {
    int aux = tag & 0xFFF;
    int slot = aux & 7;
    int posit = (aux >> 3) & 1;
    int ncomp = ((aux >> 4) & 3) + 1;
    int32_t v[4];
    for (int i = 0; i < ncomp; i++) {
        if (!posit) {
            uint16_t lo, hi;
            if (rd_u16(g, glen, pc, &lo) || rd_u16(g, glen, pc, &hi)) return -1;
            v[i] = (int32_t)((uint32_t)lo | ((uint32_t)hi << 16));
        } else {
            uint16_t p;
            if (rd_u16(g, glen, pc, &p)) return -1;
            v[i] = posit_to_q(p);
        }
    }
    if (slot == 0) {
        o->amount = v[0];
        o->identity = (o->amount == 0);
    } else if (slot >= 1 && slot <= 4) {
        for (int i = 0; i < ncomp && i < 4; i++) o->axis[i] = v[i];
        o->naxis = ncomp;
    } else if (slot == 5) {
        o->rate = v[0];
    }
    return 0;
}

void fsa_apply_op(FsaSoup *s, uint32_t ci, const FsaVerbOp *op, int32_t scale);

static int32_t scale_amt(int32_t amount, int32_t scale) {
    if (scale == 65536) return amount;
    return sat32(((int64_t)amount * scale) >> 16);
}

static FsaCatOp *cat;
static int ncat;

static int verb_code(const char *name) {
    for (int i = 0; i < 48; i++) if (strcmp(name, VNAME[i]) == 0) return i;
    return -1;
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
    return n >= 0;
}

int fsa_catalog_load(const char *path) {
    if (ncat > 0) return ncat;
    const char *tryv[4];
    int nt = 0;
    if (path) tryv[nt++] = path;
    tryv[nt++] = "docs/OPERATORS.csv";
    tryv[nt++] = "../docs/OPERATORS.csv";
    FILE *fp = 0;
    for (int i = 0; i < nt && !fp; i++) fp = fopen(tryv[i], "rb");
    if (!fp) return -1;
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 0 || sz > 8000000) { fclose(fp); return -1; }
    char *buf = (char *)malloc((size_t)sz + 1);
    if (!buf) { fclose(fp); return -1; }
    size_t rd = fread(buf, 1, (size_t)sz, fp);
    fclose(fp);
    buf[rd] = 0;
    const char *p = buf;
    while (*p && *p != '\n') p++;
    if (*p == '\n') p++;
    cat = (FsaCatOp *)calloc(1024, sizeof(FsaCatOp));
    if (!cat) { free(buf); return -1; }
    while (*p && ncat < 1024) {
        if (*p == '\n' || *p == '\r') { p++; continue; }
        char f[16][160];
        for (int i = 0; i < 15; i++) csv_field(&p, f[i], 160);
        while (*p && *p != '\n') p++;
        if (*p == '\n') p++;
        FsaCatOp *o = &cat[ncat];
        {
            /* Byte copy, not snprintf: gcc 14 -Wformat-truncation rejects
               a 160-byte field written into id[12] / name[40]. */
            size_t i = 0;
            while (i + 1 < sizeof o->id && f[0][i]) {
                o->id[i] = f[0][i];
                i++;
            }
            o->id[i] = 0;
            i = 0;
            while (i + 1 < sizeof o->name && f[1][i]) {
                o->name[i] = f[1][i];
                i++;
            }
            o->name[i] = 0;
        }
        if (strcmp(f[11], "visual-only") == 0) o->sim = 1;
        else if (strcmp(f[11], "state+appearance") == 0) o->sim = 2;
        else o->sim = 0;
        o->local = strcmp(f[13], "yes") == 0;
        char dec[160];
        {
            size_t i = 0;
            while (i + 1 < sizeof dec && f[12][i]) {
                dec[i] = f[12][i];
                i++;
            }
            dec[i] = 0;
        }
        char *tok = dec;
        o->nverb = 0;
        while (*tok && o->nverb < 4) {
            while (*tok == ' ') tok++;
            char *plus = strstr(tok, "+");
            char word[32];
            int len = plus ? (int)(plus - tok) : (int)strlen(tok);
            while (len > 0 && tok[len - 1] == ' ') len--;
            if (len > 31) len = 31;
            memcpy(word, tok, (size_t)len);
            word[len] = 0;
            int code = verb_code(word);
            if (code < 0) { o->nverb = 0; break; }
            o->verb[o->nverb++] = (uint8_t)code;
            if (!plus) break;
            tok = plus + 1;
        }
        if (o->nverb == 0) { free(buf); free(cat); cat = 0; ncat = 0; return -1; }
        ncat++;
    }
    free(buf);
    return ncat;
}

int fsa_catalog_count(void) { return ncat; }
const FsaCatOp *fsa_catalog_at(int i) {
    if (i < 0 || i >= ncat) return 0;
    return &cat[i];
}
int fsa_catalog_find(const char *name) {
    for (int i = 0; i < ncat; i++) if (strcmp(cat[i].name, name) == 0) return i;
    return -1;
}

int fsa_node_add(FsaSoupCreature *c, uint32_t cls, uint32_t kind, uint32_t parent,
                 uint16_t blend, uint16_t flags, uint16_t scope, uint32_t scope_i,
                 const int32_t *param, int nparam) {
    if (nparam < 0) return -1;
    if (c->nnode >= c->nodecap) {
        uint32_t nc = c->nodecap ? c->nodecap * 2 : 8;
        FsaNode *p = (FsaNode *)realloc(c->node, nc * sizeof(FsaNode));
        if (!p) return -1;
        c->node = p;
        c->nodecap = nc;
    }
    FsaNode *n = &c->node[c->nnode];
    memset(n, 0, sizeof *n);
    n->style_ix = -1;
    n->cls = cls;
    n->kind = kind;
    n->parent = parent;
    n->blend = blend;
    n->flags = flags;
    n->scope = scope;
    n->scope_i = scope_i;
    n->nparam = (uint16_t)nparam;
    if (nparam) {
        n->param = (int32_t *)malloc((size_t)nparam * sizeof(int32_t));
        if (!n->param) return -1;
        if (param) memcpy(n->param, param, (size_t)nparam * sizeof(int32_t));
        else memset(n->param, 0, (size_t)nparam * sizeof(int32_t));
    }
    c->nnode++;
    return (int)c->nnode - 1;
}

static int clone_nodes(const FsaNode *src, uint32_t n, FsaNode **dst) {
    if (!n) { *dst = 0; return 0; }
    FsaNode *p = (FsaNode *)calloc(n, sizeof(FsaNode));
    if (!p) return -1;
    for (uint32_t i = 0; i < n; i++) {
        p[i] = src[i];
        p[i].param = 0;
        p[i].mod_src = 0;
        p[i].mod_amt = 0;
        if (src[i].nparam) {
            p[i].param = (int32_t *)malloc(src[i].nparam * sizeof(int32_t));
            if (!p[i].param) return -1;
            memcpy(p[i].param, src[i].param, src[i].nparam * sizeof(int32_t));
        }
        if (src[i].nmod) {
            p[i].mod_src = (uint8_t *)malloc(src[i].nmod);
            p[i].mod_amt = (int32_t *)malloc(src[i].nmod * sizeof(int32_t));
            if (!p[i].mod_src || !p[i].mod_amt) return -1;
            memcpy(p[i].mod_src, src[i].mod_src, src[i].nmod);
            memcpy(p[i].mod_amt, src[i].mod_amt, src[i].nmod * sizeof(int32_t));
        }
    }
    *dst = p;
    return 0;
}

uint64_t fsa_node_macro(FsaSoup *s, FsaSoupCreature *c, uint32_t cls, const char *name,
                        uint32_t first, uint32_t count) {
    if (!s || first > c->nnode || count > c->nnode - first) return 0;
    if (s->nv >= s->vcap) {
        uint32_t nc = s->vcap ? s->vcap * 2 : 16;
        FsaVocab *p = (FsaVocab *)realloc(s->vocab, nc * sizeof(FsaVocab));
        if (!p) return 0;
        s->vocab = p;
        s->vcap = nc;
    }
    FsaVocab *v = &s->vocab[s->nv];
    memset(v, 0, sizeof *v);
    v->id = s->next_vocab++;
    if (v->id < FSA_MACRO_BASE) v->id = s->next_vocab = FSA_MACRO_BASE;
    v->creator = c ? c->id : 0;
    v->birth_tick = s->tick;
    v->cls = (int)cls + 1;
    if (name) {
        size_t i = 0;
        while (i + 1 < sizeof v->name && name[i]) {
            v->name[i] = name[i];
            i++;
        }
        v->name[i] = 0;
    }
    if (clone_nodes(c->node + first, count, &v->nodes)) return 0;
    v->nnodes = count;
    uint8_t dig[32];
    fsa_sha256(v->nodes, count * sizeof(FsaNode), dig);
    memcpy(&v->body_hash, dig, 8);
    s->nv++;
    return v->id;
}

static FsaVocab *vocab_by_id(FsaSoup *s, uint64_t id) {
    for (uint32_t i = 0; i < s->nv; i++) if (s->vocab[i].id == id) return &s->vocab[i];
    return 0;
}

static int run_words(FsaSoup *s, uint32_t ci, const uint16_t *g, uint32_t glen, int32_t scale, int depth);

static int step_guard(FsaSoup *s) {
    uint64_t cap = s->guard_ceiling ? s->guard_ceiling : (1ull << 20);
    s->tick_steps++;
    if (s->tick_steps > cap) {
        if (s->guard_hits == 0)
            fprintf(stderr, "fsa guard ceiling %llu hit; further steps stop until the next creature\n",
                    (unsigned long long)cap);
        s->guard_hits++;
        return 0;
    }
    return 1;
}

static int pay_step(FsaSoup *s, FsaSoupCreature *c) {
    if (!step_guard(s)) return 0;
    if (c->atp < 1) return 0;
    if (fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_HEAT, 1) != 0) return 0;
    c->atp -= 1;
    return 1;
}

static int call_index(FsaSoup *s, uint32_t ci, uint64_t id, const uint8_t *key, uint32_t keylen,
                      const FsaVerbOp *arg, int depth) {
    if (depth > 0 && !pay_step(s, &s->c[ci])) return 0;
    if (!step_guard(s)) return 0;
    FsaSoupCreature *c = &s->c[ci];
    if (id < 64) {
        if (arg->identity) { s->verbs_identity++; return 0; }
        FsaVerbOp op = *arg;
        op.verb = (int)id;
        if (id >= 48) {
            op.verb = (int)id - 48;
            op.amount = -op.amount;
            op.inverse = 1;
        }
        op.local = fsa_verb_is_local(op.verb);
        op.identity = (op.amount == 0);
        fsa_apply_op(s, ci, &op, 65536);
        return 0;
    }
    if (ncat > 0 && id >= FSA_CAT_BASE && id < FSA_CAT_BASE + (uint64_t)ncat) {
        const FsaCatOp *op = &cat[(int)(id - FSA_CAT_BASE)];
        s->ext_uses++;
        if (op->sim == 1 || arg->identity) {
            s->verbs_identity++;
            return 0;
        }
        for (int i = 0; i < op->nverb; i++) {
            uint16_t w = fsa_verb_pack(op->verb[i], 1, 0, 0);
            FsaVerbOp one;
            fsa_verb_decode(w, &one);
            one.amount = scale_amt(one.amount, arg->amount == 0 ? 65536 : arg->amount);
            one.identity = (one.amount == 0);
            fsa_apply_op(s, ci, &one, 65536);
            c = &s->c[ci];
        }
        return 0;
    }
    FsaVocab *v = 0;
    if (key && keylen) {
        for (uint32_t i = 0; i < s->nv; i++) {
            if (s->vocab[i].key_len == keylen && memcmp(s->vocab[i].key, key, keylen) == 0) {
                v = &s->vocab[i];
                break;
            }
        }
    }
    if (!v) v = vocab_by_id(s, id);
    if (!v) return 0;
    v->uses++;
    s->ext_uses++;
    if (arg->identity) { s->verbs_identity++; return 0; }
    if (v->cls == 0 && v->body) run_words(s, ci, v->body, v->body_len, arg->amount ? arg->amount : 65536, depth + 1);
    else if (v->nodes && c) {
        for (uint32_t i = 0; i < v->nnodes; i++) {
            const FsaNode *n = &v->nodes[i];
            fsa_node_add(c, n->cls, n->kind, n->parent, n->blend, n->flags, n->scope, n->scope_i, n->param, n->nparam);
            c = &s->c[ci];
        }
    }
    return 0;
}

static int register_def(FsaSoup *s, FsaSoupCreature *c, uint64_t id, uint64_t parent,
                        const uint16_t *body, uint32_t blen) {
    FsaVocab *exist = vocab_by_id(s, id);
    if (id && exist) { exist->uses++; exist->holders++; return 0; }
    if (s->nv >= s->vcap) {
        uint32_t nc = s->vcap ? s->vcap * 2 : 16;
        FsaVocab *p = (FsaVocab *)realloc(s->vocab, nc * sizeof(FsaVocab));
        if (!p) return -1;
        s->vocab = p;
        s->vcap = nc;
    }
    FsaVocab *v = &s->vocab[s->nv++];
    memset(v, 0, sizeof *v);
    v->id = id ? id : s->next_vocab++;
    if (v->id < FSA_MACRO_BASE && !id) v->id = s->next_vocab = FSA_MACRO_BASE;
    v->parent_id = parent;
    v->creator = c->id;
    v->birth_tick = s->tick;
    v->holders = 1;
    v->cls = 0;
    v->body = (uint16_t *)malloc(blen * sizeof(uint16_t));
    if (!v->body) return -1;
    memcpy(v->body, body, blen * sizeof(uint16_t));
    v->body_len = blen;
    uint8_t dig[32];
    fsa_sha256(body, blen * sizeof(uint16_t), dig);
    memcpy(&v->body_hash, dig, 8);
    {
        char tmp[32];
        unsigned long long idv = (unsigned long long)v->id;
        int n = 0;
        tmp[n++] = 'm';
        char digs[24];
        int nd = 0;
        if (idv == 0) digs[nd++] = '0';
        while (idv && nd < 24) {
            digs[nd++] = (char)('0' + (idv % 10ull));
            idv /= 10ull;
        }
        while (nd > 0 && n < 31) tmp[n++] = digs[--nd];
        tmp[n] = 0;
        size_t i = 0;
        while (i + 1 < sizeof v->name && tmp[i]) {
            v->name[i] = tmp[i];
            i++;
        }
        v->name[i] = 0;
    }
    return (int)v->id;
}

static int run_words(FsaSoup *s, uint32_t ci, const uint16_t *g, uint32_t glen, int32_t scale, int depth) {
    uint32_t pc = 0;
    int skip = 0;
    while (pc < glen) {
        if (!step_guard(s)) break;
        if (s->c[ci].atp < 1 && depth > 0) break;
        uint16_t w = g[pc++];
        if (w == FSA_VERB_EXT) {
            uint16_t tag;
            if (rd_u16(g, glen, &pc, &tag)) break;
            int form = tag >> 12;
            int aux = tag & 0xFFF;
            if (form == FSA_VX_CALL) {
                int nindex = aux;
                if (nindex <= 0) continue;
                uint8_t *key = (uint8_t *)calloc((size_t)nindex, 2);
                if (!key) continue;
                uint64_t id = 0;
                int ok = 1;
                for (int i = 0; i < nindex; i++) {
                    uint16_t iw;
                    if (rd_u16(g, glen, &pc, &iw)) { ok = 0; break; }
                    if (i < 4) id |= (uint64_t)iw << (16 * i);
                    key[i * 2] = (uint8_t)iw;
                    key[i * 2 + 1] = (uint8_t)(iw >> 8);
                }
                uint16_t argw;
                if (!ok || rd_u16(g, glen, &pc, &argw)) { free(key); continue; }
                FsaVerbOp arg;
                fsa_verb_decode(argw, &arg);
                while (pc + 1 < glen && g[pc] == FSA_VERB_EXT && ((g[pc + 1] >> 12) == FSA_VX_PARAM)) {
                    pc++;
                    uint16_t pt = g[pc++];
                    if (attach_param(g, glen, &pc, pt, &arg)) break;
                }
                if (skip) { skip = 0; continue; }
                if (arg.amount) arg.amount = scale_amt(arg.amount, scale);
                call_index(s, ci, id, nindex > 4 ? key : 0, nindex > 4 ? (uint32_t)nindex * 2 : 0, &arg, depth);
                free(key);
            } else if (form == FSA_VX_DEF) {
                uint32_t blen = (uint32_t)aux;
                uint16_t idl, idh, pl, ph;
                if (rd_u16(g, glen, &pc, &idl) || rd_u16(g, glen, &pc, &idh)
                    || rd_u16(g, glen, &pc, &pl) || rd_u16(g, glen, &pc, &ph)) break;
                if (pc + blen > glen) break;
                uint64_t id = (uint64_t)idl | ((uint64_t)idh << 16);
                uint64_t parent = (uint64_t)pl | ((uint64_t)ph << 16);
                if (!skip) register_def(s, &s->c[ci], id, parent, g + pc, blen);
                pc += blen;
            } else if (form == FSA_VX_COLOR) {
                int posit = aux & 1;
                int32_t L, C, H;
                if (!posit) {
                    uint16_t w0, w1;
                    int32_t q[3];
                    for (int i = 0; i < 3; i++) {
                        if (rd_u16(g, glen, &pc, &w0) || rd_u16(g, glen, &pc, &w1)) return 0;
                        q[i] = (int32_t)((uint32_t)w0 | ((uint32_t)w1 << 16));
                    }
                    L = q[0]; C = q[1]; H = q[2];
                } else {
                    uint16_t p0, p1, p2;
                    if (rd_u16(g, glen, &pc, &p0) || rd_u16(g, glen, &pc, &p1) || rd_u16(g, glen, &pc, &p2)) return 0;
                    L = posit_to_q(p0); C = posit_to_q(p1); H = posit_to_q(p2);
                }
                if (!skip && s->c[ci].atp >= 1) {
                    s->c[ci].atp -= 1;
                    fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_HEAT, 1);
                    for (uint32_t i = 0; i < s->c[ci].nparts; i++) {
                        s->c[ci].parts[i].L = L;
                        s->c[ci].parts[i].C = C;
                        s->c[ci].parts[i].H = H;
                    }
                }
            } else if (form == FSA_VX_GLYPH) {
                uint16_t lo, hi;
                if (rd_u16(g, glen, &pc, &lo) || rd_u16(g, glen, &pc, &hi)) break;
                uint32_t cp = (uint32_t)lo | ((uint32_t)hi << 16);
                uint32_t part = (uint32_t)(aux & 7);
                if (!skip) {
                    FsaSoupCreature *c = &s->c[ci];
                    if (c->nparts) {
                        uint32_t pi = (aux & 8) ? 0 : (part % c->nparts);
                        if (aux & 8) c->parts[pi].glyph_to = cp;
                        else c->parts[pi].glyph = cp;
                        if (aux & 16) {
                            uint16_t ml, mh;
                            if (rd_u16(g, glen, &pc, &ml) || rd_u16(g, glen, &pc, &mh)) break;
                            c->parts[pi].morph = (int32_t)((uint32_t)ml | ((uint32_t)mh << 16));
                        }
                    }
                }
            } else if (form == FSA_VX_NODE || form == FSA_VX_MACRO) {
                uint16_t cls, kind, parent, blend, flags, scope, si, np;
                if (rd_u16(g, glen, &pc, &cls) || rd_u16(g, glen, &pc, &kind)
                    || rd_u16(g, glen, &pc, &parent) || rd_u16(g, glen, &pc, &blend)
                    || rd_u16(g, glen, &pc, &flags) || rd_u16(g, glen, &pc, &scope)
                    || rd_u16(g, glen, &pc, &si) || rd_u16(g, glen, &pc, &np)) break;
                if ((uint32_t)np > (glen - pc) / 2) break;
                int32_t *params = (int32_t *)malloc((size_t)np * sizeof(int32_t));
                if (!params && np) break;
                for (uint16_t i = 0; i < np; i++) {
                    uint16_t lo, hi;
                    if (rd_u16(g, glen, &pc, &lo) || rd_u16(g, glen, &pc, &hi)) { free(params); return 0; }
                    params[i] = (int32_t)((uint32_t)lo | ((uint32_t)hi << 16));
                }
                if (!skip) {
                    int idx = fsa_node_add(&s->c[ci], cls, kind, parent, blend, flags, scope, si, params, np);
                    free(params);
                    params = 0;
                    if (form == FSA_VX_MACRO && idx >= 0)
                        fsa_node_macro(s, &s->c[ci], cls, "gene", (uint32_t)idx, 1);
                }
                free(params);
            } else {
                uint32_t skipn = (uint32_t)aux;
                if (pc + skipn > glen) break;
                pc += skipn;
            }
        } else {
            if (s->usage) s->usage[w]++;
            FsaVerbOp op;
            fsa_verb_decode(w, &op);
            while (pc + 1 < glen && g[pc] == FSA_VERB_EXT && ((g[pc + 1] >> 12) == FSA_VX_PARAM)) {
                pc++;
                uint16_t pt = g[pc++];
                if (attach_param(g, glen, &pc, pt, &op)) break;
            }
            if (skip) { skip = 0; continue; }
            if (op.verb == FSA_VB_SELECT && !op.identity) {
                FsaSoupCreature *c = &s->c[ci];
                int32_t lhs = c->sense[(op.raw >> 3) & 7];
                if (lhs < op.amount) skip = 1;
                s->verbs_fired++;
                continue;
            }
            if (!op.identity) op.amount = scale_amt(op.amount, scale);
            fsa_apply_op(s, ci, &op, scale);
        }
    }
    return 0;
}

int fsa_verb_exec(FsaSoup *s, uint32_t ci) {
    if (ci >= s->n || !s->c[ci].alive) return -1;
    s->tick_steps = 0;
    return run_words(s, ci, s->c[ci].genome, s->c[ci].glen, 65536, 0);
}
