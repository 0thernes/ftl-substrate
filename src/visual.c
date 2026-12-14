#include "fsa.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Lineage hue is an OKLCH angle, 30 degrees apart, not a stored palette image.
   The twelve angles are only the decode bins for the lineage id. */
static void oklch_rgb(double L, double C, double Hdeg, int *R, int *G, int *B) {
    double h = Hdeg * 0.017453292519943295;
    double a = C * cos(h);
    double b = C * sin(h);
    double l_ = L + 0.3963377774 * a + 0.2158037573 * b;
    double m_ = L - 0.1055613458 * a - 0.0638541728 * b;
    double s_ = L - 0.0894841775 * a - 1.2914855480 * b;
    l_ = l_ * l_ * l_;
    m_ = m_ * m_ * m_;
    s_ = s_ * s_ * s_;
    double r = 4.0767416621 * l_ - 3.3077115913 * m_ + 0.2309699292 * s_;
    double g = -1.2684380046 * l_ + 2.6097574011 * m_ - 0.3413193965 * s_;
    double bl = -0.0041960863 * l_ - 0.7034186147 * m_ + 1.7076147010 * s_;
    double lin = 0;
    double ch[3] = {r, g, bl};
    int out[3];
    for (int i = 0; i < 3; i++) {
        lin = ch[i] <= 0.0031308 ? 12.92 * ch[i] : 1.055 * pow(ch[i] > 0 ? ch[i] : 0, 1.0 / 2.4) - 0.055;
        if (lin < 0) lin = 0;
        if (lin > 1) lin = 1;
        out[i] = (int)(lin * 255.0 + 0.5);
    }
    *R = out[0];
    *G = out[1];
    *B = out[2];
}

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
        /* Metabolic glow sample: exact function of atp, separate from the OKLCH disk. */
        put(rgb, cols, rows, x0 + 0, y0 + 3, (uint8_t)energy, (uint8_t)energy, (uint8_t)energy);
        /* Lineage swatch at fixed lightness so the hue bin does not collapse when atp is low. */
        {
            int hr, hg, hb;
            oklch_rgb(0.70, 0.13, lin * 30.0, &hr, &hg, &hb);
            put(rgb, cols, rows, x0 + 2, y0 + 3, (uint8_t)hr, (uint8_t)hg, (uint8_t)hb);
        }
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
                int r, gch, b;
                oklch_rgb(energy / 255.0, 0.13, lin * 30.0, &r, &gch, &b);
                put(rgb, cols, rows, x0 + x, y0 + y, (uint8_t)r, (uint8_t)gch, (uint8_t)b);
            }
        }
        (void)cx; (void)cy;
        slot++;
    }
}

static int nearest_lin(int r, int g, int b) {
    int best = 0, bestd = 1 << 30;
    if (r + g + b < 8) return -1;
    for (int i = 0; i < 12; i++) {
        int pr, pg, pb;
        oklch_rgb(0.70, 0.13, i * 30.0, &pr, &pg, &pb);
        int dr = r - pr, dg = g - pg, db = b - pb;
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
    const uint8_t *glow = rgb + ((y0 + 3) * W + x0) * 3;
    if (energy) *energy = glow[0];
    const uint8_t *sw = glow + 2 * 3;
    int lin = nearest_lin(sw[0], sw[1], sw[2]);
    if (lineage) *lineage = lin;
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
