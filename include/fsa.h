#ifndef FSA_H
#define FSA_H
/* FTL Substrate Architecture (FSA-1) public contract.
   Human docs: docs/ISA.md, docs/NUMBERS.md, docs/WORLD.md.
   Every 16-bit instruction word is legal. Addresses wrap. No null, no UB. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#define FSA_VERSION "0.1.0"
#ifndef FSA_GIT_SHA
#define FSA_GIT_SHA "unknown"
#endif

enum {
    FSA_OP_NOP = 0x00, FSA_OP_HALT, FSA_OP_IMM, FSA_OP_JMP, FSA_OP_BRA, FSA_OP_BZ, FSA_OP_BN, FSA_OP_CALL,
    FSA_OP_RET, FSA_OP_YIELD, FSA_OP_ADD, FSA_OP_SUB, FSA_OP_AND, FSA_OP_OR, FSA_OP_XOR, FSA_OP_SHL,
    FSA_OP_SHR, FSA_OP_MOV, FSA_OP_LI, FSA_OP_CMP, FSA_OP_NEG, FSA_OP_MUL, FSA_OP_DIV, FSA_OP_MOD,
    FSA_OP_TADD, FSA_OP_TSUB, FSA_OP_TNEG, FSA_OP_TMUL, FSA_OP_TCMP, FSA_OP_TPACK, FSA_OP_TUNP, FSA_OP_TDOT,
    FSA_OP_PADD, FSA_OP_PMUL, FSA_OP_PSUB, FSA_OP_PFROMI, FSA_OP_PTOI, FSA_OP_RADD, FSA_OP_RMUL, FSA_OP_RFROMI,
    FSA_OP_RTOI, FSA_OP_LD, FSA_OP_ST, FSA_OP_LD32, FSA_OP_ST32, FSA_OP_COPY, FSA_OP_PC, FSA_OP_FORK,
    FSA_OP_MUT, FSA_OP_XOVER, FSA_OP_PHX, FSA_OP_EMOVE, FSA_OP_ESINK, FSA_OP_EREAD, FSA_OP_SPIKE, FSA_OP_NEIGH,
    FSA_OP_CA, FSA_OP_GP, FSA_OP_ROT, FSA_OP_PERM, FSA_OP_BIND, FSA_OP_BNDL, FSA_OP_TILE, FSA_OP_SCAN
};
#define FSA_OP_COUNT 64

static inline uint16_t fsa_enc(int op, int rd, int rs, int imm4) {
    return (uint16_t)(((op & 63) << 10) | ((rd & 7) << 7) | ((rs & 7) << 4) | (imm4 & 15));
}
static inline int fsa_op(uint16_t w) { return (w >> 10) & 63; }
static inline int fsa_rd(uint16_t w) { return (w >> 7) & 7; }
static inline int fsa_rs(uint16_t w) { return (w >> 4) & 7; }
static inline int fsa_imm4(uint16_t w) { return w & 15; }

const char *fsa_op_name(int op);

/* ---- sha256 ---- */
void fsa_sha256(const void *data, size_t n, uint8_t out[32]);
void fsa_sha256_hex(const uint8_t dig[32], char out[65]);

/* ---- philox4x32-10 (Random123). Round then key-bump. ---- */
void fsa_philox4x32_10(const uint32_t ctr[4], const uint32_t key[2], uint32_t out[4]);

enum { FSA_DOM_WORLD = 1, FSA_DOM_ENTITY = 2, FSA_DOM_ORGAN = 3, FSA_DOM_QUANT = 4 };
enum { FSA_PUR_DRAW = 1, FSA_PUR_MUT = 2, FSA_PUR_ROUND = 3, FSA_PUR_TILE = 4 };
/* key/counter packing version 1. See docs/NUMBERS.md. */
void fsa_philox_draw(uint32_t seed, uint32_t domain, uint32_t entity, uint32_t organ,
                     uint32_t tick, uint32_t purpose, uint32_t draw_idx, uint32_t out[4]);
uint32_t fsa_philox_u32(uint32_t seed, uint32_t domain, uint32_t entity, uint32_t organ,
                        uint32_t tick, uint32_t purpose, uint32_t draw_idx);

enum { FSA_SEED_PRACTICE = 1, FSA_SEED_TUNING = 2, FSA_SEED_LOCKED = 3, FSA_SEED_OTHER = 0 };
int fsa_seed_class(uint32_t seed); /* practice 100-999, tuning 2000-2999, locked >= 5000 */

/* ---- balanced ternary ---- */
static inline int fsa_trit_dec(unsigned e) {
    if (e == 1u) return 1;
    if (e == 2u) return -1;
    return 0; /* 00 and 11 both mean 0: every bit pattern is a value */
}
static inline unsigned fsa_trit_enc(int v) {
    if (v > 0) return 1u;
    if (v < 0) return 2u;
    return 0u;
}
/* 9 trits in the low 18 bits, trit 0 in bits [1:0]. Range is +/- (3^9-1)/2 = +/-9841. */
#define FSA_TRIT9_MAX 9841
int fsa_trit9_from_u(uint32_t bits);
uint32_t fsa_trit9_to_u(int v); /* saturates to +/- FSA_TRIT9_MAX */
int fsa_trit9_add(int a, int b, int *sat);
int fsa_trit9_mul(int a, int b, int *sat);
uint8_t fsa_pack5(const int t[5]); /* 5 trits, base-3, digit 0/1/2 = 0/+1/-1 */
void fsa_unpack5(uint8_t b, int t[5]); /* bytes >= 243 reduce mod 243 */

/* 32-synapse blocks. Byte counts match the v3 errata (ALF-003 / HW04). */
#define FSA_TERN_BLOCK 19
#define FSA_INT4_BLOCK 28
void fsa_tern_block_pack(uint8_t out[FSA_TERN_BLOCK], const int w[32], int16_t scale_q8_8,
                         uint16_t col, uint16_t row, uint16_t delay, uint8_t structural, uint8_t lesion);
int fsa_tern_block_unpack(const uint8_t in[FSA_TERN_BLOCK], int w[32], int16_t *scale_q8_8,
                          uint16_t *col, uint16_t *row, uint16_t *delay, int *checksum_ok);
void fsa_int4_block_pack(uint8_t out[FSA_INT4_BLOCK], const int w[32], uint16_t scale_fp16,
                         uint16_t tile, const uint8_t masks[8]);
void fsa_int4_block_unpack(const uint8_t in[FSA_INT4_BLOCK], int w[32], uint16_t *scale_fp16,
                           uint16_t *tile, uint8_t masks[8]);

/* ---- posit16 es=1 ---- */
#define FSA_POSIT16_NAR 0x8000u
int fsa_posit16_is_nar(uint16_t p);
int fsa_posit16_decode(uint16_t p, int64_t *mag, int *exp2); /* 0 ok, -1 NaR. value = mag * 2^exp2 */
uint16_t fsa_posit16_from_dyadic(int64_t mag, int exp2);
uint16_t fsa_posit16_from_i32(int32_t v);
int32_t fsa_posit16_to_i32(uint16_t p, int *nar); /* trunc toward 0; saturates */
double fsa_posit16_to_f64(uint16_t p); /* exact for every non-NaR posit16; NaN if NaR */
uint16_t fsa_posit16_add(uint16_t a, uint16_t b);
uint16_t fsa_posit16_sub(uint16_t a, uint16_t b);
uint16_t fsa_posit16_mul(uint16_t a, uint16_t b);

/* ---- RNS moduli {7,8,9,11}, dynamic range 5544 ---- */
#define FSA_RNS_M 5544
void fsa_rns_from_int(int x, uint8_t r[4]);
int fsa_rns_to_int(const uint8_t r[4]); /* 0 .. M-1 */
void fsa_rns_add(const uint8_t a[4], const uint8_t b[4], uint8_t o[4]);
void fsa_rns_mul(const uint8_t a[4], const uint8_t b[4], uint8_t o[4]);

/* ---- Q16.16, round-half-away-from-zero, saturating. Not a ledger format. ---- */
int32_t fsa_qmul(int32_t a, int32_t b);
int32_t fsa_qadd(int32_t a, int32_t b);

/* ---- small float codecs (storage). Arithmetic is wider; see docs. ---- */
uint16_t fsa_f64_to_fp16(double x);
double fsa_fp16_to_f64(uint16_t h);
uint16_t fsa_f64_to_bf16(double x);
double fsa_bf16_to_f64(uint16_t h);
uint8_t fsa_f64_to_fp8_e4m3(double x);
double fsa_fp8_e4m3_to_f64(uint8_t b);
float fsa_tf32_math(float x); /* round mantissa to 10 bits; storage stays 32. No RAM win (ALF-006). */

/* NF4 codebook (Dettmers et al., QLoRA, NeurIPS 2023), 16 levels on [-1,1]. */
double fsa_nf4_level(int idx);
int fsa_nf4_quant(double x, double scale);
double fsa_nf4_dequant(int idx, double scale);

/* MX-style block: 32 FP4 (E2M1) codes + one E8M0 scale byte. Adapter codec. */
uint8_t fsa_e2m1_encode(double x);
double fsa_e2m1_decode(uint8_t code);

/* stochastic rounding, Philox-keyed. Not a storage type (PM21). */
int32_t fsa_stoch_round(double x, uint32_t rand32);

/* binary +/-1 packed in bits: bit 1 means -1, bit 0 means +1 (XNOR-popcount friendly). */
int64_t fsa_bipolar_dot_packed(const uint32_t *a, const uint32_t *b, int nbits);

/* int8 / ternary / int4 dots. Accumulator is int64 (exact, order-independent). */
int64_t fsa_dot_i8_scalar(const int8_t *a, const int8_t *b, int n);
int64_t fsa_dot_i8(const int8_t *a, const int8_t *b, int n); /* AVX2 if the OS enables it */
int fsa_has_avx2(void);
int fsa_has_avxvnni(void);
int64_t fsa_dot_i8_vnni(const int8_t *a, const int8_t *b, int n, int *used);

/* k-WTA: keep the k largest, zero the rest. Ties keep the lower index. */
void fsa_kwta(double *x, int n, int k);

/* Watts-Strogatz-ish rewiring. edges are packed pairs (src,dst) length n*k. */
int fsa_watts_strogatz(int n, int k, int beta_q16, uint32_t seed, uint32_t *dst);

/* ---- intervals (partial native uncertainty) ---- */
typedef struct { double lo, hi; } FsaIval;
FsaIval fsa_ival(double lo, double hi);
FsaIval fsa_ival_add(FsaIval a, FsaIval b);
FsaIval fsa_ival_mul(FsaIval a, FsaIval b);

/* ---- deterministic exp / tanh / sigmoid. Horner, no libm, no FMA contraction. ---- */
double fsa_exp_det(double x);
double fsa_sigmoid_det(double x);
double fsa_tanh_det(double x);

/* ---- ledger: 11 pools, Kahan-Neumaier, never Q16.16 ---- */
enum {
    FSA_E_PATCH = 0, FSA_E_GUT, FSA_E_BLOOD, FSA_E_STORES, FSA_E_ATP, FSA_E_TISSUE,
    FSA_E_KINETIC, FSA_E_ELASTIC, FSA_E_DETRITUS, FSA_E_HEAT, FSA_E_DISS, FSA_E_NPOOLS
};
typedef struct { double sum, comp; } FsaComp;
typedef struct {
    FsaComp pool[FSA_E_NPOOLS];
    double e0, ein, eout;
    int move_rejects;
    int second_law_faults;
} FsaLedger;
void fsa_comp_add(FsaComp *a, double x);
double fsa_comp_total(FsaComp a);
void fsa_ledger_init(FsaLedger *L, const double pools[FSA_E_NPOOLS]);
double fsa_ledger_sum(const FsaLedger *L);
double fsa_ledger_drift(const FsaLedger *L); /* absolute residual */
int fsa_ledger_ok(const FsaLedger *L); /* relative < 1e-12 and no second-law fault */
/* Integer quanta are exact in FP64. Heat (9) and diss (10) are one-way sinks. */
int fsa_ledger_move(FsaLedger *L, int src, int dst, int64_t quanta);
int fsa_ledger_import(FsaLedger *L, int dst, int64_t quanta);
int fsa_ledger_export(FsaLedger *L, int src, int64_t quanta);

/* Q register guard. Bytes = 16 * 2^Q for a complex FP64 statevector, Q in 0..10. */
int fsa_q_bytes(int q, int *ok);

/* ---- VM ---- */
typedef struct FsaVM FsaVM;
struct FsaVM {
    uint8_t *mem;
    uint32_t mem_size, mask, pc, latch;
    int latch_valid;
    uint32_t r[8];
    uint32_t stack[16];
    int sp;
    int z, n, cflag;
    int sticky_div0, sticky_stack, sticky_sat;
    /* 0: DIV/MOD by zero write 0 (the default). 1: DIV by zero writes a
       transreal tag in the destination: +inf 0x40000000, -inf 0x80000000,
       nullity 0xC0000000. Those three patterns are not integer quotients
       in this mode. MOD is unchanged. */
    int arith_mode;
    uint64_t steps, energy;
    uint32_t seed, entity_id, organ_id, tick;
    uint32_t draw_idx[16];
    int halted, yielded;
    FsaLedger *ledger;
    int fork_req;
    uint32_t fork_dst, fork_src, fork_n;
    const uint32_t *perm_gen; /* optional, 3 generators * 8 bytes; default internal */
};
int fsa_vm_init(FsaVM *vm, uint32_t mem_size);
void fsa_vm_free(FsaVM *vm);
void fsa_vm_reset(FsaVM *vm);
uint16_t fsa_vm_fetch(const FsaVM *vm, uint32_t byte_addr);
/* Run until HALT, YIELD, or max_steps. Returns steps executed. Never faults on bits. */
uint64_t fsa_vm_run(FsaVM *vm, uint64_t max_steps);
void fsa_block_hash(const uint16_t *words, int n, uint8_t out[32]);

/* ---- assembler / disassembler. Canonical text is fixed-arity. ---- */
int fsa_assemble(const char *src, uint8_t *mem, uint32_t mem_size, uint32_t *nwords,
                 char *err, int errlen);
/* Disassemble nwords instructions at mem[0]. */
int fsa_disassemble(const uint8_t *mem, uint32_t nwords, char *out, int outlen);

/* ---- FTL-0 compiler (text is a view; it emits the canonical encoding) ---- */
int fsa_compile_ftl0(const char *src, uint8_t *mem, uint32_t mem_size, char *err, int errlen);

/* ---- geometry ---- */
typedef struct { int32_t c[4]; } FsaCl2; /* 1, e1, e2, e12. e1^2=e2^2=+1 */
typedef struct { int32_t c[8]; } FsaCl3; /* bit i of the index is e_{i+1}, squares +1 */
void fsa_cl2_gp(const FsaCl2 *a, const FsaCl2 *b, FsaCl2 *o);
void fsa_cl2_reverse(const FsaCl2 *a, FsaCl2 *o);
void fsa_cl2_sandwich(const FsaCl2 *r, const FsaCl2 *v, FsaCl2 *o);
void fsa_cl3_gp(const FsaCl3 *a, const FsaCl3 *b, FsaCl3 *o);
void fsa_cl3_reverse(const FsaCl3 *a, FsaCl3 *o);
void fsa_cl3_sandwich(const FsaCl3 *r, const FsaCl3 *v, FsaCl3 *o);
/* Homothety: grade g scales by k^g. Exact integer. This is the Hoberman primitive. */
void fsa_cl3_dilate(const FsaCl3 *a, int k, FsaCl3 *o);
typedef struct { int x, y, quarter; } FsaPose; /* SE(2) restricted to quarter-turns */
void fsa_pose_mul(const FsaPose *a, const FsaPose *b, FsaPose *o);
void fsa_pose_inv(const FsaPose *a, FsaPose *o);
void fsa_pose_apply(const FsaPose *a, int x, int y, int *ox, int *oy);

typedef struct { uint8_t p[8]; } FsaPerm;
void fsa_perm_id(FsaPerm *p);
void fsa_perm_mul(const FsaPerm *a, const FsaPerm *b, FsaPerm *o); /* apply b then a */
void fsa_perm_inv(const FsaPerm *a, FsaPerm *o);
int fsa_group_solve(const FsaPerm *target, const FsaPerm *gens, int ng, int max_depth,
                    int *word, int word_cap, int *expanded);

/* Wang / aTAM Sierpinski. Row y is binomial mod 2. */
void fsa_sierpinski_assemble(uint8_t *row_major, int rows, int cols);
int fsa_sierpinski_ok(const uint8_t *row_major, int rows, int cols);

/* VSA bipolar. Tie in a bundle goes to +1. */
void fsa_vsa_bind(const int8_t *a, const int8_t *b, int8_t *o, int n);
void fsa_vsa_bundle(const int8_t *a, const int8_t *b, int8_t *o, int n);
void fsa_vsa_permute(const int8_t *a, int8_t *o, int n, int shift);
int64_t fsa_vsa_dot(const int8_t *a, const int8_t *b, int n);

/* ---- cognition primitives ---- */
typedef struct { int32_t v; int refr; } FsaLif;
int fsa_lif_step(FsaLif *n, int32_t current, int32_t leak_q16, int32_t thresh);
/* Scalar CfC caricature. State in (-1,1). Coefficients are plain doubles, deterministic. */
double fsa_cfc_step(double h, double x, double wf, double wg, double wh, double dt);
/* Diagonal selective scan: s = a*s + b*x, y = c*s, Q16.16. */
int32_t fsa_scan_step(int32_t s, int32_t a, int32_t b, int32_t x);
/* dCaAP caricature: apical plateau inverts basal drive. Binary XOR on {0,1}. */
int fsa_dcaap_xor(int apical, int basal);
/* Modern Hopfield settle, patterns in {-1,0,1}, one step. recon is double[d]. */
void fsa_hopfield_step(const double *patterns, int m, int d, const double *query, double beta,
                       double *recon);
/* LSM: reservoir step. W row-major n*n int8, leak_q16, x_q16 length n. */
void fsa_lsm_step(const int8_t *W, const int8_t *Win, int n, int n_in,
                  const int32_t *x, const int32_t *u, int32_t leak_q16, int32_t *xnext);
/* JEPA-style: fit a linear predictor from context latents to target latents.
   No reconstruction of the observation. Returns train MSE before and after. */
void fsa_jepa_fit(const double *ctx, const double *tgt, int n, int d, int k,
                  double *mse_before, double *mse_after);

/* ---- HAL ---- */
typedef struct {
    int logical_cpus;
    int avx2;
    int avxvnni;
    int p_cores;
    int e_cores;
    int p_ids[32];
    int e_ids[32];
    char vendor[16];
} FsaHostInfo;
void fsa_host_info(FsaHostInfo *o);
uint64_t fsa_now_ns(void);
int fsa_parallel(int nthreads, void (*fn)(void *ctx, int tid, int nthreads), void *ctx);
/* Vulkan compute is optional. Returns 0 and writes the dot, or -1 if no device.
   out_note receives a short reason. */
int fsa_gpu_dot_i8(const int8_t *a, const int8_t *b, int n, int64_t *out, char *note, int nlen);

/* ---- world ---- */
#define FSA_MAX_CREATURES 16
#define FSA_GENOME 96
#define FSA_NET_IN 4
#define FSA_NET_H 6
#define FSA_NET_OUT 2
enum { FSA_FMT_TERN = 0, FSA_FMT_INT4 = 1, FSA_FMT_INT8 = 2 };

typedef struct {
    int alive;
    int x;
    uint8_t genome[FSA_GENOME];
    int glen;
    int fmt1, fmt2;
    int8_t w1[FSA_NET_IN * FSA_NET_H];
    int8_t w2[FSA_NET_H * FSA_NET_OUT];
    uint8_t mask1[FSA_NET_IN * FSA_NET_H];
    int A, T, pV;
    int fast_phase;
    int ticks_starved;
    uint32_t entity_id;
    uint64_t energy_used;
    int age;
    int score;
    int phase;
    int oracle;
    int frozen;
    int shuffled;
    int cosmetic;
} FsaCreature;

typedef struct {
    FsaLedger led;
    FsaCreature c[FSA_MAX_CREATURES];
    int n;
    uint32_t seed;
    uint32_t tick;
    uint32_t world_draws;
    uint32_t retired[8];
    int nretired;
    int gear_phase[5];
    uint64_t gear_fires[5];
    int food_x;
    int best_hist[64];
    int mean_hist[64];
    int nhist;
    uint64_t allocs_at_init;
    int ui_open; /* render-only; must not affect the state hash */
    uint64_t ui_frames;
    char git[48];
} FsaWorld;

extern uint64_t fsa_alloc_count;
void *fsa_alloc(size_t n);
void fsa_alloc_free(void *p);

void fsa_world_init(FsaWorld *w, uint32_t seed);
void fsa_world_free(FsaWorld *w);
void fsa_world_tick(FsaWorld *w);
/* Elitist hybrid-net evolution. Fills best_hist/mean_hist. Returns 0. */
int fsa_world_evolve(FsaWorld *w, int gens, int ticks_per);
void fsa_world_hash(const FsaWorld *w, uint8_t out[32]);
int fsa_world_snapshot(const FsaWorld *w, uint8_t *buf, int cap);
int fsa_world_restore(FsaWorld *w, const uint8_t *buf, int n);
void fsa_world_fork(const FsaWorld *src, FsaWorld *dst);
int fsa_seed_retire(FsaWorld *w, uint32_t seed);
int fsa_seed_allowed(const FsaWorld *w, uint32_t seed);

/* M011-M015 subset used by the world and by tests. */
int fsa_mm_int(int vmax, int km, int s);
void fsa_fasting_demo(int *intact_ticks, int *lesion_ticks);
int fsa_antithetic_demo(double *mean_err, double *open_err);
int fsa_ttc_forage(double glucose, double prev, double crit);

int fsa_audit_leaky(double e0, double leak);
int fsa_audit_cosmetic(int connected);
int fsa_audit_oracle_source(const char *src);
int fsa_audit_frozen(int pre, int post, int changed);
int fsa_audit_shuffled(const int *perm, int n);

/* Holm-Bonferroni. p_adj aligned with input order. */
void fsa_holm(const double *p, int m, double *p_adj);

/* Multirate microbench. Returns host speedup of the geared run vs single-rate.
   *work_ratio is the ideal R = sum(c_i/d_i)/sum(c_i) for the declared costs. */
double fsa_multirate_bench(double *work_ratio, double *geared_ns, double *single_ns);

/* Life */
void fsa_life_step(const uint8_t *cur, uint8_t *nxt, int w, int h);
void fsa_life_step_parallel(const uint8_t *cur, uint8_t *nxt, int w, int h, int threads);
int fsa_life_blinker_ok(void);

/* Demos / bench return 0 on success. */
int fsa_demo_life(FILE *out);
int fsa_demo_nn(FILE *out);
int fsa_demo_alife(FILE *out);
int fsa_demo_jepa(FILE *out);
int fsa_demo_lsm(FILE *out);
int fsa_demo_geom(FILE *out);
int fsa_demo_lev(FILE *out, const char *path);
int fsa_bench(FILE *out, int markdown);

const char *fsa_schema_json(void);

/* Op energy in abstract energy units (metered; world debits ATP). */
int fsa_op_cost(int op);

/* ---- Atlas. Classical code, finite analogues, labeled simulations. ---- */
enum {
    FSA_ATLAS_NATIVE = 0,
    FSA_ATLAS_SIMULATED = 1,
    FSA_ATLAS_ANALOGUE = 2,
    FSA_ATLAS_ART = 3,
    FSA_ATLAS_NONCOMPUTABLE = 4
};
#define FSA_TR_PINF 0x40000000u
#define FSA_TR_NINF 0x80000000u
#define FSA_TR_PHI  0xC0000000u

typedef struct {
    const char *id;
    int tier;   /* 1..5 */
    int domain; /* 1..10 */
    int status; /* FSA_ATLAS_* */
} FsaAtlasEntry;

const FsaAtlasEntry *fsa_atlas_catalog(int *n);
void fsa_atlas_counts(int by_status[5], int by_tier[6], int by_domain[11]);
int fsa_atlas_selftest(FILE *err);
int fsa_demo_atlas(FILE *out);

int fsa_levenshtein(const char *a, const char *b);
/* Pairwise sum over a word list, i < j. Returns 0 on success. */
int fsa_levenshtein_checksum(const char *path, uint64_t *sum, int *pairs, int *nwords);

/* Landauer kT ln2, joules. A lower bound to report. Not a ledger deposit. */
double fsa_landauer_j(double bits, double temp_k);
double fsa_landauer_report(const FsaLedger *L, double bits, double temp_k);

/* 32 data bits -> 39-bit extended Hamming in a uint64 (bits 0..38).
   Decode status: 0 clean, 1 single-bit corrected, 2 double-bit detected. */
uint64_t fsa_secded_encode(uint32_t data);
int fsa_secded_decode(uint64_t code, uint32_t *data);

/* Execution under the ISA word. Not host machine code, not silicon microcode.
   The reference interpreter remains the semantics. A trace runs only while the
   bytes it was built from are unchanged. */
int fsa_ucode_len(int op);
int fsa_exec_aot(FsaVM *vm, uint32_t pc, uint64_t budget);
int fsa_exec_jit(FsaVM *vm, uint64_t budget, int hot, int *used_trace);
float fsa_invsqrt_quake(float x);
int fsa_quine_ok(void);
int fsa_sled_gadget_ok(void);
int fsa_fork_budget(int budget);
int fsa_rowhammer_model(int hits, int thresh, uint8_t *victim);
uint32_t fsa_dopant_stuck(uint32_t y, int stuck);
int fsa_exec_selftest(FILE *err);

/* Humunculus: headless body, policy, and the slow specialists.
   Inspired by the owner's design study. Not a browser runtime. */
typedef struct {
    int reach_n;          /* successes out of 100 unseen episodes */
    double stuck_mean;
    double collision_mean;
    double p95_ms;
    double miss_rate;
    int seeds_better;     /* of 5 */
    double frozen_err[5];
    double adapted_err[5];
    int retain_reach;
    double curve_first, curve_last;
    char policy_hex[16];
    double stop_err, follow_err;
} FsaHumeGates;

int fsa_hume_selftest(FILE *err);
int fsa_demo_hume(FILE *out);
void fsa_hume_bench_line(FILE *out, int markdown);

/* Verb sub-ISA, soup, feral entropy. See docs/VERBS.md, docs/SOUP.md. */
#include "fsa_verbs.h"

int fsa_soft_selftest(FILE *err);
int fsa_assay_selftest(FILE *err);
int fsa_hume2_selftest(FILE *err);
int fsa_harvest_selftest(FILE *err);
int fsa_atlasgap_selftest(FILE *err);
int fsa_lineage_selftest(FILE *err);
int fsa_demo_gaps(FILE *out);

#endif
