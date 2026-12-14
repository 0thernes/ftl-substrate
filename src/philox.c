#include "fsa.h"

/* Random123 Philox4x32-10. Round uses the current key, then the key is bumped.
   Matches tests/kat_vectors in DEShawResearch/random123 (CTR, KEY, EXPECTED). */
void fsa_philox4x32_10(const uint32_t ctr[4], const uint32_t key[2], uint32_t out[4]) {
    uint32_t c0 = ctr[0], c1 = ctr[1], c2 = ctr[2], c3 = ctr[3];
    uint32_t k0 = key[0], k1 = key[1];
    for (int r = 0; r < 10; r++) {
        uint64_t p0 = (uint64_t)0xD2511F53u * c0;
        uint64_t p1 = (uint64_t)0xCD9E8D57u * c2;
        uint32_t hi0 = (uint32_t)(p0 >> 32), lo0 = (uint32_t)p0;
        uint32_t hi1 = (uint32_t)(p1 >> 32), lo1 = (uint32_t)p1;
        uint32_t n0 = hi1 ^ c1 ^ k0;
        uint32_t n1 = lo1;
        uint32_t n2 = hi0 ^ c3 ^ k1;
        uint32_t n3 = lo0;
        c0 = n0; c1 = n1; c2 = n2; c3 = n3;
        k0 += 0x9E3779B9u;
        k1 += 0xBB67AE85u;
    }
    out[0] = c0; out[1] = c1; out[2] = c2; out[3] = c3;
}

void fsa_philox_draw(uint32_t seed, uint32_t domain, uint32_t entity, uint32_t organ,
                     uint32_t tick, uint32_t purpose, uint32_t draw_idx, uint32_t out[4]) {
    /* Version 1 packing. Widths are part of the contract.
       key1 mixes version, domain and purpose so streams do not alias under
       a change of any one field. Counter holds entity, organ, tick, draw index. */
    uint32_t key[2];
    uint32_t ctr[4];
    key[0] = seed;
    key[1] = 1u ^ (domain * 0x9E3779B9u) ^ (purpose * 0x85EBCA6Bu);
    ctr[0] = entity;
    ctr[1] = organ;
    ctr[2] = tick;
    ctr[3] = draw_idx;
    fsa_philox4x32_10(ctr, key, out);
}

uint32_t fsa_philox_u32(uint32_t seed, uint32_t domain, uint32_t entity, uint32_t organ,
                        uint32_t tick, uint32_t purpose, uint32_t draw_idx) {
    uint32_t o[4];
    fsa_philox_draw(seed, domain, entity, organ, tick, purpose, draw_idx, o);
    return o[0];
}

int fsa_seed_class(uint32_t seed) {
    if (seed >= 100u && seed <= 999u) return FSA_SEED_PRACTICE;
    if (seed >= 2000u && seed <= 2999u) return FSA_SEED_TUNING;
    if (seed >= 5000u) return FSA_SEED_LOCKED;
    return FSA_SEED_OTHER;
}
