#include "fsa.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void fsa_soft_step(FsaSoup *s);

static int32_t sat32(int64_t x) {
    if (x > 2147483647ll) return 2147483647;
    if (x < -2147483648ll) return (int32_t)-2147483648ll;
    return (int32_t)x;
}

void fsa_soup_cfg_default(FsaSoupCfg *k) {
    memset(k, 0, sizeof *k);
    k->seed = 7;
    k->n = 8;
    k->selection = 1;
    k->atp = 36;
    k->tissue = 6;
    k->stores = 4;
    k->patch = 2500;
}

uint32_t fsa_soup_rand(FsaSoup *s, uint64_t entity, uint32_t purpose) {
    if (s->feral_on) {
        uint8_t b[4];
        if (fsa_feral_draw(&s->feral, b, 4, (int)purpose) != 0) {
            s->halted = 1;
            return 0;
        }
        return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    }
    uint32_t ent = (uint32_t)entity ^ (uint32_t)(entity >> 32);
    return fsa_philox_u32(s->seed, FSA_DOM_WORLD, ent, purpose, s->tick, 5, s->rand_i++);
}

static void part_init(FsaPart *p, int32_t x, int32_t y, uint32_t glyph) {
    memset(p, 0, sizeof *p);
    p->x = x;
    p->y = y;
    p->radius = 26214;
    p->solidity = 65536;
    p->glyph = glyph;
    p->L = 45875;
    p->C = 12000;
    p->opacity = 65536;
}

static int add_creature(FsaSoup *s, uint64_t parent, int32_t ox, int32_t oy, const uint16_t *genes, uint32_t glen,
                        int atp, int tissue) {
    if (s->n >= s->cap) {
        uint32_t nc = s->cap ? s->cap * 2 : 8;
        FsaSoupCreature *p = (FsaSoupCreature *)realloc(s->c, nc * sizeof(FsaSoupCreature));
        if (!p) return -1;
        s->c = p;
        s->cap = nc;
    }
    FsaSoupCreature *c = &s->c[s->n];
    memset(c, 0, sizeof *c);
    c->alive = 1;
    c->id = s->next_id++;
    c->parent = parent;
    c->atp = atp;
    c->tissue = tissue;
    c->stores = 0;
    c->glen = glen;
    c->gcap = glen ? glen : 8;
    c->genome = (uint16_t *)calloc(c->gcap, sizeof(uint16_t));
    if (!c->genome) return -1;
    if (genes && glen) memcpy(c->genome, genes, glen * sizeof(uint16_t));
    c->pcap = 4;
    c->parts = (FsaPart *)calloc(c->pcap, sizeof(FsaPart));
    if (!c->parts) return -1;
    c->nparts = 3;
    part_init(&c->parts[0], ox, oy, 0x41 + (uint32_t)(c->id % 26));
    part_init(&c->parts[1], ox + 20000, oy + 8000, c->parts[0].glyph);
    part_init(&c->parts[2], ox - 12000, oy + 16000, c->parts[0].glyph);
    c->restx = ox;
    c->resty = oy;
    int32_t emitp[2] = {65536, 0};
    uint8_t src = 0;
    int32_t mod = 65536;
    fsa_node_add(c, FSA_NODE_MAT, FSA_MAT_EMIT, 0xffffffffu, 0, 0, FSA_SCOPE_CREATURE, 0, emitp, 1);
    if (c->nnode) {
        c->node[0].nmod = 1;
        c->node[0].mod_src = (uint8_t *)malloc(1);
        c->node[0].mod_amt = (int32_t *)malloc(sizeof(int32_t));
        if (c->node[0].mod_src && c->node[0].mod_amt) {
            c->node[0].mod_src[0] = src;
            c->node[0].mod_amt[0] = mod;
        }
    }
    int32_t sp[2] = {65536, 0};
    fsa_node_add(c, FSA_NODE_STYLE, (uint32_t)(c->id % FSA_ST_NSEED), 0xffffffffu, 0, 0, FSA_SCOPE_CREATURE, 0, sp, 1);
    if (fsa_style_load(0) > 0) {
        static int drift_ix = -2;
        if (drift_ix == -2) drift_ix = fsa_style_find_id("CP8017");
        if (drift_ix >= 0) {
            int32_t rate = 2048;
            int nn = fsa_node_add(c, FSA_NODE_STYLE, 0, 0xffffffffu, 0, 0, FSA_SCOPE_CREATURE, 0, &rate, 1);
            if (nn >= 0) c->node[nn].style_ix = drift_ix;
        }
    }
    fsa_node_add(c, FSA_NODE_FX, (uint32_t)((c->id / 3) % FSA_FX_NSEED), 0xffffffffu, 0, 0, FSA_SCOPE_CREATURE, 0, sp, 1);
    s->n++;
    return (int)s->n - 1;
}

int fsa_soup_init(FsaSoup *s, const FsaSoupCfg *k) {
    memset(s, 0, sizeof *s);
    FsaSoupCfg d;
    if (!k) { fsa_soup_cfg_default(&d); k = &d; }
    s->seed = k->seed ? k->seed : 1;
    s->selection = k->selection;
    s->guard_ceiling = 1ull << 20;
    s->next_id = 1;
    s->next_vocab = FSA_MACRO_BASE;
    s->usage = (uint32_t *)calloc(65536, sizeof(uint32_t));
    if (!s->usage) return -1;
    if (k->replay_path) {
        if (fsa_feral_load(&s->feral, k->replay_path) != 0) return -1;
        s->feral_on = 1;
    } else if (k->feral) {
        fsa_feral_init(&s->feral, 0xffffffffu);
        s->feral_on = 1;
    }
    int n = k->n > 0 ? k->n : 1;
    double pools[FSA_E_NPOOLS] = {0};
    pools[FSA_E_PATCH] = k->patch;
    pools[FSA_E_ATP] = (double)k->atp * n;
    pools[FSA_E_TISSUE] = (double)k->tissue * n;
    pools[FSA_E_STORES] = (double)k->stores * n;
    fsa_ledger_init(&s->led, pools);
    for (int i = 0; i < n; i++) {
        uint32_t glen = k->genome_len ? (uint32_t)k->genome_len : 8u + (fsa_soup_rand(s, (uint64_t)i, 1) % 16u);
        uint16_t *g = (uint16_t *)malloc(glen * sizeof(uint16_t));
        if (!g) return -1;
        for (uint32_t w = 0; w < glen; w++) g[w] = (uint16_t)fsa_soup_rand(s, (uint64_t)i, 2 + w);
        int32_t ang = (int32_t)((i * 65536) / n);
        int32_t ox = (int32_t)(((int64_t)(i - n / 2) * 90000));
        int32_t oy = (int32_t)(((int64_t)((i * 3) % 5 - 2) * 70000));
        (void)ang;
        int idx = add_creature(s, 0, ox, oy, g, glen, k->atp, k->tissue);
        free(g);
        if (idx < 0) return -1;
        s->c[idx].stores = k->stores;
        if (s->halted) return -1;
    }
    if (k->patch > 0) {
        s->field = (FsaField *)calloc(4, sizeof(FsaField));
        if (!s->field) return -1;
        s->fcap = 4;
        s->nfield = 1;
        s->field[0].cx = 0;
        s->field[0].cy = 0;
        s->field[0].quanta = k->patch;
    }
    fsa_catalog_load(0);
    return 0;
}

static void free_creature(FsaSoupCreature *c) {
    free(c->genome);
    free(c->parts);
    for (uint32_t i = 0; i < c->nnode; i++) {
        free(c->node[i].param);
        free(c->node[i].mod_src);
        free(c->node[i].mod_amt);
    }
    free(c->node);
}

void fsa_soup_free(FsaSoup *s) {
    for (uint32_t i = 0; i < s->n; i++) free_creature(&s->c[i]);
    free(s->c);
    free(s->bond);
    free(s->field);
    if (s->vocab) {
        for (uint32_t i = 0; i < s->nv; i++) {
            free(s->vocab[i].body);
            free(s->vocab[i].key);
            for (uint32_t j = 0; j < s->vocab[i].nnodes; j++) {
                free(s->vocab[i].nodes[j].param);
                free(s->vocab[i].nodes[j].mod_src);
                free(s->vocab[i].nodes[j].mod_amt);
            }
            free(s->vocab[i].nodes);
        }
    }
    free(s->vocab);
    free(s->usage);
    free(s->order);
    fsa_feral_free(&s->feral);
    memset(s, 0, sizeof *s);
}

static void centroid(const FsaSoupCreature *c, int32_t *x, int32_t *y) {
    int64_t sx = 0, sy = 0;
    if (!c->nparts) { *x = *y = 0; return; }
    for (uint32_t i = 0; i < c->nparts; i++) { sx += c->parts[i].x; sy += c->parts[i].y; }
    *x = (int32_t)(sx / c->nparts);
    *y = (int32_t)(sy / c->nparts);
}

int fsa_soup_near(FsaSoup *s, uint32_t ci, int32_t range, uint32_t *out, int cap) {
    if (ci >= s->n || cap <= 0) return 0;
    int32_t x, y;
    centroid(&s->c[ci], &x, &y);
    int64_t r2 = (int64_t)range * range;
    int n = 0;
    for (uint32_t i = 0; i < s->n && n < cap; i++) {
        if (i == ci || !s->c[i].alive || !s->c[i].nparts) continue;
        int ghost = 1;
        for (uint32_t p = 0; p < s->c[i].nparts; p++) if (s->c[i].parts[p].solidity > 8000) ghost = 0;
        if (ghost) continue;
        int32_t ox, oy;
        centroid(&s->c[i], &ox, &oy);
        int64_t dx = (int64_t)ox - x, dy = (int64_t)oy - y;
        int64_t extra = (int64_t)s->c[i].parts[0].radius + s->c[ci].parts[0].radius;
        if (dx * dx + dy * dy <= r2 + extra * extra) out[n++] = i;
    }
    return n;
}

int fsa_field_at(FsaSoup *s, int32_t x, int32_t y, int32_t range) {
    int32_t cx = x >> 16, cy = y >> 16;
    int32_t rr = range >> 16;
    if (rr < 1) rr = 1;
    int q = 0;
    for (uint32_t i = 0; i < s->nfield; i++) {
        int32_t dx = s->field[i].cx - cx, dy = s->field[i].cy - cy;
        if (dx < 0) dx = -dx;
        if (dy < 0) dy = -dy;
        if (dx <= rr && dy <= rr) q += s->field[i].quanta;
    }
    return q;
}

int fsa_soup_living(const FsaSoup *s) {
    int n = 0;
    for (uint32_t i = 0; i < s->n; i++) if (s->c[i].alive) n++;
    return n;
}

static void mutate(FsaSoup *s, FsaSoupCreature *c) {
    if (!c->glen) return;
    uint32_t r = fsa_soup_rand(s, c->id, 9);
    uint32_t bit0 = (r >> 8) % (c->glen * 16u);
    c->genome[bit0 / 16u] ^= (uint16_t)(1u << (bit0 % 16u));
    uint32_t which = r % 5u;
    if (which == 0) {
        uint32_t bit = (r >> 8) % (c->glen * 16u);
        c->genome[bit / 16u] ^= (uint16_t)(1u << (bit % 16u));
    } else if (which == 1 && c->glen < 100000) {
        if (c->glen + 1 > c->gcap) {
            uint32_t nc = c->gcap * 2;
            uint16_t *g = (uint16_t *)realloc(c->genome, nc * sizeof(uint16_t));
            if (!g) return;
            c->genome = g;
            c->gcap = nc;
        }
        c->genome[c->glen++] = (uint16_t)fsa_soup_rand(s, c->id, 10);
    } else if (which == 2 && c->glen > 1) {
        c->glen--;
    } else if (which == 3 && c->nnode) {
        uint32_t i = r % c->nnode;
        if (c->node[i].nparam && c->node[i].param)
            c->node[i].param[0] = sat32((int64_t)c->node[i].param[0] + (int32_t)(r & 255) - 128);
    } else if (c->nnode) {
        fsa_node_macro(s, c, c->node[0].cls, "born", 0, c->nnode > 2 ? 2 : 1);
    }
}

int fsa_soup_divide(FsaSoup *s, uint32_t ci) {
    if (ci >= s->n || !s->c[ci].alive) return -1;
    FsaSoupCreature *p = &s->c[ci];
    /* Same surplus rule as the tick birth gate. A SPLIT word cannot halve
       a creature that is under the birth threshold. */
    if (p->atp < 28 || p->tissue < 2) return -1;
    int child_atp = p->atp / 2;
    int child_t = p->tissue / 2;
    p->atp -= child_atp;
    p->tissue -= child_t;
    int idx = add_creature(s, p->id, 0, 0, p->genome, p->glen, child_atp, child_t);
    if (idx < 0) return -1;
    p = &s->c[ci];
    FsaSoupCreature *ch = &s->c[idx];
    if (p->nparts) {
        int32_t x, y;
        centroid(p, &x, &y);
        for (uint32_t i = 0; i < ch->nparts; i++) {
            ch->parts[i].x = x + 30000;
            ch->parts[i].y = y;
        }
    }
    mutate(s, ch);
    s->births++;
    return idx;
}

static void kill_one(FsaSoup *s, uint32_t ci) {
    FsaSoupCreature *c = &s->c[ci];
    if (!c->alive) return;
    if (c->atp > 0) fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_DETRITUS, c->atp);
    if (c->stores > 0) fsa_ledger_move(&s->led, FSA_E_STORES, FSA_E_DETRITUS, c->stores);
    if (c->tissue > 0) fsa_ledger_move(&s->led, FSA_E_TISSUE, FSA_E_DETRITUS, c->tissue);
    c->atp = c->stores = c->tissue = 0;
    c->alive = 0;
    s->deaths++;
}

static void birth_one(FsaSoup *s, uint32_t ci) {
    FsaSoupCreature *c = &s->c[ci];
    if (!c->alive || c->atp < 6) return;
    if (fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_HEAT, 2) == 0) c->atp -= 2;
    fsa_soup_divide(s, ci);
}

static void sunlight(FsaSoup *s) {
    int live = fsa_soup_living(s);
    if (live <= 0) return;
    /* Fixed scarce inflow, not a per-capita stipend. About two dozen
       creatures can pay maintenance. One extra quantum is the surplus
       that makes reproduction possible. The rest stays in the patch. */
    int sun = 40;
    if (fsa_ledger_import(&s->led, FSA_E_PATCH, sun) != 0) return;
    int left = sun;
    uint32_t n = s->n ? s->n : 1;
    uint32_t start = s->n ? (s->tick % n) : 0;
    int spins = 0;
    while (left > 0 && spins++ < sun + 2) {
        int gave = 0;
        for (uint32_t k = 0; k < s->n && left > 0; k++) {
            uint32_t i = (start + k) % n;
            if (!s->c[i].alive || s->c[i].starved > 80) continue;
            if (fsa_ledger_move(&s->led, FSA_E_PATCH, FSA_E_ATP, 1) == 0) {
                s->c[i].atp += 1;
                left--;
                gave = 1;
            }
        }
        if (!gave) break;
    }
}

int fsa_soup_tick(FsaSoup *s) {
    if (s->halted) return -1;
    sunlight(s);
    uint32_t n0 = s->n;
    if (s->nord < n0) {
        uint32_t *p = (uint32_t *)realloc(s->order, n0 * sizeof(uint32_t));
        if (!p) return -1;
        s->order = p;
        s->nord = n0;
    }
    for (uint32_t i = 0; i < n0; i++) s->order[i] = i;
    for (uint32_t i = n0; i > 1; i--) {
        uint32_t j = fsa_soup_rand(s, i, 3) % i;
        uint32_t t = s->order[i - 1];
        s->order[i - 1] = s->order[j];
        s->order[j] = t;
    }
    for (uint32_t k = 0; k < n0; k++) {
        uint32_t i = s->order[k];
        if (!s->c[i].alive) continue;
        /* Basal uptake covers the one-quantum maintenance so a cheap genome
           can persist. Verb costs still spend the surplus. Patch 0 means
           no uptake, which is how a starved fixture stays starved. */
        if (s->c[i].starved <= 80 &&
            (int)fsa_comp_total(s->led.pool[FSA_E_PATCH]) >= 2 &&
            fsa_ledger_move(&s->led, FSA_E_PATCH, FSA_E_ATP, 2) == 0)
            s->c[i].atp += 2;
        fsa_eval_look(s, &s->c[i]);
        fsa_verb_exec(s, i);
        fsa_style_tick(s, &s->c[i]);
        if (s->halted) return -1;
    }
    fsa_soft_step(s);
    for (uint32_t i = 0; i < s->n; i++) if (s->c[i].alive) fsa_eval_look(s, &s->c[i]);
    uint32_t *die = (uint32_t *)malloc(s->n * sizeof(uint32_t));
    uint32_t *born = (uint32_t *)malloc(s->n * sizeof(uint32_t));
    uint32_t nd = 0, nb = 0;
    if (!die || !born) { free(die); free(born); return -1; }
    for (uint32_t i = 0; i < s->n; i++) {
        FsaSoupCreature *c = &s->c[i];
        if (!c->alive) continue;
        if (c->atp >= 1) {
            if (fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_HEAT, 1) == 0) {
                c->atp -= 1;
                c->starved = 0;
            }
        } else c->starved++;
        c->age++;
        if (c->starved > 80 || (c->atp == 0 && c->tissue == 0 && c->age > 30)) die[nd++] = i;
        else if (c->atp >= 12 && c->tissue >= 2 && c->age >= 40 && (c->age % 25) == 0) born[nb++] = i;
    }
    if (s->selection) {
        for (uint32_t i = 0; i < nd; i++) kill_one(s, die[i]);
        for (uint32_t i = 0; i < nb; i++) if (s->c[born[i]].alive) birth_one(s, born[i]);
    } else {
        uint32_t live_n = 0;
        for (uint32_t i = 0; i < s->n; i++) if (s->c[i].alive) live_n++;
        for (uint32_t i = 0; i < nd && live_n; i++) {
            uint32_t pick = fsa_soup_rand(s, i + 20, 11) % s->n;
            uint32_t guard = 0;
            while ((!s->c[pick].alive) && guard++ < s->n) pick = (pick + 1) % s->n;
            if (s->c[pick].alive) { kill_one(s, pick); live_n--; }
        }
        for (uint32_t i = 0; i < nb; i++) {
            uint32_t pick = fsa_soup_rand(s, i + 40, 12) % s->n;
            uint32_t guard = 0;
            while ((!s->c[pick].alive) && guard++ < s->n) pick = (pick + 1) % s->n;
            if (s->c[pick].alive) birth_one(s, pick);
        }
    }
    free(die);
    free(born);
    s->tick++;
    return s->halted ? -1 : 0;
}

static void hash_bytes(uint8_t **buf, size_t *n, size_t *cap, const void *p, size_t k) {
    if (*n + k > *cap) {
        size_t nc = *cap ? *cap * 2 : 4096;
        while (nc < *n + k) nc *= 2;
        uint8_t *b = (uint8_t *)realloc(*buf, nc);
        if (!b) return;
        *buf = b;
        *cap = nc;
    }
    memcpy(*buf + *n, p, k);
    *n += k;
}

void fsa_soup_hash(const FsaSoup *s, uint8_t out[32]) {
    uint8_t *buf = 0;
    size_t n = 0, cap = 0;
    hash_bytes(&buf, &n, &cap, &s->seed, 4);
    hash_bytes(&buf, &n, &cap, &s->tick, 4);
    hash_bytes(&buf, &n, &cap, &s->selection, sizeof s->selection);
    hash_bytes(&buf, &n, &cap, &s->n, 4);
    hash_bytes(&buf, &n, &cap, &s->halted, sizeof s->halted);
    for (int i = 0; i < FSA_E_NPOOLS; i++) {
        hash_bytes(&buf, &n, &cap, &s->led.pool[i].sum, 8);
        hash_bytes(&buf, &n, &cap, &s->led.pool[i].comp, 8);
    }
    hash_bytes(&buf, &n, &cap, &s->led.e0, 8);
    hash_bytes(&buf, &n, &cap, &s->led.ein, 8);
    hash_bytes(&buf, &n, &cap, &s->led.eout, 8);
    if (s->usage) hash_bytes(&buf, &n, &cap, s->usage, 65536 * sizeof(uint32_t));
    for (uint32_t i = 0; i < s->n; i++) {
        const FsaSoupCreature *c = &s->c[i];
        hash_bytes(&buf, &n, &cap, &c->id, 8);
        hash_bytes(&buf, &n, &cap, &c->parent, 8);
        hash_bytes(&buf, &n, &cap, &c->alive, sizeof c->alive);
        hash_bytes(&buf, &n, &cap, &c->atp, 12);
        hash_bytes(&buf, &n, &cap, &c->age, sizeof c->age);
        hash_bytes(&buf, &n, &cap, &c->last_verbs, sizeof c->last_verbs);
        hash_bytes(&buf, &n, &cap, &c->osc, sizeof c->osc);
        hash_bytes(&buf, &n, &cap, &c->glen, 4);
        if (c->genome && c->glen) hash_bytes(&buf, &n, &cap, c->genome, c->glen * 2);
        hash_bytes(&buf, &n, &cap, &c->nparts, 4);
        if (c->parts && c->nparts) hash_bytes(&buf, &n, &cap, c->parts, c->nparts * sizeof(FsaPart));
        hash_bytes(&buf, &n, &cap, &c->nnode, 4);
        for (uint32_t j = 0; j < c->nnode; j++) {
            hash_bytes(&buf, &n, &cap, &c->node[j].cls, 16);
            hash_bytes(&buf, &n, &cap, &c->node[j].nparam, 2);
            if (c->node[j].nparam && c->node[j].param)
                hash_bytes(&buf, &n, &cap, c->node[j].param, c->node[j].nparam * 4);
        }
        hash_bytes(&buf, &n, &cap, &c->style_hash, 4);
    }
    hash_bytes(&buf, &n, &cap, &s->nv, 4);
    for (uint32_t i = 0; i < s->nv; i++) {
        hash_bytes(&buf, &n, &cap, &s->vocab[i].id, 8);
        hash_bytes(&buf, &n, &cap, &s->vocab[i].uses, 4);
        hash_bytes(&buf, &n, &cap, &s->vocab[i].body_len, 4);
    }
    hash_bytes(&buf, &n, &cap, &s->nbond, 4);
    hash_bytes(&buf, &n, &cap, &s->feral.last_source, 4);
    hash_bytes(&buf, &n, &cap, &s->feral.halted, 4);
    hash_bytes(&buf, &n, &cap, s->feral.chain, 32);
    if (!buf) { memset(out, 0, 32); return; }
    fsa_sha256(buf, n, out);
    free(buf);
}

static void qprint(FILE *fp, int32_t q) {
    int neg = q < 0;
    uint32_t u = (uint32_t)(neg ? -q : q);
    int ip = (int)(u >> 16);
    int fp4 = (int)(((u & 65535u) * 10000u) >> 16);
    if (neg) fputc('-', fp);
    fprintf(fp, "%d.%04d", ip, fp4);
}

int fsa_soup_write_json(const FsaSoup *s, FILE *fp) {
    uint8_t dig[32];
    char hex[65];
    fsa_soup_hash(s, dig);
    fsa_sha256_hex(dig, hex);
    fprintf(fp, "{\"tick\":%u,\"hash\":\"%s\",\"selection\":%d,\"feral\":%d,\"halted\":%d,\"source\":\"%s\",",
            s->tick, hex, s->selection, s->feral_on, s->halted,
            s->feral_on ? fsa_feral_source_name((int)s->feral.last_source) : "philox");
    fprintf(fp, "\"verbs\":%llu,\"local_noop\":%llu,\"pop\":%d,\"births\":%u,\"deaths\":%u,\"vocab\":%u,\"bonds\":%u,",
            (unsigned long long)s->verbs_fired, (unsigned long long)s->verbs_local_noop,
            fsa_soup_living(s), s->births, s->deaths, s->nv, s->nbond);
    fprintf(fp, "\"pools\":[");
    for (int i = 0; i < FSA_E_NPOOLS; i++) {
        if (i) fputc(',', fp);
        fprintf(fp, "%.0f", fsa_comp_total(s->led.pool[i]));
    }
    fprintf(fp, "],\"creatures\":[");
    int first = 1;
    for (uint32_t i = 0; i < s->n; i++) {
        const FsaSoupCreature *c = &s->c[i];
        if (!c->alive && c->nparts == 0) continue;
        if (!first) fputc(',', fp);
        first = 0;
        int32_t x = 0, y = 0;
        centroid(c, &x, &y);
        fprintf(fp, "{\"id\":%llu,\"parent\":%llu,\"alive\":%d,\"atp\":%d,\"age\":%d,\"style\":%u,\"x\":",
                (unsigned long long)c->id, (unsigned long long)c->parent, c->alive, c->atp, c->age, c->style_hash);
        qprint(fp, x);
        fprintf(fp, ",\"y\":");
        qprint(fp, y);
        fprintf(fp, ",\"parts\":[");
        for (uint32_t p = 0; p < c->nparts; p++) {
            if (p) fputc(',', fp);
            const FsaPart *pt = &c->parts[p];
            fprintf(fp, "{\"x\":");
            qprint(fp, pt->x);
            fprintf(fp, ",\"y\":");
            qprint(fp, pt->y);
            fprintf(fp, ",\"z\":");
            qprint(fp, pt->z);
            fprintf(fp, ",\"g\":%u,\"g2\":%u,\"L\":", pt->glyph, pt->glyph_to);
            qprint(fp, pt->L);
            fprintf(fp, ",\"C\":");
            qprint(fp, pt->C);
            fprintf(fp, ",\"H\":");
            qprint(fp, pt->H);
            fprintf(fp, ",\"emit\":");
            qprint(fp, pt->emit);
            fprintf(fp, ",\"op\":");
            qprint(fp, pt->opacity);
            fprintf(fp, ",\"spec\":");
            qprint(fp, pt->spec);
            fprintf(fp, ",\"rough\":");
            qprint(fp, pt->rough);
            fprintf(fp, ",\"metal\":");
            qprint(fp, pt->metal);
            fprintf(fp, "}");
        }
        fprintf(fp, "],\"nodes\":[");
        for (uint32_t n = 0; n < c->nnode; n++) {
            if (n) fputc(',', fp);
            const FsaNode *nd = &c->node[n];
            fprintf(fp, "{\"cls\":%u,\"kind\":%u,\"parent\":%u,\"blend\":%u,\"flags\":%u,\"scope\":%u,\"i\":%u,\"p\":[",
                    nd->cls, nd->kind, nd->parent, nd->blend, nd->flags, nd->scope, nd->scope_i);
            for (uint16_t k = 0; k < nd->nparam; k++) {
                if (k) fputc(',', fp);
                qprint(fp, nd->param[k]);
            }
            fprintf(fp, "]}");
        }
        fprintf(fp, "]}");
    }
    fprintf(fp, "],\"usage\":[");
    int un = 0;
    if (s->usage) {
        for (uint32_t w = 0; w < 65536 && un < 4096; w++) if (s->usage[w]) {
            if (un) fputc(',', fp);
            fprintf(fp, "[%u,%u]", w, s->usage[w]);
            un++;
        }
    }
    fprintf(fp, "]}\n");
    return 0;
}

double fsa_soup_diversity(const FsaSoup *s) {
    uint32_t ids[24];
    int n = 0;
    for (uint32_t i = 0; i < s->n && n < 24; i++) if (s->c[i].alive && s->c[i].glen) ids[n++] = i;
    if (n < 2) return 0;
    double acc = 0;
    int pairs = 0;
    for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
        const FsaSoupCreature *a = &s->c[ids[i]];
        const FsaSoupCreature *b = &s->c[ids[j]];
        uint32_t m = a->glen < b->glen ? a->glen : b->glen;
        int diff = (int)(a->glen > b->glen ? a->glen - b->glen : b->glen - a->glen);
        for (uint32_t k = 0; k < m; k++) if (a->genome[k] != b->genome[k]) diff++;
        uint32_t den = a->glen > b->glen ? a->glen : b->glen;
        if (!den) den = 1;
        acc += (double)diff / (double)den;
        pairs++;
    }
    return pairs ? acc / pairs : 0;
}

int fsa_soup_probe(const FsaSoup *s, uint32_t ci, int32_t *dx, int32_t *dy) {
    if (ci >= s->n || !s->c[ci].alive) return -1;
    FsaSoup scratch;
    FsaSoupCfg cfg;
    fsa_soup_cfg_default(&cfg);
    cfg.seed = s->seed ^ (uint32_t)s->c[ci].id;
    cfg.n = 1;
    cfg.feral = 0;
    cfg.selection = 0;
    cfg.atp = 80;
    cfg.tissue = 4;
    cfg.patch = 0;
    cfg.genome_len = 1;
    if (fsa_soup_init(&scratch, &cfg)) return -1;
    FsaSoupCreature *c = &scratch.c[0];
    free(c->genome);
    c->glen = s->c[ci].glen;
    c->gcap = c->glen ? c->glen : 1;
    c->genome = (uint16_t *)malloc(c->gcap * sizeof(uint16_t));
    if (!c->genome) { fsa_soup_free(&scratch); return -1; }
    if (c->glen) memcpy(c->genome, s->c[ci].genome, c->glen * sizeof(uint16_t));
    int32_t x0, y0;
    centroid(c, &x0, &y0);
    /* Fixture neighbour, fixed pose, so the probe is a repeated situation. */
    add_creature(&scratch, 0, x0 + 40000, y0, 0, 0, 10, 2);
    fsa_verb_exec(&scratch, 0);
    fsa_soft_step(&scratch);
    int32_t x1, y1;
    centroid(&scratch.c[0], &x1, &y1);
    if (dx) *dx = x1 - x0;
    if (dy) *dy = y1 - y0;
    fsa_soup_free(&scratch);
    return 0;
}

static int bench_verbs(double *per_s) {
    FsaSoup s;
    FsaSoupCfg cfg;
    fsa_soup_cfg_default(&cfg);
    cfg.n = 1;
    cfg.selection = 0;
    cfg.atp = 1000000;
    cfg.tissue = 10;
    cfg.patch = 0;
    cfg.genome_len = 32;
    cfg.seed = 3;
    if (fsa_soup_init(&s, &cfg)) return -1;
    s.led.pool[FSA_E_ATP].sum = 100000000;
    s.c[0].atp = 100000000;
    for (uint32_t i = 0; i < s.c[0].glen; i++)
        s.c[0].genome[i] = fsa_verb_pack(i & 1 ? FSA_VB_DRIVE : FSA_VB_TRANSLATE, 1, i & 7, 0);
    uint64_t t0 = fsa_now_ns();
    int reps = 2000;
    for (int i = 0; i < reps; i++) fsa_verb_exec(&s, 0);
    uint64_t dt = fsa_now_ns() - t0;
    double verbs = (double)reps * s.c[0].glen;
    *per_s = dt ? verbs * 1e9 / (double)dt : 0;
    fsa_soup_free(&s);
    return 0;
}

static int seen_put(uint64_t *tab, uint32_t slots, uint64_t h) {
    if (h == 0) h = 1;
    uint32_t i = (uint32_t)h & (slots - 1);
    for (uint32_t k = 0; k < 48; k++) {
        uint32_t j = (i + k) & (slots - 1);
        if (tab[j] == 0) { tab[j] = h; return 1; }
        if (tab[j] == h) return 0;
    }
    return 0;
}

static uint64_t genome_fnv(const FsaSoupCreature *c) {
    uint64_t h = 1469598103934665603ull;
    for (uint32_t i = 0; i < c->glen; i++) {
        h ^= c->genome[i];
        h *= 1099511628211ull;
    }
    return h ^ c->glen;
}

int fsa_soup_long(uint32_t seed, int selection, uint32_t ticks, FsaSoupSample *out) {
    FsaSoupCfg cfg;
    fsa_soup_cfg_default(&cfg);
    cfg.seed = seed;
    cfg.n = 8;
    cfg.atp = 24;
    cfg.tissue = 4;
    cfg.stores = 2;
    cfg.patch = 200;
    cfg.genome_len = 4;
    cfg.selection = selection;
    cfg.feral = 0;
    FsaSoup s;
    if (fsa_soup_init(&s, &cfg)) return -1;
    uint64_t *tab = (uint64_t *)calloc(65536, sizeof(uint64_t));
    int novel = 0;
    int minpop = fsa_soup_living(&s);
    double div_last = fsa_soup_diversity(&s);
    for (uint32_t t = 0; t < ticks; t++) {
        if (fsa_soup_tick(&s)) break;
        int pop = fsa_soup_living(&s);
        if (pop < minpop) minpop = pop;
        if (((t + 1) % 20000u) == 0 || t + 1 == ticks) {
            div_last = fsa_soup_diversity(&s);
            uint32_t maxg = 0, maxn = 0;
            for (uint32_t i = 0; i < s.n; i++) {
                if (s.c[i].glen > maxg) maxg = s.c[i].glen;
                if (s.c[i].nnode > maxn) maxn = s.c[i].nnode;
            }
            fprintf(stderr, "soup_long seed %u sel %d tick %u pop %d n %u births %u deaths %u nv %u bonds %u maxglen %u maxnode %u guard %llu\n",
                    seed, selection, t + 1, pop, s.n, s.births, s.deaths, s.nv, s.nbond, maxg, maxn,
                    (unsigned long long)s.guard_hits);
        }
        if (tab) {
            for (uint32_t i = 0; i < s.n; i++) {
                if (!s.c[i].alive) continue;
                if (seen_put(tab, 65536, genome_fnv(&s.c[i]))) novel++;
            }
        }
    }
    if (out) {
        out->ticks = s.tick;
        out->pop = fsa_soup_living(&s);
        out->diversity = div_last;
        out->novel = novel;
        out->births = (int)s.births;
        out->deaths = (int)s.deaths;
        out->min_pop = minpop;
    }
    free(tab);
    fsa_soup_free(&s);
    return 0;
}

static FsaSoup *moran_soup;

static int moran_cmp(const void *a, const void *b) {
    int32_t da = moran_soup->c[*(const uint32_t *)a].atp;
    int32_t db = moran_soup->c[*(const uint32_t *)b].atp;
    return (da > db) - (da < db);
}

static void moran_replace(FsaSoup *s, uint32_t victim, uint32_t parent) {
    if (victim >= s->n || parent >= s->n) return;
    if (victim == parent) parent = (parent + 1u) % s->n;
    FsaSoupCreature *p = &s->c[parent];
    FsaSoupCreature *v = &s->c[victim];
    if (!p->alive || !p->glen) return;
    if (v->gcap < p->glen) {
        uint16_t *g = (uint16_t *)realloc(v->genome, p->glen * sizeof(uint16_t));
        if (!g) return;
        v->genome = g;
        v->gcap = p->glen;
    }
    if (v->atp > 0) {
        if (fsa_ledger_move(&s->led, FSA_E_ATP, FSA_E_DETRITUS, v->atp) != 0) return;
        v->atp = 0;
    }
    memcpy(v->genome, p->genome, p->glen * sizeof(uint16_t));
    v->glen = p->glen;
    v->alive = 1;
    v->id = s->next_id++;
    v->parent = p->id;
    v->age = 0;
    v->starved = 0;
    int half = p->atp / 2;
    if (half < 1) half = 1;
    if (p->atp > half) p->atp -= half;
    else {
        half = p->atp > 0 ? p->atp : 0;
        p->atp = 0;
    }
    v->atp = half;
    mutate(s, v);
    s->deaths++;
    s->births++;
}

int fsa_soup_moran(uint32_t seed, int n, int ticks, int selection, FsaSoupSample *out) {
    if (n < 2 || ticks < 1) return -1;
    FsaSoupCfg cfg;
    fsa_soup_cfg_default(&cfg);
    cfg.seed = seed ? seed : 1;
    cfg.n = n;
    cfg.atp = 24;
    cfg.tissue = 4;
    cfg.stores = 1;
    cfg.patch = n * 2;
    cfg.genome_len = 4;
    cfg.selection = selection ? 1 : 0;
    cfg.feral = 0;
    FsaSoup s;
    if (fsa_soup_init(&s, &cfg)) return -1;
    uint32_t *idx = (uint32_t *)malloc((size_t)n * sizeof(uint32_t));
    uint64_t *tab = (uint64_t *)calloc(65536, sizeof(uint64_t));
    if (!idx || !tab) {
        free(idx);
        free(tab);
        fsa_soup_free(&s);
        return -1;
    }
    int novel = 0;
    int minpop = fsa_soup_living(&s);
    for (int t = 0; t < ticks; t++) {
        for (uint32_t i = 0; i < s.n; i++) {
            if (!s.c[i].alive) continue;
            fsa_verb_exec(&s, i);
            if (s.c[i].atp >= 1 &&
                fsa_ledger_move(&s.led, FSA_E_ATP, FSA_E_HEAT, 1) == 0)
                s.c[i].atp -= 1;
            s.c[i].age++;
        }
        for (int i = 0; i < n; i++) idx[i] = (uint32_t)i;
        moran_soup = &s;
        qsort(idx, (size_t)n, sizeof(uint32_t), moran_cmp);
        int k = n / 32;
        if (k < 1) k = 1;
        if (k > n / 2) k = n / 2;
        for (int j = 0; j < k; j++) {
            uint32_t victim, parent;
            if (selection) {
                victim = idx[j];
                parent = idx[(n - 1) - j];
            } else {
                victim = fsa_soup_rand(&s, (uint64_t)j + 3, 11) % (uint32_t)n;
                parent = fsa_soup_rand(&s, (uint64_t)j + 9, 12) % (uint32_t)n;
            }
            moran_replace(&s, victim, parent);
        }
        int pop = fsa_soup_living(&s);
        if (pop < minpop) minpop = pop;
        for (uint32_t i = 0; i < s.n; i++) {
            if (!s.c[i].alive) continue;
            if (seen_put(tab, 65536, genome_fnv(&s.c[i]))) novel++;
        }
        s.tick++;
    }
    if (out) {
        out->ticks = s.tick;
        out->pop = fsa_soup_living(&s);
        out->diversity = fsa_soup_diversity(&s);
        out->novel = novel;
        out->births = (int)s.births;
        out->deaths = (int)s.deaths;
        out->min_pop = minpop;
    }
    int closed = fsa_ledger_ok(&s.led);
    free(idx);
    free(tab);
    fsa_soup_free(&s);
    return closed ? 0 : -1;
}

int fsa_demo_soup(FILE *out, int feral, const char *dump_path) {
    if (!out) out = stdout;
    int ncat = fsa_catalog_load(0);
    fprintf(out, "catalog %d\n", ncat);
    FsaSoupCfg cfg;
    fsa_soup_cfg_default(&cfg);
    cfg.n = 10;
    cfg.seed = 11;
    cfg.selection = 1;
    cfg.feral = 0;
    FsaSoup sel, drift;
    if (fsa_soup_init(&sel, &cfg)) return 1;
    cfg.selection = 0;
    if (fsa_soup_init(&drift, &cfg)) { fsa_soup_free(&sel); return 1; }
    FILE *dump = 0;
    if (dump_path && !feral) dump = fopen(dump_path, "wb");
    int ticks = 40;
    int pop10 = 0;
    double grid_fps = 0;
    FsaDecodeScore early;
    memset(&early, 0, sizeof early);
    fsa_decode_score(&sel, &early);
    {
        uint8_t *rgb = (uint8_t *)calloc(8 * 8 * 32 * 32 * 3, 1);
        if (rgb) {
            uint64_t t0 = fsa_now_ns();
            for (int i = 0; i < 30; i++) fsa_render_grid(&sel, rgb, 8, 8);
            uint64_t dt = fsa_now_ns() - t0;
            grid_fps = dt ? 30.0 * 1e9 / (double)dt : 0;
            FILE *ppm = fopen("build/provenance.ppm", "wb");
            if (ppm) {
                fprintf(ppm, "P6\n256 256\n255\n");
                fwrite(rgb, 1, 256 * 256 * 3, ppm);
                fclose(ppm);
            }
            free(rgb);
        }
    }
    for (int t = 0; t < ticks; t++) {
        fsa_soup_tick(&sel);
        fsa_soup_tick(&drift);
        if (t == 9) pop10 = fsa_soup_living(&sel);
        if (dump && (t % 2) == 0) fsa_soup_write_json(&sel, dump);
    }
    if (dump) fclose(dump);
    uint8_t h0[32], h1[32];
    sel.ui_open = 0;
    fsa_soup_hash(&sel, h0);
    sel.ui_open = 1;
    sel.ui_frames += 5;
    FILE *toss = tmpfile();
    if (toss) { fsa_soup_write_json(&sel, toss); fclose(toss); }
    fsa_soup_hash(&sel, h1);
    int same = memcmp(h0, h1, 32) == 0;
    double div_s = fsa_soup_diversity(&sel);
    double div_d = fsa_soup_diversity(&drift);
    double rate = 0;
    bench_verbs(&rate);
    int pairs = 0, differ = 0, stable = 0;
    for (uint32_t i = 0; i < sel.n && i < 8; i++) if (sel.c[i].alive) {
        int32_t a, b, c, d;
        if (fsa_soup_probe(&sel, i, &a, &b) == 0 && fsa_soup_probe(&sel, i, &c, &d) == 0) {
            if (a == c && b == d) stable++;
            pairs++;
        }
    }
    for (uint32_t i = 0; i < sel.n; i++) if (sel.c[i].alive)
        for (uint32_t j = i + 1; j < sel.n && j < i + 4; j++) if (sel.c[j].alive) {
            int32_t a, b, c, d;
            fsa_soup_probe(&sel, i, &a, &b);
            fsa_soup_probe(&sel, j, &c, &d);
            if (a != c || b != d) differ++;
        }
    fprintf(out, "ticks %d pop_at_10 %d\n", ticks, pop10);
    fprintf(out, "selection_pop %d drift_pop %d\n", fsa_soup_living(&sel), fsa_soup_living(&drift));
    fprintf(out, "selection_births %u selection_deaths %u\n", sel.births, sel.deaths);
    fprintf(out, "drift_births %u drift_deaths %u\n", drift.births, drift.deaths);
    fprintf(out, "selection_diversity %.4f drift_diversity %.4f\n", div_s, div_d);
    fprintf(out, "verbs_fired %llu local_noop %llu unpaid %llu\n",
            (unsigned long long)sel.verbs_fired, (unsigned long long)sel.verbs_local_noop,
            (unsigned long long)sel.verbs_unpaid);
    fprintf(out, "verbs_per_s %.0f\n", rate);
    fprintf(out, "ledger_drift %.3g drift_ok %d\n", fsa_ledger_drift(&sel.led), fsa_ledger_ok(&sel.led));
    fprintf(out, "viewer_hash_same %d\n", same);
    fprintf(out, "probe_stable %d probe_pairs %d probe_differ %d\n", stable, pairs, differ);
    fprintf(out, "vocab %u bonds %u\n", sel.nv, sel.nbond);
    {
        fprintf(out, "decode_n %d energy %.3f lineage %.3f age %.3f verb_bits %.3f\n",
                early.n, early.energy, early.lineage, early.age, early.verb_bits);
        fprintf(out, "cpu_grid_fps %.1f cells %d host cpu\n", grid_fps, 8 * 8);
    }
    if (feral) {
        FsaSoup fz;
        fsa_soup_cfg_default(&cfg);
        cfg.n = 4;
        cfg.seed = 3;
        cfg.feral = 1;
        cfg.selection = 1;
        if (fsa_soup_init(&fz, &cfg) == 0 && !fz.halted) {
            for (int t = 0; t < 8 && !fz.halted; t++) fsa_soup_tick(&fz);
            fprintf(out, "feral_source %s\n", fsa_feral_source_name((int)fz.feral.last_source));
            fprintf(out, "feral_draws %u feral_halted %d\n", fz.feral.draws_ok, fz.halted);
            fprintf(out, "feral_chain_ok %d\n", fsa_feral_check(&fz.feral) == 0);
            const char *jp = "build/feral.journal";
            if (fsa_feral_save(&fz.feral, jp) == 0) {
                FsaSoup rp;
                cfg.replay_path = jp;
                cfg.feral = 1;
                if (fsa_soup_init(&rp, &cfg) == 0) {
                    for (int t = 0; t < 8 && !rp.halted; t++) fsa_soup_tick(&rp);
                    uint8_t ha[32], hb[32];
                    fsa_soup_hash(&fz, ha);
                    fsa_soup_hash(&rp, hb);
                    fprintf(out, "feral_replay_same %d\n", memcmp(ha, hb, 32) == 0);
                    fsa_soup_free(&rp);
                }
            }
            fsa_soup_free(&fz);
        } else fprintf(out, "feral_halted 1\n");
    }
    fsa_soup_free(&sel);
    fsa_soup_free(&drift);
    return 0;
}

static uint64_t genome_hash(const FsaSoupCreature *c) {
    uint64_t h = 1469598103934665603ull;
    uint32_t i;
    h ^= c->glen;
    h *= 1099511628211ull;
    for (i = 0; i < c->glen && i < 64; i++) {
        h ^= c->genome[i];
        h *= 1099511628211ull;
    }
    return h;
}

int fsa_soup_span(uint32_t seed, int ticks, int selection, double *diversity, uint32_t *novelty,
                  int *pop, double *div_peak, int *extinct_tick) {
    FsaSoup s;
    FsaSoupCfg cfg;
    uint64_t *seen;
    uint32_t nseen = 0, cap = 8192, t, i;
    double peak = 0;
    int extinct = -1;
    int rc = 0;
    if (ticks < 1) return -1;
    seen = (uint64_t *)calloc(cap, sizeof(uint64_t));
    if (!seen) return -1;
    fsa_soup_cfg_default(&cfg);
    cfg.seed = seed ? seed : 1;
    cfg.n = 8;
    cfg.selection = selection ? 1 : 0;
    cfg.patch = 4000;
    if (fsa_soup_init(&s, &cfg)) {
        free(seen);
        return -1;
    }
    for (t = 0; t < (uint32_t)ticks; t++) {
        int live = 0;
        for (i = 0; i < s.n; i++)
            if (s.c[i].alive) live++;
        /* Match the 2-quantum uptake so the patch does not run out and the
           population does not starve on a long span. */
        if (live > 0) fsa_ledger_import(&s.led, FSA_E_PATCH, (int64_t)live * 2);
        /* One bit every 64 ticks. The rest of the genome stays, which is the
           persistence the verb loop is tuning. */
        /* About a dozen flips across 100k ticks, so a lineage stays recognizable. */
        if ((t % 8192u) == 8191u) {
            for (i = 0; i < s.n; i++) {
                FsaSoupCreature *c = &s.c[i];
                uint32_t bit;
                if (!c->alive || !c->glen) continue;
                bit = fsa_soup_rand(&s, c->id, 77) % (c->glen * 16u);
                c->genome[bit / 16u] ^= (uint16_t)(1u << (bit % 16u));
            }
        }
        if (fsa_soup_tick(&s)) {
            rc = -1;
            break;
        }
        for (i = 0; i < s.n; i++) {
            uint64_t h;
            uint32_t k;
            int found = 0;
            if (!s.c[i].alive || !s.c[i].glen) continue;
            h = genome_hash(&s.c[i]);
            for (k = 0; k < nseen; k++)
                if (seen[k] == h) {
                    found = 1;
                    break;
                }
            if (!found && nseen < cap) seen[nseen++] = h;
        }
        {
            double dnow = fsa_soup_diversity(&s);
            int live_now = 0;
            for (i = 0; i < s.n; i++)
                if (s.c[i].alive) live_now++;
            if (dnow > peak) peak = dnow;
            if (live_now == 0 && extinct < 0) extinct = (int)t;
        }
        if (s.n > 48) break; /* host cap so a birth wave cannot run away */
    }
    if (diversity) *diversity = fsa_soup_diversity(&s);
    if (div_peak) *div_peak = peak;
    if (extinct_tick) *extinct_tick = extinct;
    if (novelty) *novelty = nseen;
    if (pop) {
        int live = 0;
        for (i = 0; i < s.n; i++)
            if (s.c[i].alive) live++;
        *pop = live;
    }
    fsa_soup_free(&s);
    free(seen);
    return rc;
}
