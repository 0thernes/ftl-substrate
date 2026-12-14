#include "fsa.h"
#include <stdlib.h>
#include <string.h>

/* Twelve sRGB colors with a channel at 255 so value = max(R,G,B) round-trips,
   and nearest-palette hue recovers the lineage bucket. */
static const uint8_t PAL[12][3] = {
    {255, 40, 40}, {255, 140, 20}, {255, 220, 30}, {160, 255, 40},
    {20, 255, 120}, {20, 230, 255}, {40, 80, 255}, {140, 40, 255},
    {255, 40, 200}, {255, 160, 180}, {200, 255, 210}, {255, 255, 255}
};

static int lineage_of(const FsaSoupCreature *c) {
    uint64_t id = c->parent ? c->parent : c->id;
    return (int)(id % 12ull);
}

static int clamp255(int v) {
    if (v < 0) return 0;
    if (v > 255) return 255;
    return v;
}

static void put(uint8_t *rgb, int cols, int rows, int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    if (x < 0 || y < 0 || x >= cols * FSA_CELL || y >= rows * FSA_CELL) return;
    int i = (y * cols * FSA_CELL + x) * 3;
    rgb[i] = r;
    rgb[i + 1] = g;
    rgb[i + 2] = b;
}

static uint32_t mix(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    return x;
}

void fsa_render_grid(const FsaSoup *s, uint8_t *rgb, int cols, int rows) {
    int W = cols * FSA_CELL, H = rows * FSA_CELL;
    memset(rgb, 8, (size_t)W * (size_t)H * 3);
    if (!s) return;
    int slot = 0;
    for (uint32_t ci = 0; ci < s->n && slot < cols * rows; ci++) {
        const FsaSoupCreature *c = &s->c[ci];
        if (!c->alive || !c->nparts) continue;
        int col = slot % cols;
        int row = slot / cols;
        int x0 = col * FSA_CELL;
        int y0 = row * FSA_CELL;
        int energy = clamp255(c->atp);
        int lin = lineage_of(c);
        int age = c->age < 0 ? 0 : (c->age > 28 ? 28 : c->age);
        /* Verb marks: pixel (k, 0) of the cell is bit k of last_verbs. */
        for (int k = 0; k < 8; k++) {
            uint8_t v = (c->last_verbs & (1u << k)) ? 255 : 0;
            put(rgb, cols, rows, x0 + k, y0 + 0, v, v, v);
        }
        /* Shimmer row: function of tick and osc, both state. Not a new draw. */
        uint8_t shim = (uint8_t)((s->tick + (uint32_t)c->osc) & 255u);
        for (int k = 0; k < 16; k++) put(rgb, cols, rows, x0 + k, y0 + 1, shim, shim, shim);
        /* Age bar. */
        for (int k = 0; k < 28; k++) {
            uint8_t v = k < age ? 255 : 0;
            put(rgb, cols, rows, x0 + k, y0 + 2, v, v, v);
        }
        /* Emission mark from the evaluated material, separate from metabolic glow. */
        int emit = c->parts[0].emit >> 8;
        if (emit < 0) emit = 0;
        if (emit > 255) emit = 255;
        put(rgb, cols, rows, x0 + 31, y0 + 4, (uint8_t)emit, (uint8_t)(emit / 2), 0);
        /* Glyph stamp sits in the left margin, off the body disk. */
        uint32_t g = c->parts[0].glyph;
        for (int yy = 0; yy < 4; yy++)
            for (int xx = 0; xx < 4; xx++) {
                int bit = (g >> (yy * 4 + xx)) & 1;
                put(rgb, cols, rows, x0 + xx, y0 + 4 + yy, bit ? 255 : 0, bit ? 180 : 0, 0);
            }
        /* Style hatch: one pixel whose value is the style kind. */
        uint32_t style = 0;
        for (uint32_t n = 0; n < c->nnode; n++)
            if (c->node[n].cls == FSA_NODE_STYLE) { style = c->node[n].kind; break; }
        put(rgb, cols, rows, x0 + 31, y0 + 6, (uint8_t)(style * 12), 0, (uint8_t)(255 - style * 12));
        /* Sparkle uses part velocity, which NOISE writes from philox or the journal.
           Render does not draw entropy of its own. Kept off the disk. */
        uint32_t spark = mix((uint32_t)c->parts[0].vx ^ (uint32_t)c->parts[0].vy ^ (uint32_t)c->id);
        if (c->parts[0].vx | c->parts[0].vy) {
            int sx = 20 + (int)(spark & 7);
            put(rgb, cols, rows, x0 + sx, y0 + 3, 255, 255, 255);
        }
        /* Body disk. Luminance is atp. Hue bucket is lineage. */
        int cx = x0 + 16, cy = y0 + 18;
        for (int y = 8; y < 30; y++) {
            for (int x = 4; x < 26; x++) {
                int dx = x - 16, dy = y - 18;
                if (dx * dx + dy * dy > 70) continue;
                int r = (PAL[lin][0] * energy) / 255;
                int gch = (PAL[lin][1] * energy) / 255;
                int b = (PAL[lin][2] * energy) / 255;
                put(rgb, cols, rows, x0 + x, y0 + y, (uint8_t)r, (uint8_t)gch, (uint8_t)b);
            }
        }
        (void)cx; (void)cy;
        slot++;
    }
}

static int nearest_lin(int r, int g, int b) {
    int best = 0, bestd = 1 << 30;
    int vmax = r > g ? r : g;
    if (b > vmax) vmax = b;
    if (vmax < 8) return -1;
    int rr = r * 255 / vmax, gg = g * 255 / vmax, bb = b * 255 / vmax;
    for (int i = 0; i < 12; i++) {
        int dr = rr - PAL[i][0], dg = gg - PAL[i][1], db = bb - PAL[i][2];
        int d = dr * dr + dg * dg + db * db;
        if (d < bestd) { bestd = d; best = i; }
    }
    return best;
}

int fsa_decode_cell(const uint8_t *rgb, int cols, int rows, int index,
                    int *energy, int *lineage, int *age, uint32_t *verbs) {
    if (index < 0 || index >= cols * rows) return -1;
    int col = index % cols, row = index / cols;
    int x0 = col * FSA_CELL, y0 = row * FSA_CELL;
    int W = cols * FSA_CELL;
    const uint8_t *row0 = rgb + (y0 * W + x0) * 3;
    uint32_t bits = 0;
    for (int k = 0; k < 8; k++) if (row0[k * 3] > 128) bits |= 1u << k;
    if (verbs) *verbs = bits;
    const uint8_t *ar = rgb + ((y0 + 2) * W + x0) * 3;
    int abar = 0;
    for (int k = 0; k < 28; k++) if (ar[k * 3] > 128) abar++;
    if (age) *age = abar;
    int acc = 0, n = 0, lin_votes[12];
    memset(lin_votes, 0, sizeof lin_votes);
    for (int y = 8; y < 30; y++) {
        for (int x = 4; x < 26; x++) {
            int dx = x - 16, dy = y - 18;
            if (dx * dx + dy * dy > 70) continue;
            const uint8_t *p = rgb + ((y0 + y) * W + x0 + x) * 3;
            int mx = p[0];
            if (p[1] > mx) mx = p[1];
            if (p[2] > mx) mx = p[2];
            acc += mx;
            n++;
            int lin = nearest_lin(p[0], p[1], p[2]);
            if (lin >= 0) lin_votes[lin]++;
        }
    }
    if (energy) *energy = n ? acc / n : 0;
    int best = 0;
    for (int i = 1; i < 12; i++) if (lin_votes[i] > lin_votes[best]) best = i;
    if (lineage) *lineage = lin_votes[best] ? best : -1;
    return 0;
}

void fsa_decode_score(const FsaSoup *s, FsaDecodeScore *o) {
    memset(o, 0, sizeof *o);
    int cols = 8, rows = 8;
    uint8_t *rgb = (uint8_t *)calloc((size_t)cols * rows * FSA_CELL * FSA_CELL * 3, 1);
    if (!rgb) return;
    fsa_render_grid(s, rgb, cols, rows);
    int slot = 0, lin_n = 0, lin_ok = 0, age_ok = 0, en_ok = 0, bits = 0, bit_ok = 0;
    for (uint32_t ci = 0; ci < s->n && slot < cols * rows; ci++) {
        const FsaSoupCreature *c = &s->c[ci];
        if (!c->alive || !c->nparts) continue;
        int energy = 0, lin = 0, age = 0;
        uint32_t verbs = 0;
        fsa_decode_cell(rgb, cols, rows, slot, &energy, &lin, &age, &verbs);
        int true_e = c->atp < 0 ? 0 : (c->atp > 255 ? 255 : c->atp);
        if (energy == true_e) en_ok++;
        int true_age = c->age < 0 ? 0 : (c->age > 28 ? 28 : c->age);
        if (age == true_age) age_ok++;
        if (true_e >= 32) {
            lin_n++;
            if (lin == lineage_of(c)) lin_ok++;
        }
        for (int k = 0; k < 8; k++) {
            bits++;
            int tb = (c->last_verbs >> k) & 1;
            int db = (verbs >> k) & 1;
            if (tb == db) bit_ok++;
        }
        slot++;
    }
    o->n = slot;
    o->n_lineage = lin_n;
    o->energy = slot ? (double)en_ok / slot : 0;
    o->age = slot ? (double)age_ok / slot : 0;
    o->lineage = lin_n ? (double)lin_ok / lin_n : 0;
    o->verb_bits = bits ? (double)bit_ok / bits : 0;
    free(rgb);
}

void fsa_cell_cpu(int32_t *x, int32_t *y, int32_t *vx, int32_t *vy, int n) {
    for (int i = 0; i < n; i++) {
        vx[i] -= x[i] >> 4;
        vy[i] -= y[i] >> 4;
        x[i] += vx[i] >> 2;
        y[i] += vy[i] >> 2;
    }
}

void fsa_cell_shader(int32_t *x, int32_t *y, int32_t *vx, int32_t *vy, int n) {
    /* Same arithmetic as viewer/cell_update.wgsl. Kept separate so a drift fails the test. */
    for (int i = 0; i < n; i++) {
        int32_t nvx = vx[i] - (x[i] >> 4);
        int32_t nvy = vy[i] - (y[i] >> 4);
        int32_t nx = x[i] + (nvx >> 2);
        int32_t ny = y[i] + (nvy >> 2);
        vx[i] = nvx;
        vy[i] = nvy;
        x[i] = nx;
        y[i] = ny;
    }
}
