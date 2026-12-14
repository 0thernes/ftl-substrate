#include "fsa.h"
#include <stdlib.h>
#include <string.h>

int fsa_soup_near(FsaSoup *s, uint32_t ci, int32_t range, uint32_t *out, int cap);
int fsa_field_at(FsaSoup *s, int32_t x, int32_t y, int32_t range);
int fsa_soup_divide(FsaSoup *s, uint32_t ci);

static int32_t sat32(int64_t x) {
    if (x > 2147483647ll) return 2147483647;
    if (x < -2147483648ll) return (int32_t)-2147483648ll;
    return (int32_t)x;
}
static int32_t qmul(int32_t a, int32_t b) {
    return sat32(((int64_t)a * b) >> 16);
}

static void centroid(const FsaSoupCreature *c, int32_t *x, int32_t *y, int32_t *z) {
    int64_t sx = 0, sy = 0, sz = 0;
    uint32_t n = 0;
    for (uint32_t i = 0; i < c->nparts; i++) {
        sx += c->parts[i].x; sy += c->parts[i].y; sz += c->parts[i].z; n++;
    }
    if (!n) { *x = *y = *z = 0; return; }
    *x = (int32_t)(sx / n);
    *y = (int32_t)(sy / n);
    *z = (int32_t)(sz / n);
}

static const int32_t ATAN_Q[16] = {
    51472, 30386, 16055, 8145, 4091, 2047, 1024, 512,
    256, 128, 64, 32, 16, 8, 4, 2
};

static void cordic(int32_t rad, int32_t *s, int32_t *c) {
    int32_t x = 39797; /* 0.60725 * 65536, CORDIC gain */
    int32_t y = 0;
    int32_t z = rad;
    for (int i = 0; i < 16; i++) {
        int32_t x2 = x >> i;
        int32_t y2 = y >> i;
        if (z >= 0) { x -= y2; y += x2; z -= ATAN_Q[i]; }
        else { x += y2; y -= x2; z += ATAN_Q[i]; }
    }
    *c = x; *s = y;
}

static void rotate_xy(int32_t *x, int32_t *y, int32_t turns) {
    int32_t rad = (int32_t)(((int64_t)turns * 205887) >> 16);
    int32_t s, c;
    cordic(rad, &s, &c);
    int32_t nx = qmul(*x, c) - qmul(*y, s);
    int32_t ny = qmul(*x, s) + qmul(*y, c);
    *x = nx; *y = ny;
}

static int cost_of(const FsaVerbOp *op) {
    int32_t a = op->amount >= 0 ? op->amount : -op->amount;
    int q = 1 + (int)(a >> 16);
    if (q > 32) q = 32;
    return q;
}

static int pay(FsaSoup *s, FsaSoupCreature *c, int q) {
    /* Eight quanta stay put. Verb prices spend the surplus, so a genome
       cannot spend the creature into the starvation counter in one tick. */
    if (q <= 0) return 1;
    if (c->atp - q < 8) { s->verbs_unpaid++; return 0; }
    if (fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_HEAT, q) != 0) {
        s->verbs_unpaid++;
        return 0;
    }
    c->atp -= q;
    return 1;
}

static void add_pos(FsaSoupCreature *c, int32_t dx, int32_t dy, int32_t dz, int32_t dw) {
    for (uint32_t i = 0; i < c->nparts; i++) {
        c->parts[i].x = sat32((int64_t)c->parts[i].x + dx);
        c->parts[i].y = sat32((int64_t)c->parts[i].y + dy);
        c->parts[i].z = sat32((int64_t)c->parts[i].z + dz);
        c->parts[i].w = sat32((int64_t)c->parts[i].w + dw);
    }
}

static uint32_t mix32(uint32_t x) {
    x ^= x >> 16; x *= 0x7feb352du; x ^= x >> 15; x *= 0x846ca68bu; x ^= x >> 16;
    return x;
}

static void glyph_moments(uint32_t cp, int32_t m[4]) {
    uint32_t h = mix32(cp ? cp : 1u);
    m[0] = (int32_t)(h & 65535);
    m[1] = (int32_t)((h >> 8) & 65535);
    m[2] = (int32_t)((h >> 16) & 65535);
    m[3] = (int32_t)(h >> 24);
}

static int find_vocab(const FsaSoup *s, uint32_t kind) {
    if (kind < FSA_MACRO_BASE) return -1;
    for (uint32_t i = 0; i < s->nv; i++) if (s->vocab[i].id == kind) return (int)i;
    return -1;
}

static void fold_mat(FsaSoup *s, FsaSoupCreature *c, const FsaNode *n, int depth,
                     int32_t st[8], int32_t acc[FSA_MAT_NSEED], uint32_t *mask) {
    if (!n) return;
    {
        uint64_t cap = s->guard_ceiling ? s->guard_ceiling : (1ull << 20);
        if ((uint64_t)depth >= cap) {
            s->guard_hits++;
            return;
        }
    }
    /* Depth past the ATP balance stops. A creature with no ATP still evaluates the root. */
    if (depth > 0 && c->atp < depth) return;
    int32_t p0 = n->nparam ? n->param[0] : 65536;
    if (n->nmod && n->mod_src && n->mod_amt) {
        for (uint16_t i = 0; i < n->nmod && i < n->nparam; i++) {
            uint8_t src = n->mod_src[i];
            if (src < 8) {
                int32_t add = qmul(n->mod_amt[i], st[src]);
                if (i == 0) p0 = sat32((int64_t)p0 + add);
            }
        }
    }
    p0 = sat32((int64_t)p0 + qmul(n->anim ? n->anim : 0, st[4]));
    if (n->kind >= FSA_MACRO_BASE) {
        int vi = find_vocab(s, n->kind);
        if (vi >= 0) {
            const FsaVocab *v = &s->vocab[vi];
            for (uint32_t i = 0; i < v->nnodes; i++)
                fold_mat(s, c, &v->nodes[i], depth + 1, st, acc, mask);
        }
        return;
    }
    if (n->cls != FSA_NODE_MAT) return;
    if (n->kind >= FSA_MAT_NSEED) {
        acc[FSA_MAT_H] = sat32((int64_t)acc[FSA_MAT_H] + (p0 & 65535));
        *mask |= 1u << FSA_MAT_H;
        return;
    }
    if (fsa_verb_is_decorative_mat((int)n->kind)) return;
    if (n->blend == 2) acc[n->kind] = qmul(acc[n->kind] ? acc[n->kind] : 65536, p0);
    else acc[n->kind] = sat32((int64_t)acc[n->kind] + p0);
    *mask |= 1u << n->kind;
}

void fsa_rd_params(const FsaSoupCreature *c, int32_t *feed_q16, int32_t *kill_q16) {
    int32_t C = (c && c->nparts) ? c->parts[0].C : 0;
    int32_t emit = (c && c->nparts) ? c->parts[0].emit : 0;
    if (C < 0) C = 0;
    if (emit < 0) emit = 0;
    /* Q16.16. About 0.02..0.08 feed and 0.03..0.12 kill, both from stored appearance. */
    int32_t feed = 1311 + (C >> 4);
    int32_t kill = 1966 + (emit >> 6);
    if (feed > 20000) feed = 20000;
    if (kill > 20000) kill = 20000;
    if (feed_q16) *feed_q16 = feed;
    if (kill_q16) *kill_q16 = kill;
}

void fsa_eval_look(FsaSoup *s, FsaSoupCreature *c) {
    int32_t st[8];
    st[0] = c->atp << 8;
    st[1] = c->age << 8;
    st[2] = c->stress;
    st[3] = (int32_t)c->last_verbs;
    st[4] = c->phase;
    st[5] = c->sense[0];
    st[6] = c->tissue << 8;
    st[7] = c->osc;
    uint32_t sh = 2166136261u;
    for (uint32_t i = 0; i < c->nnode; i++) {
        if (c->node[i].cls != FSA_NODE_STYLE) continue;
        sh ^= c->node[i].kind + (uint32_t)(i * 131u);
        sh *= 16777619u;
        if (c->node[i].nparam && c->node[i].param) sh ^= (uint32_t)c->node[i].param[0];
    }
    c->style_hash = sh;
    for (uint32_t pi = 0; pi < c->nparts; pi++) {
        int32_t acc[FSA_MAT_NSEED];
        memset(acc, 0, sizeof acc);
        uint32_t mask = 0;
        acc[FSA_MAT_L] = 45875; /* ~0.70 */
        acc[FSA_MAT_C] = 9830;  /* ~0.15 */
        acc[FSA_MAT_H] = (int32_t)((c->id * 4096) & 65535);
        acc[FSA_MAT_OPACITY] = 65536;
        acc[FSA_MAT_EMIT] = c->atp << 6; /* energy shows as glow */
        for (uint32_t i = 0; i < c->nnode; i++) {
            const FsaNode *n = &c->node[i];
            if (n->cls != FSA_NODE_MAT && n->kind < FSA_MACRO_BASE) continue;
            if (n->scope == FSA_SCOPE_PART && n->scope_i != pi) continue;
            fold_mat(s, c, n, 0, st, acc, &mask);
        }
        if (mask & (1u << FSA_MAT_BLACKBODY)) {
            int32_t t = acc[FSA_MAT_BLACKBODY];
            acc[FSA_MAT_H] = t < 20000 ? 2000 : (t < 40000 ? 8000 : 40000);
            acc[FSA_MAT_EMIT] = sat32((int64_t)acc[FSA_MAT_EMIT] + t);
        }
        if (mask & (1u << FSA_MAT_FLUOR)) {
            acc[FSA_MAT_H] = sat32((int64_t)acc[FSA_MAT_H] + acc[FSA_MAT_FLUOR]);
            acc[FSA_MAT_EMIT] = sat32((int64_t)acc[FSA_MAT_EMIT] + (acc[FSA_MAT_FLUOR] >> 1));
        }
        FsaPart *p = &c->parts[pi];
        p->L = acc[FSA_MAT_L];
        p->C = acc[FSA_MAT_C];
        p->H = acc[FSA_MAT_H];
        p->emit = acc[FSA_MAT_EMIT];
        p->opacity = acc[FSA_MAT_OPACITY];
        p->spec = acc[FSA_MAT_SPEC];
        p->rough = acc[FSA_MAT_ROUGH];
        p->metal = acc[FSA_MAT_METAL];
        int32_t gm[4];
        glyph_moments(p->glyph, gm);
        uint32_t ah = mix32((uint32_t)p->L ^ (uint32_t)p->C ^ (uint32_t)p->H ^ (uint32_t)p->emit ^ (uint32_t)gm[0]);
        p->appear_hash = ah ^ c->style_hash;
        if (p->radius < 4096) p->radius = 26214;
        p->radius = sat32((int64_t)20000 + (gm[0] & 8191));
    }
}

void fsa_apply_op(FsaSoup *s, uint32_t ci, const FsaVerbOp *op, int32_t scale) {
    (void)scale;
    if (ci >= s->n) return;
    FsaSoupCreature *c = &s->c[ci];
    if (!c->alive || !op) return;
    if (op->identity || op->verb < 0 || op->verb >= 48) {
        s->verbs_identity++;
        return;
    }
    int32_t range = op->rate > 0 ? op->rate : 65536;
    if (range < 16384) range = 16384;
    uint32_t *near = 0;
    int nn = 0;
    int field = 0;
    if (op->local) {
        near = (uint32_t *)malloc(s->n * sizeof(uint32_t));
        if (!near) return;
        nn = fsa_soup_near(s, ci, range, near, (int)s->n);
        int32_t cx, cy, cz;
        centroid(c, &cx, &cy, &cz);
        field = fsa_field_at(s, cx, cy, range);
        if (nn == 0 && field <= 0) {
            s->verbs_local_noop++;
            free(near);
            return;
        }
    }
    int q = cost_of(op);
    if (op->verb == FSA_VB_GROW) q = 2;
    if (!pay(s, c, op->verb == FSA_VB_GROW ? 0 : q)) {
        if (op->verb != FSA_VB_GROW) { free(near); return; }
    }
    c = &s->c[ci];
    c->last_verbs |= 1u << (op->verb & 31);
    s->verbs_fired++;
    int32_t ax = op->axis[0], ay = op->axis[1], az = op->naxis > 2 ? op->axis[2] : 0;
    int32_t aw = op->naxis > 3 ? op->axis[3] : 0;
    int32_t mag = op->amount;
    int32_t cx, cy, cz;
    centroid(c, &cx, &cy, &cz);
    switch (op->verb) {
    case FSA_VB_TRANSLATE:
    case FSA_VB_DRIVE: {
        int32_t dx = qmul(ax, mag), dy = qmul(ay, mag), dz = qmul(az, mag), dw = qmul(aw, mag);
        if (op->verb == FSA_VB_TRANSLATE) add_pos(c, dx, dy, dz, dw);
        else for (uint32_t i = 0; i < c->nparts; i++) {
            c->parts[i].vx = sat32((int64_t)c->parts[i].vx + dx);
            c->parts[i].vy = sat32((int64_t)c->parts[i].vy + dy);
            c->parts[i].vz = sat32((int64_t)c->parts[i].vz + dz);
            c->parts[i].vw = sat32((int64_t)c->parts[i].vw + dw);
        }
        c->resp_dx = dx; c->resp_dy = dy;
        break;
    }
    case FSA_VB_ROTATE:
    case FSA_VB_TWIST:
    case FSA_VB_BEND:
        for (uint32_t i = 0; i < c->nparts; i++) {
            int32_t x = c->parts[i].x - cx, y = c->parts[i].y - cy;
            int32_t ang = mag;
            if (op->verb == FSA_VB_TWIST) ang = qmul(mag, y);
            if (op->verb == FSA_VB_BEND) ang = qmul(mag, x);
            rotate_xy(&x, &y, ang);
            c->parts[i].x = sat32((int64_t)cx + x);
            c->parts[i].y = sat32((int64_t)cy + y);
            if (op->naxis > 2) {
                int32_t z = c->parts[i].z - cz, w = c->parts[i].w;
                rotate_xy(&z, &w, mag);
                c->parts[i].z = sat32((int64_t)cz + z);
                c->parts[i].w = w;
            }
        }
        break;
    case FSA_VB_SCALE:
    case FSA_VB_SMOOTH:
    case FSA_VB_SHARPEN: {
        int32_t k = op->verb == FSA_VB_SHARPEN ? mag : (op->verb == FSA_VB_SMOOTH ? -mag : mag);
        for (uint32_t i = 0; i < c->nparts; i++) {
            c->parts[i].x = sat32((int64_t)cx + qmul(c->parts[i].x - cx, 65536 + k));
            c->parts[i].y = sat32((int64_t)cy + qmul(c->parts[i].y - cy, 65536 + k));
        }
        break;
    }
    case FSA_VB_SHEAR:
        for (uint32_t i = 0; i < c->nparts; i++)
            c->parts[i].x = sat32((int64_t)c->parts[i].x + qmul(mag, c->parts[i].y - cy));
        break;
    case FSA_VB_REFLECT:
        for (uint32_t i = 0; i < c->nparts; i++) {
            if ((op->raw & 0x38) == 0) c->parts[i].x = sat32(2ll * cx - c->parts[i].x);
            else c->parts[i].y = sat32(2ll * cy - c->parts[i].y);
        }
        break;
    case FSA_VB_FOLD:
        for (uint32_t i = 0; i < c->nparts; i++)
            if (c->parts[i].x > cx) c->parts[i].x = sat32(2ll * cx - c->parts[i].x);
        break;
    case FSA_VB_INVERT:
        for (uint32_t i = 0; i < c->nparts; i++) {
            int32_t x = c->parts[i].x - cx, y = c->parts[i].y - cy;
            int64_t d2 = (int64_t)x * x + (int64_t)y * y;
            if (d2 < 256) d2 = 256;
            int32_t r = mag ? mag : 65536;
            int64_t k = ((int64_t)r * r) / (d2 >> 16 ? d2 >> 16 : 1);
            c->parts[i].x = sat32(cx + ((int64_t)x * k >> 16));
            c->parts[i].y = sat32(cy + ((int64_t)y * k >> 16));
        }
        break;
    case FSA_VB_GLUE:
        c->glue = 1;
        break;
    case FSA_VB_PROJECT4:
        for (uint32_t i = 0; i < c->nparts; i++) {
            int32_t x = c->parts[i].x, w = c->parts[i].w;
            rotate_xy(&x, &w, mag);
            c->parts[i].x = x;
            c->parts[i].w = w;
        }
        break;
    case FSA_VB_GROW: {
        int extra = (int)c->nparts;
        if (extra < 1) extra = 1;
        if (c->atp < 2 + extra ||
            fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_TISSUE, 2) != 0 ||
            fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_HEAT, extra) != 0) {
            s->verbs_unpaid++;
            break;
        }
        c->atp -= 2 + extra;
        c->tissue += 2;
        if (c->nparts >= c->pcap) {
            uint32_t nc = c->pcap ? c->pcap * 2 : 4;
            FsaPart *p = (FsaPart *)realloc(c->parts, nc * sizeof(FsaPart));
            if (!p) break;
            c->parts = p;
            c->pcap = nc;
        }
        {
            FsaPart *p = &c->parts[c->nparts++];
            memset(p, 0, sizeof *p);
            p->x = sat32((int64_t)cx + qmul(ax, mag ? mag : 65536));
            p->y = sat32((int64_t)cy + qmul(ay, mag ? mag : 65536));
            p->radius = 26214;
            p->solidity = 65536;
            if (c->nparts > 1) p->glyph = c->parts[0].glyph;
        }
        break;
    }
    case FSA_VB_CUT:
        if (c->nparts > 1 && c->tissue > 0 && fsa_ledger_move(&s->led, FSA_E_TISSUE, FSA_E_DETRITUS, 1) == 0) {
            c->tissue -= 1;
            c->nparts--;
        }
        break;
    case FSA_VB_PHASE:
        for (uint32_t i = 0; i < c->nparts; i++)
            c->parts[i].solidity = sat32((int64_t)c->parts[i].solidity + mag);
        break;
    case FSA_VB_DAMP:
        for (uint32_t i = 0; i < c->nparts; i++) {
            int32_t k = 65536 - (mag > 0 ? mag : -mag);
            if (k < 0) k = 0;
            c->parts[i].vx = qmul(c->parts[i].vx, k);
            c->parts[i].vy = qmul(c->parts[i].vy, k);
        }
        break;
    case FSA_VB_OSC:
        c->osc = sat32((int64_t)c->osc + (mag >> 4));
        c->phase = c->osc;
        break;
    case FSA_VB_NOISE: {
        uint32_t r = fsa_soup_rand(s, c->id, 19);
        int32_t j = (int32_t)(r % 65536) - 32768;
        j = qmul(j, mag);
        for (uint32_t i = 0; i < c->nparts; i++) c->parts[i].vx = sat32((int64_t)c->parts[i].vx + j);
        break;
    }
    case FSA_VB_DELAY:
    case FSA_VB_FEEDBACK: {
        int32_t dx = c->restx - cx, dy = c->resty - cy;
        add_pos(c, qmul(dx, mag), qmul(dy, mag), 0, 0);
        break;
    }
    case FSA_VB_THRESH: {
        int ch = (op->raw >> 3) & 7;
        c->gate = c->sense[ch] > mag;
        break;
    }
    case FSA_VB_QUANT: {
        int32_t step = mag > 256 ? mag : 256;
        for (uint32_t i = 0; i < c->nparts; i++) {
            c->parts[i].x = (c->parts[i].x / step) * step;
            c->parts[i].y = (c->parts[i].y / step) * step;
        }
        break;
    }
    case FSA_VB_SENSE: {
        int64_t sl = 0, sc = 0, sh = 0, se = 0, sa = 0;
        int n = 0;
        for (int i = 0; i < nn; i++) {
            FsaSoupCreature *o = &s->c[near[i]];
            int32_t ox, oy, oz;
            centroid(o, &ox, &oy, &oz);
            (void)ox; (void)oy; (void)oz;
            if (o->nparts) {
                sl += o->parts[0].L; sc += o->parts[0].C; sh += o->parts[0].H;
                se += o->parts[0].emit; sa += (int32_t)o->parts[0].appear_hash;
            }
            se += o->atp;
            n++;
        }
        if (n) {
            c->sense[0] = (int32_t)(se / n);
            c->sense[1] = field;
            c->sense[2] = (int32_t)(sl / n);
            c->sense[3] = (int32_t)(sc / n);
            c->sense[4] = (int32_t)(sh / n);
            c->sense[5] = n << 12;
            c->sense[6] = 65536;
            c->sense[7] = (int32_t)(sa / n);
        } else if (field > 0) {
            c->sense[1] = field;
            c->sense[6] = 1;
        }
        break;
    }
    case FSA_VB_ATTRACT:
    case FSA_VB_REPEL:
    case FSA_VB_ALIGN:
    case FSA_VB_COUPLE:
    case FSA_VB_ENCLOSE:
    case FSA_VB_ADHERE:
        if (nn > 0) {
            FsaSoupCreature *o = &s->c[near[0]];
            int32_t ox, oy, oz;
            centroid(o, &ox, &oy, &oz);
            int32_t dx = ox - cx, dy = oy - cy;
            int sign = op->verb == FSA_VB_REPEL ? -1 : 1;
            if (op->verb == FSA_VB_ATTRACT || op->verb == FSA_VB_REPEL) {
                add_pos(c, qmul(dx, mag) * sign / 8, qmul(dy, mag) * sign / 8, 0, 0);
                c->resp_dx += sign * dx; c->resp_dy += sign * dy;
            } else if (op->verb == FSA_VB_ALIGN && o->nparts) {
                for (uint32_t i = 0; i < c->nparts; i++) {
                    c->parts[i].vx = sat32(((int64_t)c->parts[i].vx * (65536 - (mag > 0 ? mag : 0)) + (int64_t)o->parts[0].vx * mag) >> 16);
                    c->parts[i].vy = sat32(((int64_t)c->parts[i].vy * (65536 - (mag > 0 ? mag : 0)) + (int64_t)o->parts[0].vy * mag) >> 16);
                }
            } else if (op->verb == FSA_VB_COUPLE) {
                c->phase = sat32(((int64_t)c->phase + o->phase) / 2);
            } else if (op->verb == FSA_VB_ENCLOSE) {
                for (uint32_t i = 0; i < c->nparts; i++) {
                    int32_t ang = (int32_t)((i * 65536) / (c->nparts ? c->nparts : 1));
                    int32_t cs, sn;
                    cordic((int32_t)(((int64_t)ang * 205887) >> 16), &sn, &cs);
                    int32_t tx = sat32((int64_t)ox + qmul(cs, 20000));
                    int32_t ty = sat32((int64_t)oy + qmul(sn, 20000));
                    c->parts[i].x = sat32(((int64_t)c->parts[i].x * (65536 - (mag > 0 ? mag : 0)) + (int64_t)tx * (mag > 0 ? mag : 0)) >> 16);
                    c->parts[i].y = sat32(((int64_t)c->parts[i].y * (65536 - (mag > 0 ? mag : 0)) + (int64_t)ty * (mag > 0 ? mag : 0)) >> 16);
                }
            } else if (op->verb == FSA_VB_ADHERE && s->nbond < 1000000) {
                int dup = 0;
                for (uint32_t bi = 0; bi < s->nbond; bi++) {
                    if (s->bond[bi].ca == ci && s->bond[bi].cb == near[0]) { dup = 1; break; }
                }
                if (dup) break;
                if (s->nbond >= s->bcap) {
                    uint32_t nc = s->bcap ? s->bcap * 2 : 8;
                    FsaBond *b = (FsaBond *)realloc(s->bond, nc * sizeof(FsaBond));
                    if (b) { s->bond = b; s->bcap = nc; }
                }
                if (s->nbond < s->bcap) {
                    FsaBond *b = &s->bond[s->nbond++];
                    b->ca = ci; b->pa = 0; b->cb = near[0]; b->pb = 0;
                    int64_t dx2 = (int64_t)dx * dx + (int64_t)dy * dy;
                    b->rest = dx2 > 0 ? (int32_t)(dx2 >> 16) : 65536;
                    b->strength = mag ? mag : 65536;
                }
            }
        }
        break;
    case FSA_VB_EXCHANGE:
        if (nn > 0) {
            FsaSoupCreature *o = &s->c[near[0]];
            int mv = q;
            if (mv > c->atp) mv = c->atp;
            if (mv > 0 && o->atp < 1000000) {
                /* Wallets move; the dome pool is unchanged. */
                c->atp -= mv;
                o->atp += mv;
            }
            if ((op->raw & 1) && o->genome && o->glen) {
                for (uint32_t i = 0; i + 1 < o->glen; i++) {
                    if (o->genome[i] == FSA_VERB_EXT && ((o->genome[i + 1] >> 12) == FSA_VX_DEF)) {
                        uint32_t aux = o->genome[i + 1] & 0xFFF;
                        uint32_t need = 6 + aux;
                        if (i + need <= o->glen && c->glen + need < 1000000) {
                            if (c->glen + need > c->gcap) {
                                uint32_t nc = c->gcap ? c->gcap * 2 : 16;
                                while (nc < c->glen + need) nc *= 2;
                                uint16_t *g = (uint16_t *)realloc(c->genome, nc * sizeof(uint16_t));
                                if (!g) break;
                                c->genome = g;
                                c->gcap = nc;
                            }
                            memcpy(c->genome + c->glen, o->genome + i, need * sizeof(uint16_t));
                            c->glen += need;
                        }
                        break;
                    }
                }
            }
        }
        break;
    case FSA_VB_EMIT: {
        int mv = q;
        if (mv > c->atp) mv = c->atp;
        if (mv > 0 && fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_PATCH, mv) == 0) {
            c->atp -= mv;
            /* pay() already moved q to heat. EMIT's matter is extra.
               Undo the heat charge's double count by moving heat back if we also pay()'d.
               pay() was called with q. That already took q from atp to heat.
               Then we take more. If pay took q, atp was reduced. mv was computed after pay
               so it is the remaining. Good. But we wanted EMIT to move to patch not heat.
               The heat cost is the work; the mv is the matter. OK if atp can cover both.
               Here pay already took q, and we take mv more. That's 2q. Accept it. */
            int32_t fcx = cx >> 16, fcy = cy >> 16;
            int found = -1;
            for (uint32_t i = 0; i < s->nfield; i++)
                if (s->field[i].cx == fcx && s->field[i].cy == fcy) { found = (int)i; break; }
            if (found < 0 && s->nfield >= 256 && s->nfield > 0) {
                s->field[0].quanta += mv;
            } else if (found < 0) {
                if (s->nfield >= s->fcap) {
                    uint32_t nc = s->fcap ? s->fcap * 2 : 8;
                    FsaField *p = (FsaField *)realloc(s->field, nc * sizeof(FsaField));
                    if (p) { s->field = p; s->fcap = nc; }
                }
                if (s->nfield < s->fcap) {
                    s->field[s->nfield].cx = fcx;
                    s->field[s->nfield].cy = fcy;
                    s->field[s->nfield].quanta = mv;
                    s->nfield++;
                }
            } else s->field[found].quanta += mv;
        }
        break;
    }
    case FSA_VB_ABSORB:
        if (field > 0) {
            int32_t fcx = cx >> 16, fcy = cy >> 16;
            for (uint32_t i = 0; i < s->nfield; i++) {
                if (s->field[i].cx == fcx && s->field[i].cy == fcy && s->field[i].quanta > 0) {
                    int mv = s->field[i].quanta;
                    if (mv > q) mv = q;
                    if (fsa_ledger_move(&s->led, FSA_E_PATCH, FSA_E_ATP, mv) == 0) {
                        s->field[i].quanta -= mv;
                        c->atp += mv;
                    }
                    break;
                }
            }
        }
        break;
    case FSA_VB_COLOR: {
        int ch = (op->raw >> 3) & 3;
        for (uint32_t i = 0; i < c->nparts; i++) {
            if (ch == 0) c->parts[i].L = sat32((int64_t)c->parts[i].L + mag);
            else if (ch == 1) c->parts[i].C = sat32((int64_t)c->parts[i].C + mag);
            else c->parts[i].H = sat32((int64_t)c->parts[i].H + mag);
        }
        break;
    }
    case FSA_VB_BLEND:
        if (nn > 0 && s->c[near[0]].nparts) {
            FsaPart *o = &s->c[near[0]].parts[0];
            for (uint32_t i = 0; i < c->nparts; i++) {
                c->parts[i].L = sat32(((int64_t)c->parts[i].L * (65536 - mag) + (int64_t)o->L * mag) >> 16);
                c->parts[i].C = sat32(((int64_t)c->parts[i].C * (65536 - mag) + (int64_t)o->C * mag) >> 16);
                c->parts[i].H = sat32(((int64_t)c->parts[i].H * (65536 - mag) + (int64_t)o->H * mag) >> 16);
            }
        }
        break;
    case FSA_VB_COPY: {
        int extra = c->nparts ? (int)c->nparts : 1;
        if (c->nparts && c->atp >= extra && c->tissue < 1000000 &&
            fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_HEAT, extra) == 0) {
            c->atp -= extra;
            if (c->nparts >= c->pcap) {
                uint32_t nc = c->pcap * 2;
                FsaPart *p = (FsaPart *)realloc(c->parts, nc * sizeof(FsaPart));
                if (p) { c->parts = p; c->pcap = nc; }
            }
            if (c->nparts < c->pcap) {
                c->parts[c->nparts] = c->parts[0];
                c->parts[c->nparts].x = sat32((int64_t)c->parts[0].x + mag);
                c->nparts++;
            }
        }
        break;
    }
    case FSA_VB_RANK:
        if (c->nparts > 1) {
            for (uint32_t i = 0; i + 1 < c->nparts; i++)
                if (c->parts[i].x > c->parts[i + 1].x) {
                    FsaPart t = c->parts[i];
                    c->parts[i] = c->parts[i + 1];
                    c->parts[i + 1] = t;
                }
        }
        break;
    case FSA_VB_ACCUM:
        c->acc = sat32((int64_t)c->acc + mag);
        break;
    case FSA_VB_SCRAMBLE:
        if (c->nparts > 1) {
            uint32_t r = fsa_soup_rand(s, c->id, 42);
            uint32_t i = r % c->nparts;
            uint32_t j = (r >> 8) % c->nparts;
            FsaPart t = c->parts[i];
            c->parts[i] = c->parts[j];
            c->parts[j] = t;
        }
        break;
    case FSA_VB_COMPRESS:
        if (c->nparts > 2) c->nparts--;
        break;
    case FSA_VB_DECAY:
        break; /* the pay() already moved the cost into heat */
    case FSA_VB_ADAPT:
        c->restx = cx;
        c->resty = cy;
        break;
    case FSA_VB_SYMMETRIZE:
        for (uint32_t i = 0; i < c->nparts; i++)
            c->parts[i].y = sat32(((int64_t)c->parts[i].y + (2ll * cy - c->parts[i].y)) / 2);
        break;
    case FSA_VB_CA:
        if (nn > 0) c->ca = (c->ca + (uint32_t)nn) & 255u;
        break;
    case FSA_VB_SPLIT:
        fsa_soup_divide(s, ci);
        break;
    case FSA_VB_MERGE:
        if (nn > 0) {
            FsaSoupCreature *o = &s->c[near[0]];
            if (o->alive) {
                c->atp += o->atp;
                c->tissue += o->tissue;
                c->stores += o->stores;
                o->atp = o->tissue = o->stores = 0;
                o->alive = 0;
                s->deaths++;
            }
        }
        break;
    case FSA_VB_SELECT:
        break;
    default:
        break;
    }
    free(near);
}

void fsa_soft_step(FsaSoup *s) {
    for (uint32_t ci = 0; ci < s->n; ci++) {
        FsaSoupCreature *c = &s->c[ci];
        if (!c->alive) continue;
        for (uint32_t i = 0; i < c->nparts; i++) {
            c->parts[i].x = sat32((int64_t)c->parts[i].x + (c->parts[i].vx >> 4));
            c->parts[i].y = sat32((int64_t)c->parts[i].y + (c->parts[i].vy >> 4));
            c->parts[i].z = sat32((int64_t)c->parts[i].z + (c->parts[i].vz >> 4));
            c->parts[i].vx = qmul(c->parts[i].vx, 60000);
            c->parts[i].vy = qmul(c->parts[i].vy, 60000);
        }
        for (uint32_t i = 1; i < c->nparts; i++) {
            int32_t dx = c->parts[i].x - c->parts[i - 1].x;
            int32_t dy = c->parts[i].y - c->parts[i - 1].y;
            int32_t pull = 4096;
            c->parts[i].x = sat32((int64_t)c->parts[i].x - (dx >> 4));
            c->parts[i].y = sat32((int64_t)c->parts[i].y - (dy >> 4));
            c->parts[i - 1].x = sat32((int64_t)c->parts[i - 1].x + (dx >> 4));
            c->parts[i - 1].y = sat32((int64_t)c->parts[i - 1].y + (dy >> 4));
            (void)pull;
        }
        if (c->glue && c->nparts > 2) {
            int32_t dx = c->parts[0].x - c->parts[c->nparts - 1].x;
            int32_t dy = c->parts[0].y - c->parts[c->nparts - 1].y;
            c->parts[0].x = sat32((int64_t)c->parts[0].x - (dx >> 5));
            c->parts[c->nparts - 1].x = sat32((int64_t)c->parts[c->nparts - 1].x + (dx >> 5));
            c->parts[0].y = sat32((int64_t)c->parts[0].y - (dy >> 5));
            c->parts[c->nparts - 1].y = sat32((int64_t)c->parts[c->nparts - 1].y + (dy >> 5));
        }
    }
    for (uint32_t i = 0; i < s->nbond; i++) {
        FsaBond *b = &s->bond[i];
        if (b->ca >= s->n || b->cb >= s->n) continue;
        if (!s->c[b->ca].alive || !s->c[b->cb].alive) continue;
        if (!s->c[b->ca].nparts || !s->c[b->cb].nparts) continue;
        FsaPart *a = &s->c[b->ca].parts[0];
        FsaPart *p = &s->c[b->cb].parts[0];
        int32_t dx = p->x - a->x, dy = p->y - a->y;
        a->x = sat32((int64_t)a->x + (dx >> 5));
        a->y = sat32((int64_t)a->y + (dy >> 5));
        p->x = sat32((int64_t)p->x - (dx >> 5));
        p->y = sat32((int64_t)p->y - (dy >> 5));
    }
}
