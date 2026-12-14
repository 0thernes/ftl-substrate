#include "fsa.h"
#include <stdint.h>
#include <string.h>

#include <immintrin.h>

#if defined(__GNUC__) || defined(__clang__)
__attribute__((target("avx2")))
#endif
int64_t fsa_dot_i8_avx2(const int8_t *a, const int8_t *b, int n) {
    int i = 0;
    int64_t s = 0;
    __m256i acc = _mm256_setzero_si256();
    int pending = 0;
    for (; i + 16 <= n; i += 16) {
        __m128i va = _mm_loadu_si128((const __m128i *)(a + i));
        __m128i vb = _mm_loadu_si128((const __m128i *)(b + i));
        __m256i wa = _mm256_cvtepi8_epi16(va);
        __m256i wb = _mm256_cvtepi8_epi16(vb);
        __m256i prod = _mm256_madd_epi16(wa, wb);
        acc = _mm256_add_epi32(acc, prod);
        pending++;
        if (pending == 256) {
            int32_t tmp[8];
            _mm256_storeu_si256((__m256i *)tmp, acc);
            for (int k = 0; k < 8; k++) s += tmp[k];
            acc = _mm256_setzero_si256();
            pending = 0;
        }
    }
    if (pending) {
        int32_t tmp[8];
        _mm256_storeu_si256((__m256i *)tmp, acc);
        for (int k = 0; k < 8; k++) s += tmp[k];
    }
    for (; i < n; i++) s += (int64_t)a[i] * (int64_t)b[i];
    return s;
}

#if defined(__GNUC__) || defined(__clang__)
__attribute__((target("avx2,avxvnni")))
#endif
int64_t fsa_dot_i8_vnni_impl(const int8_t *a, const int8_t *b, int n) {
    /* sum (a_i * b_i) = sum((a_i+128) * b_i) - 128 * sum(b_i), exact in int64
       while each 32-lane partial stays in range. a is biased to uint8. */
    int i = 0;
    int64_t s = 0;
    int64_t sumb = 0;
    __m256i acc = _mm256_setzero_si256();
    int pending = 0;
    for (; i + 32 <= n; i += 32) {
        uint8_t au[32];
        for (int k = 0; k < 32; k++) {
            au[k] = (uint8_t)((int)a[i + k] + 128);
            sumb += b[i + k];
        }
        __m256i va = _mm256_loadu_si256((const __m256i *)au);
        __m256i vb = _mm256_loadu_si256((const __m256i *)(b + i));
#if defined(__AVXVNNI__) || defined(__GNUC__) || defined(__clang__)
        acc = _mm256_dpbusd_avx_epi32(acc, va, vb);
#else
        (void)va; (void)vb;
#endif
        pending++;
        if (pending == 64) {
            int32_t tmp[8];
            _mm256_storeu_si256((__m256i *)tmp, acc);
            for (int k = 0; k < 8; k++) s += tmp[k];
            acc = _mm256_setzero_si256();
            pending = 0;
        }
    }
    if (pending) {
        int32_t tmp[8];
        _mm256_storeu_si256((__m256i *)tmp, acc);
        for (int k = 0; k < 8; k++) s += tmp[k];
    }
    for (; i < n; i++) {
        s += (int64_t)((int)a[i] + 128) * (int64_t)b[i];
        sumb += b[i];
    }
    return s - 128 * sumb;
}
