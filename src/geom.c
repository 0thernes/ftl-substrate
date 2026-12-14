#include "fsa.h"
#include <string.h>

static int popcount_u(unsigned m) {
    int g = 0;
    while (m) { g += (int)(m & 1u); m >>= 1; }
    return g;
}

/* Geometric product of two basis blades. sq[i] is e_i^2 in {+1,-1,0}. */
static int blade_gp(unsigned A, unsigned B, const int *sq, int n, unsigned *R) {
    int coef = 1;
    unsigned a = A;
    for (int i = 0; i < n; i++) {
        if (((B >> i) & 1u) == 0) continue;
        unsigned higher = a >> (i + 1);
        if (popcount_u(higher) & 1) coef = -coef;
        if (a & (1u << i)) {
            if (sq[i] == 0) return 0;
            if (sq[i] < 0) coef = -coef;
            a &= ~(1u << i);
        } else {
            a |= 1u << i;
        }
    }
    *R = a;
    return coef;
}

static void mv_gp(const int32_t *a, const int32_t *b, int32_t *o, int n, const int *sq) {
    int N = 1 << n;
    for (int i = 0; i < N; i++) o[i] = 0;
    for (int i = 0; i < N; i++) {
        if (!a[i]) continue;
        for (int j = 0; j < N; j++) {
            if (!b[j]) continue;
            unsigned r;
            int c = blade_gp((unsigned)i, (unsigned)j, sq, n, &r);
            if (c == 0 || r >= (unsigned)N) continue;
            o[r] += a[i] * b[j] * c;
        }
    }
}

static int rev_sign(int g) {
    int k = g * (g - 1) / 2;
    return (k & 1) ? -1 : 1;
}

static void mv_reverse(const int32_t *a, int32_t *o, int n) {
    int N = 1 << n;
    for (int i = 0; i < N; i++) o[i] = a[i] * rev_sign(popcount_u((unsigned)i));
}

void fsa_cl2_gp(const FsaCl2 *a, const FsaCl2 *b, FsaCl2 *o) {
    const int sq[2] = {1, 1};
    mv_gp(a->c, b->c, o->c, 2, sq);
}
void fsa_cl2_reverse(const FsaCl2 *a, FsaCl2 *o) { mv_reverse(a->c, o->c, 2); }
void fsa_cl2_sandwich(const FsaCl2 *r, const FsaCl2 *v, FsaCl2 *o) {
    FsaCl2 rv, rr, t;
    fsa_cl2_gp(r, v, &rv);
    fsa_cl2_reverse(r, &rr);
    fsa_cl2_gp(&rv, &rr, &t);
    *o = t;
}
void fsa_cl3_gp(const FsaCl3 *a, const FsaCl3 *b, FsaCl3 *o) {
    const int sq[3] = {1, 1, 1};
    mv_gp(a->c, b->c, o->c, 3, sq);
}
void fsa_cl3_reverse(const FsaCl3 *a, FsaCl3 *o) { mv_reverse(a->c, o->c, 3); }
void fsa_cl3_sandwich(const FsaCl3 *r, const FsaCl3 *v, FsaCl3 *o) {
    FsaCl3 rv, rr, t;
    fsa_cl3_gp(r, v, &rv);
    fsa_cl3_reverse(r, &rr);
    fsa_cl3_gp(&rv, &rr, &t);
    *o = t;
}
void fsa_cl3_dilate(const FsaCl3 *a, int k, FsaCl3 *o) {
    int scale = 1;
    for (int g = 0; g <= 3; g++) {
        for (int i = 0; i < 8; i++) {
            if (popcount_u((unsigned)i) == g) o->c[i] = a->c[i] * scale;
        }
        scale *= k;
    }
}

static void rot90(int *x, int *y) {
    int t = *x;
    *x = -*y;
    *y = t;
}

void fsa_pose_mul(const FsaPose *a, const FsaPose *b, FsaPose *o) {
    int rx = b->x, ry = b->y;
    int q = a->quarter & 3;
    for (int i = 0; i < q; i++) rot90(&rx, &ry);
    o->x = a->x + rx;
    o->y = a->y + ry;
    o->quarter = (a->quarter + b->quarter) & 3;
}

void fsa_pose_inv(const FsaPose *a, FsaPose *o) {
    int q = (4 - (a->quarter & 3)) & 3;
    int rx = -a->x, ry = -a->y;
    for (int i = 0; i < q; i++) rot90(&rx, &ry);
    o->x = rx;
    o->y = ry;
    o->quarter = q;
}

void fsa_pose_apply(const FsaPose *a, int x, int y, int *ox, int *oy) {
    int q = a->quarter & 3;
    for (int i = 0; i < q; i++) rot90(&x, &y);
    *ox = a->x + x;
    *oy = a->y + y;
}

void fsa_perm_id(FsaPerm *p) { for (int i = 0; i < 8; i++) p->p[i] = (uint8_t)i; }

void fsa_perm_mul(const FsaPerm *a, const FsaPerm *b, FsaPerm *o) {
    FsaPerm t;
    for (int i = 0; i < 8; i++) t.p[i] = a->p[b->p[i]];
    *o = t;
}

void fsa_perm_inv(const FsaPerm *a, FsaPerm *o) {
    for (int i = 0; i < 8; i++) o->p[a->p[i]] = (uint8_t)i;
}

static uint32_t pack_perm(const FsaPerm *p) {
    uint32_t u = 0;
    for (int i = 0; i < 8; i++) u |= (uint32_t)(p->p[i] & 7u) << (3 * i);
    return u;
}
static void unpack_perm(uint32_t u, FsaPerm *p) {
    for (int i = 0; i < 8; i++) p->p[i] = (uint8_t)((u >> (3 * i)) & 7u);
}

int fsa_group_solve(const FsaPerm *target, const FsaPerm *gens, int ng, int max_depth,
                    int *word, int word_cap, int *expanded) {
    if (ng < 1 || ng > 6 || max_depth < 0 || max_depth > 8) return -1;
    enum { CAP = 8192 };
    uint32_t state[CAP];
    int parent[CAP];
    int8_t gen_used[CAP];
    int depth_of[CAP];
    int n = 1;
    FsaPerm id;
    fsa_perm_id(&id);
    state[0] = pack_perm(&id);
    parent[0] = -1;
    gen_used[0] = -1;
    depth_of[0] = 0;
    uint32_t goal = pack_perm(target);
    int found = goal == state[0] ? 0 : -1;
    for (int head = 0; head < n && found < 0; head++) {
        if (depth_of[head] >= max_depth) continue;
        FsaPerm cur;
        unpack_perm(state[head], &cur);
        for (int g = 0; g < ng; g++) {
            FsaPerm nxt;
            fsa_perm_mul(&gens[g], &cur, &nxt);
            uint32_t pk = pack_perm(&nxt);
            int seen = 0;
            for (int i = 0; i < n; i++) if (state[i] == pk) { seen = 1; break; }
            if (seen) continue;
            if (n >= CAP) break;
            state[n] = pk;
            parent[n] = head;
            gen_used[n] = (int8_t)g;
            depth_of[n] = depth_of[head] + 1;
            if (pk == goal) found = n;
            n++;
        }
    }
    if (expanded) *expanded = n;
    if (found < 0) return -1;
    int len = depth_of[found];
    if (len > word_cap) return -1;
    int i = found;
    for (int k = len - 1; k >= 0; k--) {
        word[k] = gen_used[i];
        i = parent[i];
    }
    return len;
}

void fsa_sierpinski_assemble(uint8_t *row_major, int rows, int cols) {
    if (rows < 1 || cols < 1) return;
    memset(row_major, 0, (size_t)rows * (size_t)cols);
    row_major[0] = 1;
    for (int y = 1; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            uint8_t up = row_major[(y - 1) * cols + x];
            uint8_t left = (x > 0) ? row_major[(y - 1) * cols + (x - 1)] : 0;
            row_major[y * cols + x] = (uint8_t)(up ^ left);
        }
    }
}

int fsa_sierpinski_ok(const uint8_t *row_major, int rows, int cols) {
    for (int y = 0; y < rows; y++) {
        for (int x = 0; x < cols; x++) {
            int expect = (x <= y) && ((x & y) == x);
            if ((row_major[y * cols + x] & 1) != expect) return 0;
        }
    }
    return 1;
}

void fsa_vsa_bind(const int8_t *a, const int8_t *b, int8_t *o, int n) {
    for (int i = 0; i < n; i++) {
        int p = (int)a[i] * (int)b[i];
        o[i] = (int8_t)(p > 0 ? 1 : (p < 0 ? -1 : 0));
    }
}
void fsa_vsa_bundle(const int8_t *a, const int8_t *b, int8_t *o, int n) {
    for (int i = 0; i < n; i++) {
        int s = (int)a[i] + (int)b[i];
        o[i] = (int8_t)(s > 0 ? 1 : (s < 0 ? -1 : 1));
    }
}
void fsa_vsa_permute(const int8_t *a, int8_t *o, int n, int shift) {
    if (n <= 0) return;
    int s = shift % n;
    if (s < 0) s += n;
    for (int i = 0; i < n; i++) o[i] = a[(i + s) % n];
}
int64_t fsa_vsa_dot(const int8_t *a, const int8_t *b, int n) {
    int64_t s = 0;
    for (int i = 0; i < n; i++) s += (int64_t)a[i] * (int64_t)b[i];
    return s;
}
