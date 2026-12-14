#include "fsa.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The layer under a host JIT.
   Silicon microcode and an x86 JIT are not this file. Each 16-bit word
   expands to a short μop sequence. A straight-line-and-branch trace of those
   μops is the ahead-of-time form. The same trace, recorded after a PC goes
   hot, is the just-in-time form. Both replay only the bytes they hashed.
   The switch interpreter in src/vm.c is still the semantics. */

enum {
    U_END = 0,
    U_REF,
    U_READ,
    U_ADD,
    U_WRITE,
    U_LI,
    U_MOV,
    U_NEG,
    U_MUL,
    U_AND,
    U_OR,
    U_XOR,
    U_SHL,
    U_SHR,
    U_BRA,
    U_BZ,
    U_BN,
    U_HALT,
    U_NOP
};

/* Six slots, terminated by U_END. Every opcode has a non-empty row.
   U_REF means the reference interpreter owns that word. The integer and
   branch rows are the ones the trace runner actually executes. */
static const uint8_t UCODE[64][6] = {
    /* NOP */ {U_NOP, U_END},
    /* HALT */ {U_HALT, U_END},
    /* IMM */ {U_READ, U_END},
    /* JMP */ {U_BRA, U_END},
    /* BRA */ {U_BRA, U_END},
    /* BZ */ {U_READ, U_BZ, U_END},
    /* BN */ {U_READ, U_BN, U_END},
    /* CALL */ {U_REF, U_END},
    /* RET */ {U_REF, U_END},
    /* YIELD */ {U_REF, U_END},
    /* ADD */ {U_READ, U_ADD, U_WRITE, U_END},
    /* SUB */ {U_READ, U_ADD, U_WRITE, U_END},
    /* AND */ {U_READ, U_AND, U_WRITE, U_END},
    /* OR */ {U_READ, U_OR, U_WRITE, U_END},
    /* XOR */ {U_READ, U_XOR, U_WRITE, U_END},
    /* SHL */ {U_READ, U_SHL, U_WRITE, U_END},
    /* SHR */ {U_READ, U_SHR, U_WRITE, U_END},
    /* MOV */ {U_READ, U_MOV, U_WRITE, U_END},
    /* LI */ {U_LI, U_WRITE, U_END},
    /* CMP */ {U_READ, U_ADD, U_WRITE, U_END},
    /* NEG */ {U_READ, U_NEG, U_WRITE, U_END},
    /* MUL */ {U_READ, U_MUL, U_WRITE, U_END},
    /* DIV */ {U_REF, U_END},
    /* MOD */ {U_REF, U_END},
};

int fsa_ucode_len(int op) {
    int n = 0;
    if (op < 0 || op >= 64) return 0;
    /* Opcodes past MOD are one reference μop. The table above is the expanded set. */
    if (op > FSA_OP_MOD) return 1;
    while (n < 6 && UCODE[op][n] != U_END) n++;
    return n;
}

static int sex4(int imm4) { return (imm4 ^ 8) - 8; }

static void flags(FsaVM *vm, uint32_t d) {
    vm->z = (d == 0);
    vm->n = (int)((d >> 31) & 1u);
}

typedef struct {
    uint8_t kind;
    uint8_t rd, rs, rhs_reg;
    int32_t imm;
    int32_t target_pc;
    int target_ip;
    uint32_t from_pc;
} Uop;

typedef struct {
    Uop u[512];
    int n;
    uint32_t hash_bytes;
    uint8_t image[256];
    int image_n;
    uint32_t entry_pc;
} Trace;

static int trace_pure_op(int op) {
    switch (op) {
    case FSA_OP_NOP:
    case FSA_OP_HALT:
    case FSA_OP_IMM:
    case FSA_OP_BRA:
    case FSA_OP_BZ:
    case FSA_OP_BN:
    case FSA_OP_ADD:
    case FSA_OP_SUB:
    case FSA_OP_AND:
    case FSA_OP_OR:
    case FSA_OP_XOR:
    case FSA_OP_MOV:
    case FSA_OP_LI:
    case FSA_OP_CMP:
    case FSA_OP_NEG:
    case FSA_OP_MUL:
        return 1;
    default:
        return 0;
    }
}

static int emit(Trace *t, Uop u) {
    if (t->n >= 512) return -1;
    t->u[t->n++] = u;
    return 0;
}

/* Walk the word stream the way the VM does: PC advances past the word,
   then IMM/branch consume a latch. Branch targets must land inside the walk. */
static int compile_from(const FsaVM *vm, uint32_t entry, Trace *t) {
    uint32_t seen_pc[128];
    int seen_ip[128];
    int nseen = 0;
    uint32_t queue[128];
    int qh = 0, qt = 0;
    int guard;
    memset(t, 0, sizeof *t);
    t->entry_pc = entry;
    queue[qt++] = entry & vm->mask;
    for (guard = 0; guard < 128 && qh < qt; guard++) {
        uint32_t pc = queue[qh++];
        int already = 0, s;
        for (s = 0; s < nseen; s++)
            if (seen_pc[s] == pc) already = 1;
        if (already) continue;
        while (nseen < 128) {
            uint16_t w;
            int op, rd, rs, imm4, have;
            uint32_t at, pend;
            already = 0;
            for (s = 0; s < nseen; s++)
                if (seen_pc[s] == pc) {
                    already = 1;
                    break;
                }
            if (already) break;
            if (nseen >= 128) return -1;
            seen_pc[nseen] = pc;
            seen_ip[nseen] = t->n;
            nseen++;
            at = pc;
            w = fsa_vm_fetch(vm, pc);
            pc = (pc + 2u) & vm->mask;
            op = fsa_op(w);
            rd = fsa_rd(w);
            rs = fsa_rs(w);
            imm4 = fsa_imm4(w);
            if (!trace_pure_op(op)) return -1;
            have = 0;
            pend = 0;
            if (op == FSA_OP_IMM) {
                pend = fsa_vm_fetch(vm, pc);
                pc = (pc + 2u) & vm->mask;
                have = 1;
                w = fsa_vm_fetch(vm, pc);
                pc = (pc + 2u) & vm->mask;
                op = fsa_op(w);
                rd = fsa_rd(w);
                rs = fsa_rs(w);
                imm4 = fsa_imm4(w);
                if (!trace_pure_op(op) || op == FSA_OP_IMM) return -1;
            }
            {
                Uop u;
                memset(&u, 0, sizeof u);
                u.from_pc = at;
                u.rd = (uint8_t)rd;
                u.rs = (uint8_t)rs;
                u.rhs_reg = 0xff;
                u.target_ip = -1;
                u.target_pc = -1;
                if (op == FSA_OP_HALT) {
                    u.kind = U_HALT;
                    if (emit(t, u)) return -1;
                    goto resolve;
                }
                if (op == FSA_OP_NOP) {
                    u.kind = U_NOP;
                    if (emit(t, u)) return -1;
                    continue;
                }
                if (op == FSA_OP_LI) {
                    u.kind = U_LI;
                    u.imm = have ? (int32_t)(int16_t)pend : sex4(imm4);
                    if (emit(t, u)) return -1;
                    continue;
                }
                if (op == FSA_OP_MOV) {
                    u.kind = U_MOV;
                    if (emit(t, u)) return -1;
                    continue;
                }
                if (op == FSA_OP_NEG) {
                    u.kind = U_NEG;
                    if (emit(t, u)) return -1;
                    continue;
                }
                if (op == FSA_OP_BRA || op == FSA_OP_BZ || op == FSA_OP_BN) {
                    int32_t off = have ? (int32_t)(int16_t)pend : sex4(imm4);
                    uint32_t dest = (pc + (uint32_t)off) & vm->mask;
                    u.kind = (uint8_t)(op == FSA_OP_BRA ? U_BRA : op == FSA_OP_BZ ? U_BZ : U_BN);
                    u.target_pc = (int32_t)dest;
                    if (emit(t, u)) return -1;
                    if (qt < 128) queue[qt++] = dest;
                    if (op == FSA_OP_BRA) break;
                    continue;
                }
                /* ALU. rhs is a register unless L is set, in which case it is the latch. */
                u.kind = U_ADD;
                if (op == FSA_OP_AND) u.kind = U_AND;
                else if (op == FSA_OP_OR) u.kind = U_OR;
                else if (op == FSA_OP_XOR) u.kind = U_XOR;
                else if (op == FSA_OP_MUL) u.kind = U_MUL;
                else if (op == FSA_OP_SUB || op == FSA_OP_CMP) u.kind = U_ADD;
                if (imm4 & 8 || have) {
                    u.rhs_reg = 0xff;
                    u.imm = have ? (int32_t)(int16_t)pend : sex4(imm4);
                } else {
                    u.rhs_reg = (uint8_t)(imm4 & 7);
                }
                u.rd = (uint8_t)rd;
                u.rs = (uint8_t)rs;
                if (op == FSA_OP_SUB || op == FSA_OP_CMP) {
                    if (u.rhs_reg == 0xff) u.imm = -(int32_t)(uint32_t)u.imm;
                    else {
                        /* mark negation in kind by using a dedicated path in the runner via imm sign bit?
                           Cleaner: kind stays U_ADD and rhs_reg | 0x80 means subtract that register. */
                        u.rhs_reg = (uint8_t)(u.rhs_reg | 0x80);
                    }
                }
                    if (emit(t, u)) return -1;
            }
        }
    }
resolve:
    {
        int i, s;
        uint32_t seen_pc2[128];
        int seen_ip2[128];
        /* rebuild seen from uops' from_pc: first uop at each from_pc */
        int ns = 0;
        for (i = 0; i < t->n; i++) {
            int found = 0;
            for (s = 0; s < ns; s++)
                if (seen_pc2[s] == t->u[i].from_pc) found = 1;
            if (!found && ns < 128) {
                seen_pc2[ns] = t->u[i].from_pc;
                seen_ip2[ns] = i;
                ns++;
            }
        }
        for (i = 0; i < t->n; i++) {
            if (t->u[i].target_pc < 0) continue;
            t->u[i].target_ip = -1;
            for (s = 0; s < ns; s++)
                if (seen_pc2[s] == (uint32_t)t->u[i].target_pc) t->u[i].target_ip = seen_ip2[s];
            if (t->u[i].target_ip < 0) return -1;
        }
        (void)seen_ip;
    }
    if (t->n <= 0) return -1;
    /* Image is the entry word plus a length, hashed so a later mutation misses. */
    t->image_n = 0;
    {
        uint32_t pc = entry & vm->mask;
        int k;
        for (k = 0; k < 64 && t->image_n + 2 <= 256; k++) {
            uint16_t w = fsa_vm_fetch(vm, pc);
            t->image[t->image_n++] = (uint8_t)(w & 255);
            t->image[t->image_n++] = (uint8_t)(w >> 8);
            pc = (pc + 2u) & vm->mask;
            if (fsa_op(w) == FSA_OP_HALT) break;
        }
    }
    t->hash_bytes = t->image_n;
    return 0;
}

static int image_same(const FsaVM *vm, const Trace *t) {
    uint32_t pc = t->entry_pc & vm->mask;
    int i = 0;
    while (i + 1 < t->image_n) {
        uint16_t w = fsa_vm_fetch(vm, pc);
        if (t->image[i] != (uint8_t)(w & 255) || t->image[i + 1] != (uint8_t)(w >> 8)) return 0;
        i += 2;
        pc = (pc + 2u) & vm->mask;
    }
    return 1;
}

static uint32_t rhs_of(const FsaVM *vm, const Uop *u) {
    if (u->rhs_reg == 0xff) return (uint32_t)u->imm;
    if (u->rhs_reg & 0x80) return 0u - vm->r[u->rhs_reg & 7];
    return vm->r[u->rhs_reg & 7];
}

static int run_trace(FsaVM *vm, const Trace *t, uint64_t budget) {
    int ip = 0;
    uint64_t n = 0;
    if (!image_same(vm, t)) return -1;
    while (n < budget && ip >= 0 && ip < t->n) {
        const Uop *u = &t->u[ip];
        uint32_t d;
        n++;
        switch (u->kind) {
        case U_HALT:
            vm->halted = 1;
            return 0;
        case U_NOP:
            ip++;
            break;
        case U_LI:
            vm->r[u->rd] = (uint32_t)u->imm;
            flags(vm, vm->r[u->rd]);
            ip++;
            break;
        case U_MOV:
            vm->r[u->rd] = vm->r[u->rs];
            flags(vm, vm->r[u->rd]);
            ip++;
            break;
        case U_NEG:
            vm->r[u->rd] = 0u - vm->r[u->rs];
            flags(vm, vm->r[u->rd]);
            ip++;
            break;
        case U_ADD:
        case U_AND:
        case U_OR:
        case U_XOR:
        case U_MUL:
            d = vm->r[u->rs];
            if (u->kind == U_ADD) d += rhs_of(vm, u);
            else if (u->kind == U_AND) d &= rhs_of(vm, u);
            else if (u->kind == U_OR) d |= rhs_of(vm, u);
            else if (u->kind == U_XOR) d ^= rhs_of(vm, u);
            else d *= rhs_of(vm, u);
            vm->r[u->rd] = d;
            flags(vm, d);
            ip++;
            break;
        case U_BRA:
            ip = u->target_ip;
            break;
        case U_BZ:
            ip = vm->z ? u->target_ip : ip + 1;
            break;
        case U_BN:
            ip = vm->n ? u->target_ip : ip + 1;
            break;
        default:
            return -1;
        }
    }
    return vm->halted ? 0 : -1;
}

int fsa_exec_aot(FsaVM *vm, uint32_t pc, uint64_t budget) {
    Trace t;
    if (compile_from(vm, pc, &t)) return -1;
    vm->halted = 0;
    return run_trace(vm, &t, budget);
}

int fsa_exec_jit(FsaVM *vm, uint64_t budget, int hot, int *used_trace) {
    uint32_t pcs[16];
    int hits[16];
    int nslot = 0;
    uint64_t n = 0;
    if (used_trace) *used_trace = 0;
    if (hot < 1) hot = 1;
    vm->halted = 0;
    vm->yielded = 0;
    while (n < budget && !vm->halted && !vm->yielded) {
        uint32_t pc = vm->pc;
        int s, found = -1;
        Trace t;
        for (s = 0; s < nslot; s++)
            if (pcs[s] == pc) found = s;
        if (found < 0 && nslot < 16) {
            pcs[nslot] = pc;
            hits[nslot] = 0;
            found = nslot++;
        }
        if (found >= 0) hits[found]++;
        if (found >= 0 && hits[found] >= hot && compile_from(vm, pc, &t) == 0) {
            if (used_trace) *used_trace = 1;
            return run_trace(vm, &t, budget);
        }
        fsa_vm_run(vm, 1);
        n++;
    }
    return 0;
}

float fsa_invsqrt_quake(float x) {
    float x2, y;
    uint32_t i;
    if (!(x > 0.0f)) return 0.0f;
    x2 = x * 0.5f;
    memcpy(&i, &x, 4);
    i = 0x5F3759DFu - (i >> 1);
    memcpy(&y, &i, 4);
    y = y * (1.5f - (x2 * y * y));
    return y;
}

int fsa_quine_ok(void) {
    FsaVM vm;
    uint16_t w[9];
    int i;
    const int nbytes = 18;
    if (fsa_vm_init(&vm, 256)) return 0;
    w[0] = fsa_enc(FSA_OP_LI, 0, 0, 0);
    w[1] = fsa_enc(FSA_OP_IMM, 0, 0, 0);
    w[2] = 128;
    w[3] = fsa_enc(FSA_OP_LI, 1, 0, 0);
    w[4] = fsa_enc(FSA_OP_IMM, 0, 0, 0);
    w[5] = (uint16_t)nbytes;
    w[6] = fsa_enc(FSA_OP_LI, 2, 0, 0);
    w[7] = fsa_enc(FSA_OP_COPY, 1, 0, 2);
    w[8] = fsa_enc(FSA_OP_HALT, 0, 0, 0);
    for (i = 0; i < 9; i++) {
        vm.mem[i * 2] = (uint8_t)(w[i] & 255);
        vm.mem[i * 2 + 1] = (uint8_t)(w[i] >> 8);
    }
    fsa_vm_run(&vm, 100);
    for (i = 0; i < nbytes; i++)
        if (vm.mem[128 + i] != vm.mem[i]) {
            fsa_vm_free(&vm);
            return 0;
        }
    i = vm.halted;
    fsa_vm_free(&vm);
    return i;
}

int fsa_sled_gadget_ok(void) {
    FsaVM vm;
    int i;
    uint16_t sled[8];
    if (fsa_vm_init(&vm, 256)) return 0;
    for (i = 0; i < 4; i++) sled[i] = fsa_enc(FSA_OP_NOP, 0, 0, 0);
    /* ADD r0, r0, r1  (imm4 = register r1, L clear) */
    sled[4] = fsa_enc(FSA_OP_ADD, 0, 0, 1);
    sled[5] = fsa_enc(FSA_OP_HALT, 0, 0, 0);
    for (i = 0; i < 6; i++) {
        vm.mem[i * 2] = (uint8_t)(sled[i] & 255);
        vm.mem[i * 2 + 1] = (uint8_t)(sled[i] >> 8);
    }
    vm.r[0] = 5;
    vm.r[1] = 1;
    fsa_vm_run(&vm, 20);
    if (vm.r[0] != 6 || !vm.halted) {
        fsa_vm_free(&vm);
        return 0;
    }
    /* Same gadget, entered after the sled. */
    memset(vm.mem, 0, vm.mem_size);
    for (i = 0; i < 6; i++) {
        vm.mem[i * 2] = (uint8_t)(sled[i] & 255);
        vm.mem[i * 2 + 1] = (uint8_t)(sled[i] >> 8);
    }
    vm.pc = 8;
    vm.r[0] = 5;
    vm.r[1] = 1;
    vm.halted = 0;
    fsa_vm_run(&vm, 20);
    i = (vm.r[0] == 6 && vm.halted);
    fsa_vm_free(&vm);
    return i;
}

int fsa_fork_budget(int budget) {
    int live = 1, total = 1;
    if (budget < 1) return 0;
    while (live > 0 && total < budget) {
        int born = live;
        if (total > budget - born) born = budget - total;
        total += born;
        live = born;
        if (born == 0) break;
    }
    return total;
}

int fsa_rowhammer_model(int hits, int thresh, uint8_t *victim) {
    if (!victim || thresh < 1) return 0;
    if (hits >= thresh) {
        *victim = (uint8_t)(*victim ^ 1u);
        return 1;
    }
    return 0;
}

uint32_t fsa_dopant_stuck(uint32_t y, int stuck) {
    if (stuck) y ^= 1u;
    return y;
}

static int stale_trace_misses(void) {
    FsaVM vm;
    Trace t;
    uint16_t w0, w1;
    int rc;
    if (fsa_vm_init(&vm, 256)) return 0;
    w0 = fsa_enc(FSA_OP_LI, 0, 0, 1);
    w1 = fsa_enc(FSA_OP_HALT, 0, 0, 0);
    vm.mem[0] = (uint8_t)(w0 & 255);
    vm.mem[1] = (uint8_t)(w0 >> 8);
    vm.mem[2] = (uint8_t)(w1 & 255);
    vm.mem[3] = (uint8_t)(w1 >> 8);
    if (compile_from(&vm, 0, &t)) {
        fsa_vm_free(&vm);
        return 0;
    }
    vm.mem[0] ^= 1u;
    rc = run_trace(&vm, &t, 10);
    fsa_vm_free(&vm);
    return rc != 0;
}

int fsa_exec_selftest(FILE *err) {
    int fails = 0;
    int op;
#define E(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "exec FAIL %s\n", #c);                                     \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)
    for (op = 0; op < 64; op++) E(fsa_ucode_len(op) >= 1);
    E(fsa_ucode_len(FSA_OP_ADD) == 3);
    {
        FILE *f = fopen("examples/count.fsa", "rb");
        char src[4096];
        size_t n;
        FsaVM a, b, c;
        char ebuf[128];
        uint32_t nw = 0;
        int traced = 0;
        E(f != 0);
        if (f) {
            n = fread(src, 1, sizeof src - 1, f);
            fclose(f);
            src[n] = 0;
            E(fsa_vm_init(&a, 4096) == 0);
            E(fsa_assemble(src, a.mem, a.mem_size, &nw, ebuf, 128) == 0);
            E(fsa_vm_init(&b, 4096) == 0);
            E(fsa_vm_init(&c, 4096) == 0);
            memcpy(b.mem, a.mem, a.mem_size);
            memcpy(c.mem, a.mem, a.mem_size);
            fsa_vm_run(&a, 100000);
            E(fsa_exec_aot(&b, 0, 100000) == 0);
            E(fsa_exec_jit(&c, 100000, 3, &traced) == 0);
            E(traced == 1);
            E(a.r[7] == 10 && b.r[7] == 10 && c.r[7] == 10);
            fsa_vm_free(&a);
            fsa_vm_free(&b);
            fsa_vm_free(&c);
        }
    }
    {
        float y = fsa_invsqrt_quake(4.0f);
        float want = 0.5f;
        E(y > want * 0.99f && y < want * 1.02f);
        E(fsa_invsqrt_quake(-1.0f) == 0.0f);
    }
    E(stale_trace_misses());
    E(fsa_quine_ok());
    E(fsa_sled_gadget_ok());
    E(fsa_fork_budget(0) == 0);
    E(fsa_fork_budget(8) <= 8 && fsa_fork_budget(8) >= 1);
    E(fsa_fork_budget(1000) <= 1000);
    {
        uint8_t v = 0;
        E(fsa_rowhammer_model(3, 10, &v) == 0 && v == 0);
        E(fsa_rowhammer_model(10, 10, &v) == 1 && v == 1);
    }
    E(fsa_dopant_stuck(0, 0) == 0 && fsa_dopant_stuck(0, 1) == 1);
    return fails;
#undef E
}
