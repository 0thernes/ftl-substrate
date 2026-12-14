#include "fsa.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Lazy SDF atlas from GNU Unifont hex (BMP + Unifont Upper in one file).
   Codepoints are indexed on first use. A cell is rasterized only when asked. */

typedef struct {
    uint32_t cp;
    uint32_t off;
    uint16_t nbytes;
} GlyRec;

static GlyRec *idx;
static int nidx;
static char *blob;
static size_t blob_n;
static int bmp_n, upper_n;

static int hexdig(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

static int load_hex(const char *path) {
    if (nidx > 0) return nidx;
    const char *tryv[3];
    int nt = 0;
    if (path && path[0]) tryv[nt++] = path;
    tryv[nt++] = "third_party/fonts/unifont_all-18.0.02.hex";
    FILE *fp = 0;
    for (int i = 0; i < nt && !fp; i++) fp = fopen(tryv[i], "rb");
    if (!fp) return -1;
    fseek(fp, 0, SEEK_END);
    long sz = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (sz < 0 || sz > 40000000) { fclose(fp); return -1; }
    blob = (char *)malloc((size_t)sz + 1);
    if (!blob) { fclose(fp); return -1; }
    blob_n = fread(blob, 1, (size_t)sz, fp);
    fclose(fp);
    blob[blob_n] = 0;
    int cap = 140000;
    idx = (GlyRec *)malloc((size_t)cap * sizeof(GlyRec));
    if (!idx) return -1;
    size_t i = 0;
    while (i < blob_n) {
        size_t line = i;
        while (i < blob_n && blob[i] != '\n' && blob[i] != '\r') i++;
        size_t end = i;
        while (i < blob_n && (blob[i] == '\n' || blob[i] == '\r')) i++;
        if (end <= line) continue;
        uint32_t cp = 0;
        size_t k = line;
        int digs = 0;
        while (k < end && blob[k] != ':') {
            int d = hexdig(blob[k]);
            if (d < 0) break;
            cp = (cp << 4) | (uint32_t)d;
            digs++;
            k++;
        }
        if (!digs || k >= end || blob[k] != ':') continue;
        k++;
        size_t hex0 = k;
        int nib = 0;
        while (k < end && hexdig(blob[k]) >= 0) { nib++; k++; }
        if (nib < 32 || (nib & 1)) continue;
        if (nidx >= cap) {
            cap *= 2;
            GlyRec *g = (GlyRec *)realloc(idx, (size_t)cap * sizeof(GlyRec));
            if (!g) return nidx;
            idx = g;
        }
        idx[nidx].cp = cp;
        idx[nidx].off = (uint32_t)hex0;
        idx[nidx].nbytes = (uint16_t)(nib / 2);
        nidx++;
        if (cp <= 0xFFFFu) bmp_n++;
        else upper_n++;
    }
    return nidx;
}

int fsa_glyph_coverage(const char *path) { return load_hex(path); }

int fsa_glyph_planes(int *bmp, int *upper) {
    if (load_hex(0) < 0) return -1;
    if (bmp) *bmp = bmp_n;
    if (upper) *upper = upper_n;
    return nidx;
}

static int find_cp(uint32_t cp) {
    int lo = 0, hi = nidx - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (idx[mid].cp == cp) return mid;
        if (idx[mid].cp < cp) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

int fsa_glyph_sdf(uint32_t cp, uint8_t *out, int dim) {
    if (!out || dim < 4 || dim > 64) return -1;
    if (load_hex(0) < 0) return -1;
    int at = find_cp(cp);
    if (at < 0) return -1;
    GlyRec *g = &idx[at];
    int nbytes = g->nbytes;
    int rows = 16;
    int cols = (nbytes / rows) * 8;
    if (cols != 8 && cols != 16) return -1;
    uint8_t bits[16 * 16];
    memset(bits, 0, sizeof bits);
    const char *h = blob + g->off;
    for (int b = 0; b < nbytes; b++) {
        int hi = hexdig(h[b * 2]);
        int lo = hexdig(h[b * 2 + 1]);
        if (hi < 0 || lo < 0) return -1;
        uint8_t byte = (uint8_t)((hi << 4) | lo);
        int row = b / (cols / 8);
        int col0 = (b % (cols / 8)) * 8;
        for (int bit = 0; bit < 8; bit++)
            bits[row * 16 + col0 + bit] = (byte & (0x80 >> bit)) ? 1 : 0;
    }
    for (int y = 0; y < dim; y++) {
        for (int x = 0; x < dim; x++) {
            int sx = x * cols / dim;
            int sy = y * rows / dim;
            if (sx >= cols) sx = cols - 1;
            if (sy >= rows) sy = rows - 1;
            int on = bits[sy * 16 + sx];
            int best = dim * dim;
            for (int py = 0; py < rows; py++) {
                for (int px = 0; px < cols; px++) {
                    if (bits[py * 16 + px] == on) continue;
                    int dx = (x * cols / dim) - px;
                    int dy = (y * rows / dim) - py;
                    int d2 = dx * dx + dy * dy;
                    if (d2 < best) best = d2;
                }
            }
            int dist = 0;
            while ((dist + 1) * (dist + 1) <= best && dist < 120) dist++;
            int v = 128 + (on ? dist : -dist) * 8;
            if (v < 0) v = 0;
            if (v > 255) v = 255;
            out[y * dim + x] = (uint8_t)v;
        }
    }
    return 0;
}
