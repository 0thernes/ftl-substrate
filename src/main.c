#include "fsa.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(void) {
    fprintf(stderr,
            "ftl — FTL Substrate v%s\n"
            "  ftl demo life|nn|alife|jepa|lsm|geom|lev|atlas|hume|soup|gaps [--feral]\n"
            "  ftl serve [--port N] [--live] [--seed N] [--replay file.ndjson]\n"
            "  ftl bench [--md]\n"
            "  ftl gpu-report [out.json]\n"
            "  ftl soup-scale [n ticks]\n"
            "  ftl asm <file.fsa>\n"
            "  ftl run <file.fsa>\n"
            "  ftl dis <file.bin> [nwords]\n"
            "  ftl compile <file.ftl0>\n"
            "  ftl hal\n"
            "  ftl schema\n"
            "  ftl checks\n",
            FSA_VERSION);
}

int main(int argc, char **argv) {
    if (argc < 2) { usage(); return 2; }
    if (strcmp(argv[1], "demo") == 0) {
        if (argc < 3) { usage(); return 2; }
        if (strcmp(argv[2], "life") == 0) return fsa_demo_life(stdout);
        if (strcmp(argv[2], "nn") == 0) return fsa_demo_nn(stdout);
        if (strcmp(argv[2], "alife") == 0) return fsa_demo_alife(stdout);
        if (strcmp(argv[2], "jepa") == 0) return fsa_demo_jepa(stdout);
        if (strcmp(argv[2], "lsm") == 0) return fsa_demo_lsm(stdout);
        if (strcmp(argv[2], "geom") == 0) return fsa_demo_geom(stdout);
        if (strcmp(argv[2], "lev") == 0) return fsa_demo_lev(stdout, argc > 3 ? argv[3] : 0);
        if (strcmp(argv[2], "atlas") == 0) return fsa_demo_atlas(stdout);
        if (strcmp(argv[2], "hume") == 0) return fsa_demo_hume(stdout);
        if (strcmp(argv[2], "soup") == 0) {
            int feral = 0;
            const char *dump = 0;
            for (int i = 3; i < argc; i++) {
                if (strcmp(argv[i], "--feral") == 0) feral = 1;
                else if (strcmp(argv[i], "--long") == 0) {
                    uint32_t seeds[3] = {11u, 22u, 33u};
                    for (int a = 0; a < 3; a++) {
                        for (int sel = 1; sel >= 0; sel--) {
                            FsaSoupSample sm;
                            memset(&sm, 0, sizeof sm);
                            if (fsa_soup_long(seeds[a], sel, 100000, &sm) != 0) return 1;
                            printf("soup_long seed %u selection %d ticks %u pop %d min_pop %d diversity %.4f novel %d births %d deaths %d\n",
                                   seeds[a], sel, sm.ticks, sm.pop, sm.min_pop, sm.diversity, sm.novel, sm.births, sm.deaths);
                        }
                    }
                    return 0;
                }
                else if (strcmp(argv[i], "--dump") == 0 && i + 1 < argc) dump = argv[++i];
            }
            return fsa_demo_soup(stdout, feral, dump);
        }
        if (strcmp(argv[2], "gaps") == 0) return fsa_demo_gaps(stdout);
        usage();
        return 2;
    }
    if (strcmp(argv[1], "checks") == 0) return fsa_checks_run(stdout);
    if (strcmp(argv[1], "oevo") == 0) return fsa_oevo_report(stdout);
    if (strcmp(argv[1], "soup-scale") == 0) {
        int n = 1024;
        int ticks = 200;
        uint32_t seeds[2] = {11u, 22u};
        if (argc > 2) n = atoi(argv[2]);
        if (argc > 3) ticks = atoi(argv[3]);
        if (n < 2) n = 2;
        if (ticks < 1) ticks = 1;
        for (int a = 0; a < 2; a++) {
            for (int sel = 1; sel >= 0; sel--) {
                FsaSoupSample sm;
                memset(&sm, 0, sizeof sm);
                if (fsa_soup_moran(seeds[a], n, ticks, sel, &sm) != 0) return 1;
                printf("soup_scale seed %u selection %d n %d ticks %u pop %d min_pop %d diversity %.4f novel %d births %d deaths %d\n",
                       seeds[a], sel, n, sm.ticks, sm.pop, sm.min_pop, sm.diversity, sm.novel, sm.births, sm.deaths);
            }
        }
        return 0;
    }
    if (strcmp(argv[1], "serve") == 0) return fsa_serve(argc, argv);
    if (strcmp(argv[1], "gpu-report") == 0) {
        const char *path = argc > 2 ? argv[2] : "build/gpu-report.json";
        return fsa_gpu_report(stdout, path);
    }
    if (strcmp(argv[1], "bench") == 0) {
        int md = argc > 2 && strcmp(argv[2], "--md") == 0;
        return fsa_bench(stdout, md);
    }
    if (strcmp(argv[1], "schema") == 0) {
        fputs(fsa_schema_json(), stdout);
        return 0;
    }
    if (strcmp(argv[1], "hal") == 0) {
        FsaHostInfo h;
        fsa_host_info(&h);
        printf("vendor %s\nlogical_cpus %d\navx2 %d\navx_vnni %d\np_cores %d\ne_cores %d\n",
               h.vendor, h.logical_cpus, h.avx2, h.avxvnni, h.p_cores, h.e_cores);
        printf("p_ids");
        for (int i = 0; i < h.p_cores && i < 8; i++) printf(" %d", h.p_ids[i]);
        printf("\n");
        char note[160];
        fsa_gpu_dot_i8(0, 0, 0, 0, note, 160);
        printf("gpu %s\n", note);
        printf("git %s\n", FSA_GIT_SHA);
        return 0;
    }
    if (strcmp(argv[1], "asm") == 0 || strcmp(argv[1], "run") == 0 || strcmp(argv[1], "compile") == 0) {
        if (argc < 3) { usage(); return 2; }
        FILE *f = fopen(argv[2], "rb");
        if (!f) { perror(argv[2]); return 1; }
        char src[65536];
        size_t n = fread(src, 1, sizeof src - 1, f);
        fclose(f);
        src[n] = 0;
        FsaVM vm;
        if (fsa_vm_init(&vm, 65536)) return 1;
        char err[192];
        int rc;
        if (strcmp(argv[1], "compile") == 0) rc = fsa_compile_ftl0(src, vm.mem, vm.mem_size, err, 192);
        else {
            uint32_t nw = 0;
            rc = fsa_assemble(src, vm.mem, vm.mem_size, &nw, err, 192);
            printf("words %u\n", nw);
        }
        if (rc) { fprintf(stderr, "%s\n", err); fsa_vm_free(&vm); return 1; }
        if (strcmp(argv[1], "asm") == 0) {
            fsa_vm_free(&vm);
            return 0;
        }
        uint64_t steps = fsa_vm_run(&vm, 5000000);
        printf("r7=%u r0=%u steps=%llu halted=%d\n", vm.r[7], vm.r[0], (unsigned long long)steps, vm.halted);
        fsa_vm_free(&vm);
        return 0;
    }
    if (strcmp(argv[1], "dis") == 0) {
        if (argc < 3) { usage(); return 2; }
        FILE *f = fopen(argv[2], "rb");
        if (!f) { perror(argv[2]); return 1; }
        uint8_t buf[4096];
        size_t n = fread(buf, 1, sizeof buf, f);
        fclose(f);
        uint32_t words = (uint32_t)(n / 2);
        if (argc > 3) words = (uint32_t)atoi(argv[3]);
        char text[8192];
        if (fsa_disassemble(buf, words, text, (int)sizeof text) < 0) return 1;
        fputs(text, stdout);
        return 0;
    }
    usage();
    return 2;
}
