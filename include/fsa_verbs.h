#ifndef FSA_VERBS_H
#define FSA_VERBS_H
/* Creature-body verb sub-ISA. Not the FSA-1 opcode map.
   Every 16-bit pattern is a legal word. a = 0 is identity.
   Docs: docs/VERBS.md docs/SOUP.md docs/VIEWER.md */
#include <stdint.h>
#include <stdio.h>

#define FSA_VERB_EXT 0x003Fu /* TRANSLATE, a=0, b=7, c=7: prefix, else identity */
#define FSA_VERB_NCORE 48
#define FSA_CAT_BASE 64
#define FSA_MACRO_BASE 1000000ull

enum {
    FSA_VB_TRANSLATE = 0, FSA_VB_ROTATE, FSA_VB_SCALE, FSA_VB_SHEAR, FSA_VB_REFLECT,
    FSA_VB_TWIST, FSA_VB_BEND, FSA_VB_FOLD, FSA_VB_INVERT, FSA_VB_GLUE, FSA_VB_PROJECT4,
    FSA_VB_GROW, FSA_VB_CUT, FSA_VB_SPLIT, FSA_VB_MERGE, FSA_VB_PHASE,
    FSA_VB_DRIVE, FSA_VB_DAMP, FSA_VB_OSC, FSA_VB_NOISE, FSA_VB_DELAY, FSA_VB_FEEDBACK,
    FSA_VB_THRESH, FSA_VB_SMOOTH, FSA_VB_SHARPEN, FSA_VB_QUANT,
    FSA_VB_SENSE, FSA_VB_ATTRACT, FSA_VB_REPEL, FSA_VB_ADHERE, FSA_VB_ENCLOSE,
    FSA_VB_EXCHANGE, FSA_VB_EMIT, FSA_VB_ABSORB, FSA_VB_ALIGN, FSA_VB_COUPLE,
    FSA_VB_COLOR, FSA_VB_BLEND, FSA_VB_COPY, FSA_VB_SELECT, FSA_VB_RANK, FSA_VB_ACCUM,
    FSA_VB_SCRAMBLE, FSA_VB_COMPRESS, FSA_VB_DECAY, FSA_VB_ADAPT, FSA_VB_SYMMETRIZE, FSA_VB_CA
};

enum { FSA_VX_CALL = 0, FSA_VX_PARAM, FSA_VX_DEF, FSA_VX_COLOR, FSA_VX_GLYPH, FSA_VX_NODE, FSA_VX_SKIP, FSA_VX_MACRO };

enum { FSA_NODE_FX = 0, FSA_NODE_MAT = 1, FSA_NODE_STYLE = 2, FSA_NODE_MIX = 3 };
/* Mixing operators from MIXING.md. Inputs are child nodes. N is unbounded. */
enum {
    FSA_MIX_BLEND = 0, FSA_MIX_STACK, FSA_MIX_MASK, FSA_MIX_SPLICE, FSA_MIX_MORPH,
    FSA_MIX_PARTS, FSA_MIX_ALTERNATE, FSA_MIX_SWITCH, FSA_MIX_NEST, FSA_MIX_MACRO,
    FSA_MIX_DUP, FSA_MIX_DELETE, FSA_MIX_WARP, FSA_MIX_SYMMETRY, FSA_MIX_GRAFT, FSA_MIX_CSG,
    FSA_MIX_N
};
enum { FSA_GENE_NAME = 0, FSA_GENE_PARAM = 1, FSA_GENE_IMPL = 2, FSA_GENE_FAMILY = 3 };
enum { FSA_SCOPE_CREATURE = 0, FSA_SCOPE_PART = 1, FSA_SCOPE_LAYER = 2 };

/* Seed material channels. A starting vocabulary, not a cap. */
enum {
    FSA_MAT_L = 0, FSA_MAT_C, FSA_MAT_H, FSA_MAT_HDR, FSA_MAT_EMIT, FSA_MAT_OPACITY,
    FSA_MAT_SSS, FSA_MAT_SPEC, FSA_MAT_ROUGH, FSA_MAT_METAL, FSA_MAT_IRID, FSA_MAT_SPARKLE,
    FSA_MAT_SHIMMER, FSA_MAT_FLUOR, FSA_MAT_IOR, FSA_MAT_DISPERSE, FSA_MAT_CAUSTIC,
    FSA_MAT_BLOOM, FSA_MAT_CHROMA, FSA_MAT_HOLO, FSA_MAT_BLACKBODY, FSA_MAT_NSEED
};
/* Seed render styles. Same rule: macros extend the set. */
enum {
    FSA_ST_INK = 0, FSA_ST_WATER, FSA_ST_POINT, FSA_ST_HALF, FSA_ST_GLYPH, FSA_ST_VOXEL,
    FSA_ST_WIRE, FSA_ST_CLOUD, FSA_ST_GLASS, FSA_ST_CEL, FSA_ST_HATCH, FSA_ST_RISO,
    FSA_ST_NEON, FSA_ST_BLUE, FSA_ST_IFS, FSA_ST_SDF, FSA_ST_TRAIL, FSA_ST_STACK,
    FSA_ST_NSEED
};
enum {
    FSA_FX_WARP = 0, FSA_FX_KALEIDO, FSA_FX_FRACTAL, FSA_FX_HYPER, FSA_FX_STREAK,
    FSA_FX_RD, FSA_FX_TUNNEL, FSA_FX_RELIEF, FSA_FX_CHROMA, FSA_FX_TRAIL,
    FSA_FX_GLITCH, FSA_FX_NOISE, FSA_FX_BLOOM, FSA_FX_IRID, FSA_FX_NSEED
};

enum {
    FSA_ENT_RDSEED = 0, FSA_ENT_RDRAND, FSA_ENT_BCRYPT, FSA_ENT_GETRANDOM,
    FSA_ENT_DEVRANDOM, FSA_ENT_DEVURANDOM, FSA_ENT_JITTER, FSA_ENT_COUNT
};
enum { FSA_ENT_OK = 0, FSA_ENT_FAIL = 1, FSA_ENT_HEALTH = 2, FSA_ENT_HALT = 3 };

typedef struct {
    uint32_t rct_count, apt_count, apt_pos, samples;
    uint32_t rct_cut, apt_cut;
    uint8_t rct_last, apt_first, rct_init;
    uint8_t apt[512];
    double mcv_bits;
    int rejected, startup_done;
} FsaHealth;

typedef struct {
    int halted, reason, replay;
    uint32_t mask;
    uint32_t last_source;
    uint32_t fails[FSA_ENT_COUNT];
    uint32_t draws_ok;
    uint8_t chain[32];
    uint8_t *journal;
    uint32_t jlen, jcap, replay_at;
    FsaHealth health[FSA_ENT_COUNT];
    int present[FSA_ENT_COUNT];
} FsaFeral;

typedef struct {
    uint32_t cls, kind, parent, scope_i;
    uint16_t blend, flags, scope, nparam, nmod;
    int32_t anim, phase;
    int32_t style_ix; /* catalog row, or -1. Mix nodes use kind as the operator. */
    int32_t *param;
    uint8_t *mod_src;
    int32_t *mod_amt;
} FsaNode;

typedef struct {
    int32_t x, y, z, w, vx, vy, vz, vw, radius, solidity;
    uint32_t glyph, glyph_to;
    int32_t morph;
    int32_t L, C, H, emit, opacity, spec, rough, metal;
    uint32_t appear_hash;
} FsaPart;

typedef struct FsaSoupCreature {
    uint64_t id, parent;
    int alive;
    uint16_t *genome;
    uint32_t glen, gcap;
    FsaPart *parts;
    uint32_t nparts, pcap;
    int32_t atp, stores, tissue;
    int32_t sense[8], acc, phase, gate, stress, osc;
    int32_t restx, resty;
    int age, starved;
    uint32_t last_verbs;
    int32_t resp_dx, resp_dy;
    int glue;
    uint32_t ca;
    FsaNode *node;
    uint32_t nnode, nodecap;
    uint32_t style_hash;
} FsaSoupCreature;

typedef struct {
    uint32_t ca, pa, cb, pb;
    int32_t rest, strength;
} FsaBond;

typedef struct {
    int32_t cx, cy;
    int32_t quanta;
} FsaField;

typedef struct {
    uint64_t id, parent_id, creator, body_hash;
    uint32_t birth_tick, uses, holders;
    int cls; /* 0 verb words, 1 fx, 2 mat, 3 style */
    int visual_only;
    char name[40];
    uint16_t *body;
    uint32_t body_len;
    FsaNode *nodes;
    uint32_t nnodes;
    uint8_t *key;
    uint32_t key_len;
} FsaVocab;

typedef struct {
    char id[12];
    char name[40];
    uint8_t verb[4];
    uint8_t nverb;
    uint8_t local;
    uint8_t sim; /* 0 state, 1 visual-only, 2 state+appearance */
} FsaCatOp;

typedef struct FsaSoup {
    FsaLedger led;
    FsaSoupCreature *c;
    uint32_t n, cap;
    FsaBond *bond;
    uint32_t nbond, bcap;
    FsaField *field;
    uint32_t nfield, fcap;
    FsaVocab *vocab;
    uint32_t nv, vcap;
    uint32_t *usage; /* 65536 compact words */
    uint64_t ext_uses;
    uint64_t verbs_fired, verbs_identity, verbs_local_noop, verbs_unpaid;
    uint32_t births, deaths;
    uint32_t seed, tick, rand_i;
    int selection; /* 1 survive/reproduce by energy, 0 random survival */
    int feral_on;
    FsaFeral feral;
    int halted;
    uint64_t next_id, next_vocab;
    int ui_open;
    uint64_t ui_frames;
    uint32_t *order;
    uint32_t nord;
    /* Safety ceiling for a runaway macro. 0 selects 2^20. Hitting it is logged
       in guard_hits. Ordinary stops are an empty ATP wallet. */
    uint64_t guard_ceiling;
    uint64_t guard_hits;
    uint64_t tick_steps;
} FsaSoup;

typedef struct {
    uint32_t seed;
    int n;
    int selection;
    int feral;
    int atp, tissue, stores, patch;
    int genome_len; /* 0 = variable from the seed */
    const char *replay_path; /* feral journal to replay; lab if null */
} FsaSoupCfg;

typedef struct {
    int verb;
    int32_t amount, rate;
    int32_t axis[4];
    int naxis;
    int identity, local, inverse;
    uint16_t raw;
} FsaVerbOp;

uint16_t fsa_verb_pack(int verb, int a, int b, int c);
void fsa_verb_decode(uint16_t w, FsaVerbOp *o);
const char *fsa_verb_name(int verb);
int fsa_verb_is_local(int verb);
int fsa_verb_is_decorative_fx(int kind);
int fsa_verb_is_decorative_mat(int kind);

int fsa_catalog_load(const char *path);
int fsa_catalog_count(void);
const FsaCatOp *fsa_catalog_at(int i);
int fsa_catalog_find(const char *name);

void fsa_feral_init(FsaFeral *f, uint32_t mask);
void fsa_feral_free(FsaFeral *f);
int fsa_feral_draw(FsaFeral *f, uint8_t *out, int n, int domain);
int fsa_feral_save(const FsaFeral *f, const char *path);
int fsa_feral_load(FsaFeral *f, const char *path);
int fsa_feral_check(const FsaFeral *f);
const char *fsa_feral_source_name(int src);
uint32_t fsa_health_rct_cutoff(double h);
uint32_t fsa_health_apt_cutoff(double h, uint32_t window);
double fsa_health_mcv(const uint8_t *s, int n);
int fsa_health_feed(FsaHealth *h, const uint8_t *s, int n);

void fsa_soup_cfg_default(FsaSoupCfg *k);
int fsa_soup_init(FsaSoup *s, const FsaSoupCfg *k);
void fsa_soup_free(FsaSoup *s);
int fsa_soup_tick(FsaSoup *s);
void fsa_soup_hash(const FsaSoup *s, uint8_t out[32]);
int fsa_soup_write_json(const FsaSoup *s, FILE *fp);
int fsa_verb_exec(FsaSoup *s, uint32_t ci);
uint32_t fsa_soup_rand(FsaSoup *s, uint64_t entity, uint32_t purpose);

int fsa_node_add(FsaSoupCreature *c, uint32_t cls, uint32_t kind, uint32_t parent,
                 uint16_t blend, uint16_t flags, uint16_t scope, uint32_t scope_i,
                 const int32_t *param, int nparam);
uint64_t fsa_node_macro(FsaSoup *s, FsaSoupCreature *c, uint32_t cls,
                        const char *name, uint32_t first, uint32_t count);
void fsa_eval_look(FsaSoup *s, FsaSoupCreature *c);
void fsa_rd_params(const FsaSoupCreature *c, int32_t *feed_q16, int32_t *kill_q16);
int fsa_glyph_coverage(const char *path);
int fsa_glyph_planes(int *bmp, int *upper);
int fsa_glyph_sdf(uint32_t cp, uint8_t *out, int dim);
typedef struct {
    uint32_t ticks;
    int pop;
    double diversity;
    int novel;
    int births, deaths;
    int min_pop;
} FsaSoupSample;
int fsa_soup_long(uint32_t seed, int selection, uint32_t ticks, FsaSoupSample *out);
/* Fixed-N replacement on verb genomes. Births equal deaths. The test can fail. */
int fsa_soup_moran(uint32_t seed, int n, int ticks, int selection, FsaSoupSample *out);

int fsa_style_load(const char *path);
int fsa_style_count(void);
void fsa_style_status_counts(int *impl, int *param, int *name_only);
void fsa_style_tier_counts(int *own, int *family, int *param, int *name_only);
int fsa_style_status(int index);
const char *fsa_style_id(int index);
int fsa_style_find_id(const char *id);
int32_t fsa_mix_blend(const int32_t *v, const int32_t *w, int n);
int32_t fsa_mix_morph(int32_t a, int32_t b, int32_t t_q16);
int32_t fsa_mix_switch(int32_t energy, int32_t threshold, int32_t a, int32_t b);
int32_t fsa_mix_csg(int32_t a, int32_t b, int smooth_q16);
int32_t fsa_mix_splice(int32_t a, int32_t b, int cut_bits);
int32_t fsa_mix_part(int part, const int32_t *v, int n);
int32_t fsa_mix_dup(int32_t a, int copies);
int32_t fsa_mix_graft(int32_t host, int32_t donor, int shift);
void fsa_style_tick(FsaSoup *s, FsaSoupCreature *c);
int fsa_mix_apply(FsaSoup *s, FsaSoupCreature *c, int node, int32_t *L, int32_t *C, int32_t *H);
int fsa_soup_probe(const FsaSoup *s, uint32_t ci, int32_t *dx, int32_t *dy);

int fsa_demo_soup(FILE *out, int feral, const char *dump_path);
int fsa_serve(int argc, char **argv);

/* Deterministic frame. Every channel is a function of creature state.
   See docs/VISUAL_PROVENANCE.md. Does not write the soup. */
#define FSA_CELL 32
void fsa_render_grid(const FsaSoup *s, uint8_t *rgb, int cols, int rows);
int fsa_decode_cell(const uint8_t *rgb, int cols, int rows, int index,
                    int *energy, int *lineage, int *age, uint32_t *verbs);
typedef struct {
    int n, n_lineage;
    double energy, lineage, age, verb_bits;
} FsaDecodeScore;
void fsa_decode_score(const FsaSoup *s, FsaDecodeScore *o);
/* Integer per-cell step. The CPU reference and the shader twin must match.
   The WGSL in viewer/cell_update.wgsl is the GPU spelling of fsa_cell_shader. */
void fsa_cell_cpu(int32_t *x, int32_t *y, int32_t *vx, int32_t *vy, int n);
void fsa_cell_shader(int32_t *x, int32_t *y, int32_t *vx, int32_t *vy, int n);

double fsa_soup_diversity(const FsaSoup *s);
int fsa_soup_living(const FsaSoup *s);

#endif
