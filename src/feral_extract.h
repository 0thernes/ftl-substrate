/* Portions derived from tsotchke/moonlab src/applications/qrng_di.h @ 962a02a4.
   Copyright (c) 2024-2026 tsotchke. SPDX-License-Identifier: MIT.
   Modified by Alex Donahue (0thernes) for FTL, 2026-12-14.
   qrng_di_min_entropy_from_chsh is the Pironio 2010 formula. It is not
   an entropy source and is not fed by a state-vector simulator.
*/
#ifndef FTL_FERAL_EXTRACT_H
#define FTL_FERAL_EXTRACT_H
#include <stddef.h>
#include <stdint.h>
double qrng_di_min_entropy_from_chsh(double chsh);
int qrng_di_toeplitz_extract(const uint8_t *raw, size_t n_in,
                             const uint8_t *seed, size_t n_seed,
                             uint8_t *out, size_t n_out);
size_t qrng_di_raw_bytes_for_output(double chsh, size_t n_out, size_t epsilon_bits);
#endif
