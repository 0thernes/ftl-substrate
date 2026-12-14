#include "fsa.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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

static double sec_since(clock_t t0) {
    return (double)(clock() - t0) / (double)CLOCKS_PER_SEC;
}

int fsa_gpu_report(FILE *out, const char *json_path) {
    static const int counts[] = {100, 1000, 10000, 100000};
    FILE *jf = json_path ? fopen(json_path, "wb") : 0;
    FILE *dst = jf ? jf : out;
    if (!dst) return 1;
    fprintf(dst, "{\n  \"cpu_reference\": \"fsa_cell_shader\",\n");
    fprintf(dst, "  \"gpu_fps\": null,\n  \"gpu_vram_bytes\": null,\n");
    fprintf(dst, "  \"note\": \"CPU cell steps are measured here. GPU FPS and VRAM stay null until scripts/gpu-report.ps1 runs the WebGPU dispatch on a machine with an adapter. Allocated buffer bytes in that report are not a DXGI reading.\",\n");
    fprintf(dst, "  \"counts\": [\n");
    for (int c = 0; c < 4; c++) {
        int n = counts[c];
        int32_t *x = (int32_t *)malloc((size_t)n * 4 * sizeof(int32_t));
        int32_t *y = x + n;
        int32_t *vx = y + n;
        int32_t *vy = vx + n;
        int32_t *x2 = (int32_t *)malloc((size_t)n * 4 * sizeof(int32_t));
        int32_t *y2 = x2 + n;
        int32_t *vx2 = y2 + n;
        int32_t *vy2 = vx2 + n;
        if (!x || !x2) { free(x); free(x2); if (jf) fclose(jf); return 1; }
        for (int i = 0; i < n; i++) {
            x[i] = x2[i] = (int32_t)((i * 17) - n);
            y[i] = y2[i] = (int32_t)((i * 3) % 1000);
            vx[i] = vx2[i] = (int32_t)(i % 9);
            vy[i] = vy2[i] = (int32_t)(3 - (i % 5));
        }
        const int steps = 20;
        clock_t t0 = clock();
        for (int s = 0; s < steps; s++) fsa_cell_cpu(x, y, vx, vy, n);
        double cpu_s = sec_since(t0);
        t0 = clock();
        for (int s = 0; s < steps; s++) fsa_cell_shader(x2, y2, vx2, vy2, n);
        double shader_s = sec_since(t0);
        int mismatch = 0;
        for (int i = 0; i < n; i++) {
            if (x[i] != x2[i] || y[i] != y2[i] || vx[i] != vx2[i] || vy[i] != vy2[i]) mismatch++;
        }
        double cpu_sps = cpu_s > 0 ? (double)steps / cpu_s : 0;
        fprintf(dst,
                "    {\"creatures\": %d, \"steps\": %d, \"cpu_shader_mismatches\": %d, \"bit_exact\": %s, \"cpu_steps_per_s\": %.3f, \"shader_twin_steps_per_s\": %.3f}%s\n",
                n, steps, mismatch, mismatch ? "false" : "true", cpu_sps, shader_s > 0 ? (double)steps / shader_s : 0,
                c == 3 ? "" : ",");
        free(x);
        free(x2);
        if (out && dst != out) {
            fprintf(out, "gpu-report creatures %d mismatches %d cpu_steps_per_s %.3f\n", n, mismatch, cpu_sps);
        }
    }
    fprintf(dst, "  ]\n}\n");
    if (jf) fclose(jf);
    if (out && jf) fprintf(out, "wrote %s\n", json_path);
    return 0;
}
