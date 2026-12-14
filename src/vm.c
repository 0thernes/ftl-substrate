#include "fsa.h"
#include <stdlib.h>
#include <string.h>

uint64_t fsa_alloc_count = 0;

void *fsa_alloc(size_t n) {
    fsa_alloc_count++;
    return calloc(1, n ? n : 1);
}
void fsa_alloc_free(void *p) { free(p); }

static int is_pow2(uint32_t n) { return n && (n & (n - 1)) == 0; }

int fsa_vm_init(FsaVM *vm, uint32_t mem_size) {
    memset(vm, 0, sizeof(*vm));
    if (mem_size == 0) mem_size = 65536;
    if (!is_pow2(mem_size) || mem_size < 256) return -1;
    vm->mem = (uint8_t *)fsa_alloc(mem_size);
    if (!vm->mem) return -1;
    vm->mem_size = mem_size;
    vm->mask = mem_size - 1;
    vm->seed = 123;
    return 0;
}

void fsa_vm_free(FsaVM *vm) {
    if (vm->mem) fsa_alloc_free(vm->mem);
    vm->mem = 0;
}

void fsa_vm_reset(FsaVM *vm) {
    uint8_t *m = vm->mem;
    uint32_t sz = vm->mem_size, mask = vm->mask;
    uint32_t seed = vm->seed;
    FsaLedger *led = vm->ledger;
    memset(m, 0, sz);
    memset(vm, 0, sizeof(*vm));
    vm->mem = m;
    vm->mem_size = sz;
    vm->mask = mask;
    vm->seed = seed;
    vm->ledger = led;
}

uint16_t fsa_vm_fetch(const FsaVM *vm, uint32_t addr) {
    uint8_t a = vm->mem[addr & vm->mask];
    uint8_t b = vm->mem[(addr + 1u) & vm->mask];
    return (uint16_t)(a | ((uint16_t)b << 8));
}

static uint8_t ld8(const FsaVM *vm, uint32_t a) { return vm->mem[a & vm->mask]; }
static void st8(FsaVM *vm, uint32_t a, uint8_t v) { vm->mem[a & vm->mask] = v; }

static uint32_t ld32(const FsaVM *vm, uint32_t a) {
    uint32_t v = 0;
    for (int i = 0; i < 4; i++) v |= (uint32_t)ld8(vm, a + (uint32_t)i) << (8 * i);
    return v;
}
static void st32(FsaVM *vm, uint32_t a, uint32_t v) {
    for (int i = 0; i < 4; i++) st8(vm, a + (uint32_t)i, (uint8_t)(v >> (8 * i)));
}

static int32_t take_imm(FsaVM *vm, int imm4) {
    if (vm->latch_valid) {
        vm->latch_valid = 0;
        return (int16_t)vm->latch;
    }
    return (int32_t)((imm4 ^ 8) - 8);
}

static void flags_u(FsaVM *vm, uint32_t d) {
    vm->z = (d == 0);
    vm->n = (int)((d >> 31) & 1u);
}

static uint32_t rhs_alu(FsaVM *vm, int imm4) {
    if (imm4 & 8) return (uint32_t)take_imm(vm, imm4);
    return vm->r[imm4 & 7];
}

static void push(FsaVM *vm, uint32_t v) {
    if (vm->sp >= 16) {
        memmove(vm->stack, vm->stack + 1, 15 * sizeof(uint32_t));
        vm->sp = 15;
        vm->sticky_stack = 1;
    }
    vm->stack[vm->sp++] = v;
}
static uint32_t pop(FsaVM *vm) {
    if (vm->sp <= 0) {
        vm->sticky_stack = 1;
        return 0;
    }
    return vm->stack[--vm->sp];
}

static int32_t rd_i16(const FsaVM *vm, uint32_t a) {
    uint16_t u = (uint16_t)(ld8(vm, a) | (ld8(vm, a + 1) << 8));
    return (int16_t)u;
}
static void wr_i16(FsaVM *vm, uint32_t a, int32_t v) {
    uint16_t u = (uint16_t)v;
    st8(vm, a, (uint8_t)u);
    st8(vm, a + 1, (uint8_t)(u >> 8));
}

static void step(FsaVM *vm, uint16_t w) {
    int op = fsa_op(w), rd = fsa_rd(w), rs = fsa_rs(w), imm4 = fsa_imm4(w);
    vm->energy += (uint64_t)fsa_op_cost(op);
    switch (op) {
    case FSA_OP_NOP: break;
    case FSA_OP_HALT: vm->halted = 1; break;
    case FSA_OP_IMM: {
        uint16_t p = fsa_vm_fetch(vm, vm->pc);
        vm->pc = (vm->pc + 2u) & vm->mask;
        vm->latch = p;
        vm->latch_valid = 1;
        break;
    }
    case FSA_OP_JMP: {
        if (vm->latch_valid) {
            vm->pc = (uint32_t)vm->latch & vm->mask;
            vm->latch_valid = 0;
        } else {
            vm->pc = vm->r[rs] & vm->mask;
        }
        break;
    }
    case FSA_OP_BRA:
    case FSA_OP_BZ:
    case FSA_OP_BN: {
        int32_t off = take_imm(vm, imm4);
        int take = (op == FSA_OP_BRA) || (op == FSA_OP_BZ && vm->z) || (op == FSA_OP_BN && vm->n);
        if (take) vm->pc = (vm->pc + (uint32_t)off) & vm->mask;
        break;
    }
    case FSA_OP_CALL: {
        uint32_t ret = vm->pc;
        push(vm, ret);
        if (vm->latch_valid) {
            vm->pc = (uint32_t)vm->latch & vm->mask;
            vm->latch_valid = 0;
        } else vm->pc = vm->r[rs] & vm->mask;
        break;
    }
    case FSA_OP_RET: vm->pc = pop(vm) & vm->mask; break;
    case FSA_OP_YIELD: vm->yielded = 1; break;
    case FSA_OP_ADD: {
        uint32_t d = vm->r[rs] + rhs_alu(vm, imm4);
        vm->r[rd] = d;
        flags_u(vm, d);
        break;
    }
    case FSA_OP_SUB:
    case FSA_OP_CMP: {
        uint32_t d = vm->r[rs] - rhs_alu(vm, imm4);
        vm->r[rd] = d;
        flags_u(vm, d);
        break;
    }
    case FSA_OP_AND: {
        uint32_t d = vm->r[rs] & rhs_alu(vm, imm4);
        vm->r[rd] = d; flags_u(vm, d); break;
    }
    case FSA_OP_OR: {
        uint32_t d = vm->r[rs] | rhs_alu(vm, imm4);
        vm->r[rd] = d; flags_u(vm, d); break;
    }
    case FSA_OP_XOR: {
        uint32_t d = vm->r[rs] ^ rhs_alu(vm, imm4);
        vm->r[rd] = d; flags_u(vm, d); break;
    }
    case FSA_OP_SHL:
    case FSA_OP_SHR: {
        uint32_t sh;
        if (imm4 & 8) sh = (uint32_t)take_imm(vm, imm4);
        else sh = vm->r[imm4 & 7];
        sh &= 31u;
        uint32_t d = (op == FSA_OP_SHL) ? (vm->r[rs] << sh) : (vm->r[rs] >> sh);
        vm->r[rd] = d; flags_u(vm, d); break;
    }
    case FSA_OP_MOV: vm->r[rd] = vm->r[rs]; flags_u(vm, vm->r[rd]); break;
    case FSA_OP_LI: vm->r[rd] = (uint32_t)take_imm(vm, imm4); flags_u(vm, vm->r[rd]); break;
    case FSA_OP_NEG: {
        uint32_t d = 0u - vm->r[rs];
        vm->r[rd] = d; flags_u(vm, d); break;
    }
    case FSA_OP_MUL: {
        uint32_t d = vm->r[rs] * rhs_alu(vm, imm4);
        vm->r[rd] = d; flags_u(vm, d); break;
    }
    case FSA_OP_DIV:
    case FSA_OP_MOD: {
        uint32_t b = rhs_alu(vm, imm4);
        uint32_t a = vm->r[rs];
        uint32_t d = 0;
        if (op == FSA_OP_DIV && vm->arith_mode == 1) {
            int32_t sa = (int32_t)a;
            int32_t sb = (int32_t)b;
            if (sb == 0) {
                vm->sticky_div0 = 1;
                if (sa > 0) d = FSA_TR_PINF;
                else if (sa < 0) d = FSA_TR_NINF;
                else d = FSA_TR_PHI;
            } else if (sa == (int32_t)0x80000000u && sb == -1) {
                vm->sticky_sat = 1;
                d = 0x7fffffffu;
            } else {
                d = (uint32_t)(sa / sb);
            }
        } else if (b == 0) {
            vm->sticky_div0 = 1;
            d = 0;
        } else {
            d = (op == FSA_OP_DIV) ? (a / b) : (a % b);
        }
        vm->r[rd] = d; flags_u(vm, d); break;
    }
    case FSA_OP_TADD:
    case FSA_OP_TSUB:
    case FSA_OP_TMUL:
    case FSA_OP_TNEG:
    case FSA_OP_TCMP: {
        int a = fsa_trit9_from_u(vm->r[rs]);
        int b = fsa_trit9_from_u(rhs_alu(vm, imm4));
        int sat = 0, s = 0;
        if (op == FSA_OP_TADD) s = fsa_trit9_add(a, b, &sat);
        else if (op == FSA_OP_TSUB) s = fsa_trit9_add(a, -b, &sat);
        else if (op == FSA_OP_TMUL) s = fsa_trit9_mul(a, b, &sat);
        else if (op == FSA_OP_TNEG) s = fsa_trit9_add(0, -a, &sat);
        else {
            s = (a < b) ? -1 : (a > b ? 1 : 0);
            vm->r[rd] = (uint32_t)(s & 0xFFFF);
            vm->z = (s == 0);
            vm->n = (s < 0);
            break;
        }
        vm->sticky_sat |= sat;
        vm->cflag = sat;
        vm->r[rd] = fsa_trit9_to_u(s);
        vm->z = (s == 0);
        vm->n = (s < 0);
        break;
    }
    case FSA_OP_TPACK: {
        int pos;
        if (imm4 & 8) pos = (int)take_imm(vm, imm4);
        else pos = imm4 & 7;
        if (pos < 0) pos = 0;
        if (pos > 8) pos = 8;
        int val = (int32_t)vm->r[rs];
        int t = val > 0 ? 1 : (val < 0 ? -1 : 0);
        uint32_t u = vm->r[rd];
        u &= ~(3u << (2 * pos));
        u |= fsa_trit_enc(t) << (2 * pos);
        vm->r[rd] = u;
        break;
    }
    case FSA_OP_TUNP: {
        int pos;
        if (imm4 & 8) pos = (int)take_imm(vm, imm4);
        else pos = imm4 & 7;
        if (pos < 0) pos = 0;
        if (pos > 8) pos = 8;
        vm->r[rd] = (uint32_t)fsa_trit_dec((vm->r[rs] >> (2 * pos)) & 3u);
        break;
    }
    case FSA_OP_TDOT: {
        int n;
        if (vm->latch_valid) { n = (int)(int16_t)vm->latch; vm->latch_valid = 0; }
        else n = imm4;
        if (n < 0) n = 0;
        if (n > 32767) n = 32767;
        vm->energy += (uint64_t)n;
        int64_t acc = (int32_t)vm->r[rd];
        for (int i = 0; i < n; i++) {
            int8_t wv = (int8_t)ld8(vm, vm->r[rs] + (uint32_t)i);
            int8_t xv = (int8_t)ld8(vm, vm->r[imm4 & 7] + (uint32_t)i);
            /* third register is the x pointer when L is clear. If L was set, imm4&7 is still the x reg. */
            acc += (int64_t)wv * (int64_t)xv;
        }
        vm->r[rd] = (uint32_t)acc;
        break;
    }
    case FSA_OP_PADD:
    case FSA_OP_PMUL:
    case FSA_OP_PSUB: {
        uint16_t a = (uint16_t)vm->r[rs];
        uint16_t b = (uint16_t)rhs_alu(vm, imm4);
        uint16_t r = 0;
        if (op == FSA_OP_PADD) r = fsa_posit16_add(a, b);
        else if (op == FSA_OP_PSUB) r = fsa_posit16_sub(a, b);
        else r = fsa_posit16_mul(a, b);
        vm->r[rd] = r;
        break;
    }
    case FSA_OP_PFROMI: vm->r[rd] = fsa_posit16_from_i32((int32_t)vm->r[rs]); break;
    case FSA_OP_PTOI: {
        int nar = 0;
        vm->r[rd] = (uint32_t)fsa_posit16_to_i32((uint16_t)vm->r[rs], &nar);
        if (nar) vm->sticky_sat = 1;
        break;
    }
    case FSA_OP_RADD:
    case FSA_OP_RMUL:
    case FSA_OP_RFROMI:
    case FSA_OP_RTOI: {
        uint8_t a[4], b[4], o[4];
        uint32_t ua = vm->r[rs], ub = rhs_alu(vm, imm4);
        for (int i = 0; i < 4; i++) {
            a[i] = (uint8_t)(ua >> (8 * i));
            b[i] = (uint8_t)(ub >> (8 * i));
        }
        if (op == FSA_OP_RFROMI) {
            fsa_rns_from_int((int)vm->r[rs], o);
        } else if (op == FSA_OP_RTOI) {
            vm->r[rd] = (uint32_t)fsa_rns_to_int(a);
            break;
        } else if (op == FSA_OP_RADD) fsa_rns_add(a, b, o);
        else fsa_rns_mul(a, b, o);
        uint32_t p = 0;
        for (int i = 0; i < 4; i++) p |= (uint32_t)o[i] << (8 * i);
        vm->r[rd] = p;
        break;
    }
    case FSA_OP_LD: {
        int32_t off = ((imm4 & 8) || vm->latch_valid) ? take_imm(vm, imm4) : (int32_t)((imm4 ^ 8) - 8);
        vm->r[rd] = ld8(vm, vm->r[rs] + (uint32_t)off);
        break;
    }
    case FSA_OP_ST: {
        int32_t off = ((imm4 & 8) || vm->latch_valid) ? take_imm(vm, imm4) : (int32_t)((imm4 ^ 8) - 8);
        st8(vm, vm->r[rs] + (uint32_t)off, (uint8_t)vm->r[rd]);
        break;
    }
    case FSA_OP_LD32: {
        int32_t off = ((imm4 & 8) || vm->latch_valid) ? take_imm(vm, imm4) : (int32_t)((imm4 ^ 8) - 8);
        vm->r[rd] = ld32(vm, vm->r[rs] + (uint32_t)off);
        break;
    }
    case FSA_OP_ST32: {
        int32_t off = ((imm4 & 8) || vm->latch_valid) ? take_imm(vm, imm4) : (int32_t)((imm4 ^ 8) - 8);
        st32(vm, vm->r[rs] + (uint32_t)off, vm->r[rd]);
        break;
    }
    case FSA_OP_COPY:
    case FSA_OP_FORK: {
        uint32_t n;
        if (imm4 & 8 || vm->latch_valid) n = (uint32_t)(uint16_t)(int16_t)take_imm(vm, imm4);
        else n = vm->r[imm4 & 7];
        if (n > vm->mem_size) n = vm->mem_size;
        uint32_t dst = vm->r[rd], src = vm->r[rs];
        for (uint32_t i = 0; i < n; i++) st8(vm, dst + i, ld8(vm, src + i));
        if (op == FSA_OP_FORK) {
            vm->fork_req = 1;
            vm->fork_dst = dst;
            vm->fork_src = src;
            vm->fork_n = n;
        }
        break;
    }
    case FSA_OP_PC: {
        if (imm4 & 8) vm->pc = vm->r[rs] & vm->mask;
        else vm->r[rd] = vm->pc;
        break;
    }
    case FSA_OP_MUT: {
        uint32_t idx = vm->draw_idx[FSA_DOM_ENTITY & 15]++;
        uint32_t rnd = fsa_philox_u32(vm->seed, FSA_DOM_ENTITY, vm->entity_id, vm->organ_id,
                                      vm->tick, FSA_PUR_MUT, idx);
        uint32_t addr = vm->r[rs];
        uint8_t b = ld8(vm, addr);
        b ^= (uint8_t)(1u << (rnd & 7u));
        st8(vm, addr, b);
        break;
    }
    case FSA_OP_XOVER: {
        uint32_t len = 32, cut = 16;
        if (vm->latch_valid) {
            len = vm->latch & 0xFFu;
            cut = (vm->latch >> 8) & 0xFFu;
            vm->latch_valid = 0;
            if (len == 0) len = 32;
            if (cut > len) cut = len;
        }
        if (len > 256) len = 256;
        uint8_t tmp[256];
        for (uint32_t i = 0; i < len; i++) {
            uint32_t src = (i < cut) ? vm->r[rs] : vm->r[imm4 & 7];
            tmp[i] = ld8(vm, src + i);
        }
        for (uint32_t i = 0; i < len; i++) st8(vm, vm->r[rd] + i, tmp[i]);
        break;
    }
    case FSA_OP_PHX: {
        int dom = imm4 & 15;
        uint32_t idx = vm->draw_idx[dom]++;
        vm->r[rd] = fsa_philox_u32(vm->seed, (uint32_t)dom, vm->entity_id, vm->organ_id,
                                   vm->tick, FSA_PUR_DRAW, idx);
        break;
    }
    case FSA_OP_EMOVE: {
        int src = (int)vm->r[rs];
        int dst = (int)vm->r[imm4 & 7];
        int64_t amt = (int32_t)vm->r[rd];
        int rc = 1;
        if (vm->ledger && amt >= 0) rc = fsa_ledger_move(vm->ledger, src, dst, amt);
        else if (vm->ledger && amt < 0) rc = 1;
        vm->r[rd] = (uint32_t)rc;
        break;
    }
    case FSA_OP_ESINK: {
        int src = (int)vm->r[rs];
        int64_t amt = (int32_t)vm->r[rd];
        int which = (imm4 & 1) ? FSA_E_DISS : FSA_E_HEAT;
        int rc = 1;
        if (vm->ledger && amt >= 0) rc = fsa_ledger_move(vm->ledger, src, which, amt);
        vm->r[rd] = (uint32_t)rc;
        break;
    }
    case FSA_OP_EREAD: {
        int p = (int)vm->r[rs];
        if (!vm->ledger || p < 0 || p >= FSA_E_NPOOLS) vm->r[rd] = 0;
        else {
            double t = fsa_comp_total(vm->ledger->pool[p]);
            if (t > 2147483647.0) t = 2147483647.0;
            if (t < -2147483648.0) t = -2147483648.0;
            vm->r[rd] = (uint32_t)(int32_t)t;
        }
        break;
    }
    case FSA_OP_SPIKE: {
        if ((int32_t)vm->r[rs] >= (int32_t)vm->r[imm4 & 7]) {
            vm->r[rd] = 1;
            vm->r[rs] = 0;
        } else vm->r[rd] = 0;
        break;
    }
    case FSA_OP_NEIGH:
    case FSA_OP_CA: {
        uint32_t base = vm->r[rs];
        uint32_t width = vm->r[imm4 & 7];
        if (width == 0 || width > 256) width = 1;
        uint32_t idx = vm->r[rd];
        uint32_t x = idx % width;
        uint32_t y = (idx / width) % width;
        int sum = 0;
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                if (dx == 0 && dy == 0) continue;
                uint32_t xx = (uint32_t)((int)x + dx + (int)width) % width;
                uint32_t yy = (uint32_t)((int)y + dy + (int)width) % width;
                sum += ld8(vm, base + yy * width + xx);
            }
        }
        if (op == FSA_OP_NEIGH) vm->r[rd] = (uint32_t)sum;
        else {
            int self = ld8(vm, base + y * width + x);
            int next = self ? (sum == 2 || sum == 3) : (sum == 3);
            vm->r[rd] = (uint32_t)next;
        }
        break;
    }
    case FSA_OP_GP:
    case FSA_OP_ROT: {
        FsaCl2 a, b, o;
        for (int i = 0; i < 4; i++) {
            a.c[i] = rd_i16(vm, vm->r[rs] + (uint32_t)(2 * i));
            b.c[i] = rd_i16(vm, vm->r[imm4 & 7] + (uint32_t)(2 * i));
        }
        if (op == FSA_OP_GP) fsa_cl2_gp(&a, &b, &o);
        else fsa_cl2_sandwich(&a, &b, &o);
        for (int i = 0; i < 4; i++) wr_i16(vm, vm->r[rd] + (uint32_t)(2 * i), o.c[i]);
        break;
    }
    case FSA_OP_PERM: {
        FsaPerm cur, g, o;
        for (int i = 0; i < 8; i++) cur.p[i] = ld8(vm, vm->r[rs] + (uint32_t)i);
        int gi = (int)(vm->r[imm4 & 7] % 3u);
        static const uint8_t gens[3][8] = {
            {1, 2, 3, 0, 4, 5, 6, 7},
            {0, 1, 2, 3, 5, 6, 7, 4},
            {4, 1, 2, 3, 0, 5, 6, 7}};
        for (int i = 0; i < 8; i++) g.p[i] = gens[gi][i];
        fsa_perm_mul(&g, &cur, &o);
        for (int i = 0; i < 8; i++) st8(vm, vm->r[rd] + (uint32_t)i, o.p[i]);
        break;
    }
    case FSA_OP_BIND:
    case FSA_OP_BNDL: {
        int n;
        if (vm->latch_valid) { n = (int)(int16_t)vm->latch; vm->latch_valid = 0; }
        else n = imm4 == 0 ? 8 : imm4;
        if (n < 0) n = 0;
        if (n > 4096) n = 4096;
        for (int i = 0; i < n; i++) {
            int8_t av = (int8_t)ld8(vm, vm->r[rs] + (uint32_t)i);
            int8_t bv = (int8_t)ld8(vm, vm->r[imm4 & 7] + (uint32_t)i);
            int8_t ov;
            if (op == FSA_OP_BIND) {
                int p = (int)av * (int)bv;
                ov = (int8_t)(p > 0 ? 1 : (p < 0 ? -1 : 0));
            } else {
                int s = (int)av + (int)bv;
                ov = (int8_t)(s > 0 ? 1 : (s < 0 ? -1 : 1));
            }
            st8(vm, vm->r[rd] + (uint32_t)i, (uint8_t)ov);
        }
        break;
    }
    case FSA_OP_TILE: {
        uint32_t base = vm->r[rs];
        uint32_t cols = vm->r[imm4 & 7];
        if (cols == 0 || cols > 64) cols = 16;
        uint32_t x = vm->r[rd] % cols;
        uint32_t y = 0;
        if (vm->latch_valid) { y = (uint32_t)(uint16_t)vm->latch; vm->latch_valid = 0; }
        uint8_t cell;
        if (y == 0) cell = (x == 0) ? 1 : 0;
        else {
            uint8_t up = ld8(vm, base + (y - 1) * cols + x);
            uint8_t left = x ? ld8(vm, base + (y - 1) * cols + (x - 1)) : 0;
            cell = (uint8_t)(up ^ left);
        }
        st8(vm, base + y * cols + x, cell);
        vm->r[rd] = cell;
        break;
    }
    case FSA_OP_SCAN: {
        int32_t s = fsa_scan_step((int32_t)vm->r[rd], (int32_t)vm->r[rs], 1 << 16, (int32_t)vm->r[imm4 & 7]);
        vm->r[rd] = (uint32_t)s;
        break;
    }
    default: break;
    }
}

uint64_t fsa_vm_run(FsaVM *vm, uint64_t max_steps) {
    uint64_t n = 0;
    vm->halted = 0;
    vm->yielded = 0;
    while (n < max_steps && !vm->halted && !vm->yielded) {
        uint16_t w = fsa_vm_fetch(vm, vm->pc);
        vm->pc = (vm->pc + 2u) & vm->mask;
        step(vm, w);
        vm->steps++;
        n++;
    }
    return n;
}

void fsa_block_hash(const uint16_t *words, int n, uint8_t out[32]) {
    fsa_sha256(words, (size_t)n * sizeof(uint16_t), out);
}
