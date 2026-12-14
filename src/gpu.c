#include "fsa.h"
#include <stdio.h>
#include <string.h>

/* The massively parallel executor behind the same int8 dot as the ISA.
   A real device dispatch needs a Vulkan loader and a GPU. v0 reports that
   honestly and keeps the AVX2 path as the measured fast executor.
   The compute shader lives in hw/gpu/dot_i8.comp. */
int fsa_gpu_dot_i8(const int8_t *a, const int8_t *b, int n, int64_t *out, char *note, int nlen) {
    (void)a; (void)b; (void)n; (void)out;
    const char *msg = "no Vulkan device dispatch in v0; shader is hw/gpu/dot_i8.comp; CPU AVX2 is the measured backend";
#if defined(__linux__)
    FILE *f = fopen("/usr/lib/x86_64-linux-gnu/libvulkan.so.1", "rb");
    if (!f) f = fopen("/usr/lib/libvulkan.so.1", "rb");
    if (f) {
        fclose(f);
        msg = "libvulkan is installed; compute dispatch is still roadmap (no timed kernel in v0)";
    }
#endif
    if (note && nlen > 0) snprintf(note, (size_t)nlen, "%s", msg);
    return -1;
}
