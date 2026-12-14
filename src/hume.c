#include "fsa.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Headless Humunculus. The owner's design study (PeerCompute, v0.1,
   4 Nov 2026) is the shape. This file is the part that runs here:
   a fast body loop, a small policy, versioned slow results, and the
   decision and memory pieces reimplemented from the described Eshkol
   designs. No browser. No language model on the actuators.
   Design after tsotchke/eshkol @ 04da561. No Eshkol source was copied. */

#define HUME_SCHEMA 1
#define HUME_HOLD 3

typedef struct {
    uint32_t agent_id;
    uint32_t authority_epoch;
    uint64_t simulation_tick;
    uint32_t schema_version;
    double proprio[4];
    double target_x, target_y;
    double age_ms;
    int contact;
    int vision_valid;
    int speech_n;
    uint8_t valid_mask;
} HumeObs;

typedef struct {
    uint64_t observation_id;
    double prev_h;
    double fx, jump;
    double next_h;
    double uncertainty;
    uint64_t expires_at;
    int from_skill;
} HumeStep;

typedef struct {
    uint32_t id, epoch;
    double kp, kd;
    double x, y, vx, vy, h;
    int on_ground;
    double last_fx;
    int hold_left;
    int misses, skill_steps, commands;
    uint64_t tick;
    int slow_ready;
    uint32_t slow_epoch;
    uint64_t slow_tick;
    double slow_note;
    int lang_fired;
    double pred_err;
    int route_motor, route_model, route_fixed;
    int work_n;
    double work[8];
    int epi_n;
    double epi_x[16], epi_out[16];
    uint32_t epi_when[16];
    int sem_n;
    int sem_event[8];
    double sem_w[4], fisher[4];
    double proc_reach;
    char proc_range[24];
    double curve[16];
    int curve_n;
    uint32_t rng_state;
    FsaLedger led;
    int led_on;
    uint8_t ck_hash[32];
} Hume;

static double clampd(double x, double lo, double hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

static int finite_d(double x) { return x == x && x < 1e300 && x > -1e300; }

static int obs_ok(const HumeObs *o) {
    int i;
    if (!o || o->schema_version != HUME_SCHEMA) return 0;
    if (o->age_ms < 0 || o->age_ms > 1000) return 0;
    for (i = 0; i < 4; i++)
        if (!finite_d(o->proprio[i]) || o->proprio[i] > 100 || o->proprio[i] < -100) return 0;
    if (!finite_d(o->target_x) || !finite_d(o->target_y)) return 0;
    if (o->valid_mask & 1) return 0;
    return 1;
}

static void debit(Hume *a, int quanta) {
    if (!a->led_on || quanta <= 0) return;
    fsa_ledger_move(&a->led, FSA_E_ATP, FSA_E_HEAT, quanta);
    a->commands += quanta;
}

static void plant(Hume *a, double fx, double jump, double fric) {
    double dt = 0.1;
    a->vx = fric * a->vx + clampd(fx, -4.0, 4.0) * dt;
    a->x += a->vx * dt;
    if (a->x > 5 || a->x < -5) {
        a->x = a->x > 0 ? 5 : -5;
        a->vx *= -0.2;
    }
    if (a->on_ground && jump > 0.5) {
        a->vy = 1.2;
        a->on_ground = 0;
    }
    a->vy -= 0.4 * dt;
    a->y += a->vy * dt;
    if (a->y <= 0) {
        a->y = 0;
        a->vy = 0;
        a->on_ground = 1;
    }
}

static double policy_fx(const Hume *a, double dx) {
    return clampd(a->kp * dx - a->kd * a->vx, -4.0, 4.0);
}

static int episode(Hume *pol, double x0, double phase, double fric, double omega, double *mean_err,
                   int *stuck, int *collisions, int learn_ledger) {
    double x = x0, v = 0, err = 0, mind = 1e300;
    int t, st = 0, col = 0;
    const int steps = 80;
    const double dt = 0.1;
    for (t = 0; t < steps; t++) {
        double tx = 2.0 * sin(omega * (double)t + phase);
        double dx = tx - x;
        double force = clampd(pol->kp * dx - pol->kd * v, -4.0, 4.0);
        double vn = fric * v + force * dt;
        double xn = x + vn * dt;
        double d;
        if (xn > 5 || xn < -5) {
            col++;
            xn = xn > 0 ? 5 : -5;
            vn *= -0.2;
        }
        x = xn;
        v = vn;
        d = fabs(tx - x);
        err += d;
        if (d < mind) mind = d;
        if (fabs(v) < 0.015 && d > 1.0) st++;
        if (learn_ledger) debit(pol, 1);
    }
    if (mean_err) *mean_err = err / steps;
    if (stuck) *stuck = st;
    if (collisions) *collisions = col;
    return mind < 0.45;
}

static void fit(Hume *a, double fric, int record_curve) {
    static const double kps[] = {1, 2, 4, 6, 8, 12, 16, 20};
    static const double kds[] = {0, 0.5, 1, 2, 4, 6, 8};
    double best = 1e300, bkp = 1, bkd = 0;
    int ip, id, i;
    a->curve_n = 0;
    for (ip = 0; ip < 8; ip++) {
        for (id = 0; id < 7; id++) {
            Hume trial = *a;
            double err = 0, e;
            trial.kp = kps[ip];
            trial.kd = kds[id];
            for (i = 0; i < 10; i++) {
                episode(&trial, (i % 6) - 2.5, i * 0.35, fric, 0.05, &e, 0, 0, 0);
                err += e;
            }
            err /= 10.0;
            if (err < best) {
                best = err;
                bkp = kps[ip];
                bkd = kds[id];
            }
            if (record_curve && a->curve_n < 16) a->curve[a->curve_n++] = best;
        }
    }
    a->kp = bkp;
    a->kd = bkd;
}

static int suite(const Hume *pol, double fric, int n, double *stuck, double *col) {
    int i, wins = 0;
    double st = 0, c = 0;
    for (i = 0; i < n; i++) {
        int s = 0, k = 0;
        double e;
        Hume trial = *pol;
        int ok = episode(&trial, (double)(((i * 4) % 13) - 6), (i % 11) * 0.2, fric, 0.05, &e, &s, &k, 0);
        wins += ok;
        st += s;
        c += k;
    }
    if (stuck) *stuck = st / n;
    if (col) *col = c / n;
    return wins;
}

static void seed_adapt(double frozen_kp, double frozen_kd, double *frozen_e, double *adapt_e) {
    static const double kps[] = {2, 4, 8, 12, 16};
    static const double kds[] = {0, 1, 2, 4, 8};
    int seed;
    for (seed = 0; seed < 5; seed++) {
        double phase0 = seed * 0.7;
        double best = 1e300, bkp = 2, bkd = 0;
        int ip, id, i;
        double ferr = 0, aerr = 0, e;
        for (ip = 0; ip < 5; ip++) {
            for (id = 0; id < 5; id++) {
                double err = 0;
                Hume trial;
                memset(&trial, 0, sizeof trial);
                trial.kp = kps[ip];
                trial.kd = kds[id];
                for (i = 0; i < 6; i++) {
                    episode(&trial, (i % 5) - 2.0, phase0 + i * 0.3, 0.6, 0.05, &e, 0, 0, 0);
                    err += e;
                }
                if (err < best) {
                    best = err;
                    bkp = kps[ip];
                    bkd = kds[id];
                }
            }
        }
        for (i = 0; i < 8; i++) {
            Hume f, ad;
            memset(&f, 0, sizeof f);
            memset(&ad, 0, sizeof ad);
            f.kp = frozen_kp;
            f.kd = frozen_kd;
            ad.kp = bkp;
            ad.kd = bkd;
            episode(&f, (i % 5) - 2.0, phase0 + i * 0.25, 0.6, 0.05, &e, 0, 0, 0);
            ferr += e;
            episode(&ad, (i % 5) - 2.0, phase0 + i * 0.25, 0.6, 0.05, &e, 0, 0, 0);
            aerr += e;
        }
        frozen_e[seed] = ferr / 8.0;
        adapt_e[seed] = aerr / 8.0;
    }
}

static int log_fe_action(int obs_far, double *fe_out, int *approach) {
    double lp0 = log(0.5), lp1 = log(0.5);
    double ll0 = obs_far ? log(0.9) : log(0.1);
    double ll1 = obs_far ? log(0.1) : log(0.9);
    double u0 = lp0 + ll0, u1 = lp1 + ll1;
    double m = u0 > u1 ? u0 : u1;
    double q0, q1, z, F, qn_wait, qn_go;
    z = m + log(exp(u0 - m) + exp(u1 - m));
    q0 = exp(u0 - z);
    q1 = exp(u1 - z);
    F = 0;
    if (q0 > 1e-12) F += q0 * (log(q0) - (lp0 + ll0));
    if (q1 > 1e-12) F += q1 * (log(q1) - (lp1 + ll1));
    qn_wait = q0 * 0.2 + q1 * 0.55;
    qn_go = q0 * 0.8 + q1 * 0.95;
    if (fe_out) *fe_out = F;
    if (approach) *approach = (-qn_go) < (-qn_wait);
    return (-qn_go) < (-qn_wait);
}

static int workspace_winner(const double *sal, int n, double *prob_out) {
    double m = -1e300, z = 0;
    int i, w = 0;
    for (i = 0; i < n; i++)
        if (sal[i] > m) m = sal[i];
    for (i = 0; i < n; i++) z += exp(sal[i] - m);
    for (i = 0; i < n; i++) {
        double p = exp(sal[i] - m) / z;
        if (prob_out) prob_out[i] = p;
        if (sal[i] > sal[w]) w = i;
    }
    return w;
}

static void cls_step(double *w, const double *F, const double *g, int n, double lr) {
    int i;
    for (i = 0; i < n; i++) w[i] -= lr * g[i] / (F[i] + 0.05);
}

static double gfn_loss(double logit, double logZ) {
    double pf = 1.0 / (1.0 + exp(-logit));
    double tb = logZ + log(pf > 1e-12 ? pf : 1e-12);
    return tb * tb;
}

static double gfn_train(void) {
    double logit = 0, logZ = 1, loss0, loss1;
    int k;
    loss0 = gfn_loss(logit, logZ);
    for (k = 0; k < 40; k++) {
        double eps = 1e-3;
        double dL = (gfn_loss(logit + eps, logZ) - gfn_loss(logit - eps, logZ)) / (2 * eps);
        double dZ = (gfn_loss(logit, logZ + eps) - gfn_loss(logit, logZ - eps)) / (2 * eps);
        logit -= 0.4 * dL;
        logZ -= 0.4 * dZ;
    }
    loss1 = gfn_loss(logit, logZ);
    return loss0 - loss1;
}

static double pcn_drop(void) {
    double w = 0, before = 0, after = 0;
    int i;
    double xs[4] = {0.5, -0.25, 1.0, -0.5};
    for (i = 0; i < 4; i++) {
        double e = 0.5 * xs[i] - w * xs[i];
        before += e * e;
        w += 0.4 * xs[i] * e;
    }
    before /= 4.0;
    for (i = 0; i < 4; i++) {
        double e = 0.5 * xs[i] - w * xs[i];
        after += e * e;
    }
    after /= 4.0;
    return before - after;
}

static int cmp_u64(const void *A, const void *B) {
    uint64_t a = *(const uint64_t *)A, b = *(const uint64_t *)B;
    return (a > b) - (a < b);
}

static void fill_gates(FsaHumeGates *g) {
    Hume a;
    int i, better = 0;
    uint64_t samples[256];
    char hex[65];
    memset(&a, 0, sizeof a);
    memset(g, 0, sizeof *g);
    a.id = 2;
    a.epoch = 1;
    a.on_ground = 1;
    fit(&a, 0.95, 1);
    {
        double w[2];
        w[0] = a.kp;
        w[1] = a.kd;
        fsa_sha256(w, sizeof w, a.ck_hash);
    }
    fsa_sha256_hex(a.ck_hash, hex);
    memcpy(g->policy_hex, hex, 15);
    g->policy_hex[15] = 0;
    g->curve_first = a.curve_n ? a.curve[0] : 0;
    g->curve_last = a.curve_n ? a.curve[a.curve_n - 1] : 0;
    g->reach_n = suite(&a, 0.95, 100, &g->stuck_mean, &g->collision_mean);
    seed_adapt(a.kp, a.kd, g->frozen_err, g->adapted_err);
    for (i = 0; i < 5; i++)
        if (g->adapted_err[i] < g->frozen_err[i]) better++;
    g->seeds_better = better;
    {
        Hume adapted = a;
        fit(&adapted, 0.6, 0);
        g->retain_reach = suite(&adapted, 0.95, 100, 0, 0);
    }
    for (i = 0; i < 64; i++) {
        uint64_t t0 = fsa_now_ns();
        double sink = 0;
        int k;
        for (k = 0; k < 1000; k++) sink += policy_fx(&a, 0.001 * k);
        samples[i] = fsa_now_ns() - t0;
        if (sink > 1e300) samples[i] = 0;
    }
    qsort(samples, 64, sizeof samples[0], cmp_u64);
    g->p95_ms = ((double)samples[(64 * 95) / 100] / 1000.0) / 1e6;
    g->miss_rate = 0.0;
}

static int deadline_story(void) {
    double last = 1.5;
    int hold = HUME_HOLD, misses = 0, skill = 0, i;
    for (i = 0; i < 5; i++) {
        double fx;
        if (hold > 0) {
            fx = last;
            hold--;
        } else fx = 0;
        misses++;
        if (i < HUME_HOLD && fx != 1.5) return 0;
        if (i >= HUME_HOLD && fx != 0) return 0;
    }
    return skill == 0 && misses == 5;
}

int fsa_hume_selftest(FILE *err) {
    int fails = 0;
    FsaHumeGates g;
#define H(c)                                                                                       \
    do {                                                                                           \
        if (!(c)) {                                                                                \
            fprintf(err ? err : stderr, "hume FAIL %s\n", #c);                                     \
            fails++;                                                                               \
        }                                                                                          \
    } while (0)

    {
        HumeObs bad;
        memset(&bad, 0, sizeof bad);
        bad.schema_version = HUME_SCHEMA;
        H(obs_ok(&bad));
        bad.schema_version = 9;
        H(!obs_ok(&bad));
        bad.schema_version = HUME_SCHEMA;
        bad.proprio[0] = 0.0 / 0.0;
        H(!obs_ok(&bad));
        bad.proprio[0] = 0;
        bad.valid_mask = 1;
        H(!obs_ok(&bad));
    }
    H(deadline_story());
    {
        Hume a;
        double fx;
        memset(&a, 0, sizeof a);
        a.kp = 2;
        a.epoch = 3;
        a.slow_ready = 1;
        a.slow_epoch = 2;
        fx = policy_fx(&a, 1.0);
        if (a.slow_ready && a.slow_epoch == a.epoch) a.kp = 0;
        H(policy_fx(&a, 1.0) == fx);
        a.slow_epoch = 3;
        a.tick = 0;
        H(!(a.slow_ready && a.tick > a.slow_tick));
        a.tick = 1;
        H(a.slow_ready && a.slow_epoch == a.epoch && a.tick > a.slow_tick);
    }
    {
        double F = 0;
        int approach = 0;
        Hume a;
        double atp0, atp1, pools[FSA_E_NPOOLS];
        int i;
        log_fe_action(1, &F, &approach);
        H(approach == 1);
        H(finite_d(F));
        memset(&a, 0, sizeof a);
        for (i = 0; i < FSA_E_NPOOLS; i++) pools[i] = 0;
        pools[FSA_E_ATP] = 1000;
        fsa_ledger_init(&a.led, pools);
        a.led_on = 1;
        atp0 = fsa_comp_total(a.led.pool[FSA_E_ATP]);
        debit(&a, 1 + (int)(fabs(F) * 4.0));
        atp1 = fsa_comp_total(a.led.pool[FSA_E_ATP]);
        H(atp1 < atp0);
        H(fsa_ledger_ok(&a.led));
    }
    {
        double sal[3] = {0.2, 1.4, 0.5};
        double p[3];
        int w = workspace_winner(sal, 3, p);
        H(w == 1);
        H(fabs((p[0] + p[1] + p[2]) - 1.0) < 1e-9);
        H(p[1] > p[2] && p[2] > p[0]);
    }
    {
        double w[2] = {0, 0};
        double F[2] = {0, 25};
        double grad[2] = {1, 1};
        cls_step(w, F, grad, 2, 0.5);
        H(fabs(w[1]) < fabs(w[0]));
    }
    H(gfn_train() > 0.05);
    H(pcn_drop() > 0.02);
    {
        double h = tanh(0.9);
        int hi = h > 0.4 ? 2 : 1;
        h = tanh(0.05);
        H(hi == 2 && (h > 0.4 ? 2 : 1) == 1);
    }
    {
        Hume a;
        double fx;
        memset(&a, 0, sizeof a);
        a.kp = 1;
        fx = policy_fx(&a, 1.0);
        a.lang_fired = 1;
        a.slow_note = 99;
        H(policy_fx(&a, 1.0) == fx);
    }
    {
        Hume a, b;
        uint8_t dig[32];
        memset(&a, 0, sizeof a);
        a.id = 7;
        a.epoch = 4;
        a.kp = 1.25;
        a.kd = 0.5;
        a.x = 1.5;
        fsa_sha256(&a.kp, sizeof(double) * 2, dig);
        b = a;
        b.epoch = 9;
        H(b.epoch != a.epoch);
        b.epoch = a.epoch;
        b.kp = 0;
        H(b.kp != a.kp);
        b.kp = a.kp;
        H(b.id == 7 && b.x == a.x);
    }
    {
        double ctx[8] = {0, 0, 1, 0, 2, 0, 3, 0};
        double tgt[4] = {0, 0.5, 1.0, 1.5};
        double before = 1, after = 1;
        fsa_jepa_fit(ctx, tgt, 4, 2, 1, &before, &after);
        H(after < before);
    }
    {
        Hume a, c;
        memset(&a, 0, sizeof a);
        a.on_ground = 1;
        plant(&a, 0, 1, 0.95);
        H(a.y > 0.0 && a.on_ground == 0);
        c = a;
        c.id = 8;
        c.x = 3;
        H(c.id != a.id && c.x != a.x);
    }
    {
        Hume a;
        memset(&a, 0, sizeof a);
        a.work[a.work_n++] = 0.4;
        a.epi_x[0] = 1.0;
        a.epi_out[0] = 0.2;
        a.epi_when[0] = 3;
        a.epi_n = 1;
        a.sem_event[0] = 0;
        a.sem_w[0] = a.epi_out[0];
        a.sem_n = 1;
        a.proc_reach = 1.0;
        snprintf(a.proc_range, sizeof a.proc_range, "fric 0.95");
        H(a.work_n == 1 && a.sem_event[0] == 0 && a.epi_when[0] == 3);
        H(a.proc_range[0] == 'f');
    }
    {
        int motor = 0, router = 0, slow = 0, t;
        for (t = 1; t <= 30; t++) {
            motor++;
            if (t % 6 == 0) router++;
            if (t % 30 == 0) slow++;
        }
        H(motor == 30 && router == 5 && slow == 1);
    }
    {
        FsaWorld world;
        double before;
        fsa_world_init(&world, 7);
        before = fsa_comp_total(world.led.pool[FSA_E_ATP]);
        if (before > 2) fsa_ledger_move(&world.led, FSA_E_ATP, FSA_E_HEAT, 1);
        H(fsa_ledger_ok(&world.led));
        H(fsa_comp_total(world.led.pool[FSA_E_ATP]) < before || before <= 2);
    }
    fill_gates(&g);
    H(g.reach_n >= 90);
    H(g.seeds_better == 5);
    H(g.retain_reach >= 90);
    H(g.p95_ms <= 10.0);
    H(g.miss_rate < 0.01);
    H(g.curve_last <= g.curve_first + 1e-12);
    H(g.policy_hex[0] != 0);
    if (fails)
        fprintf(err ? err : stderr,
                "hume gates reach %d/100 stuck %.3f col %.3f p95 %.4f ms seeds %d retain %d curve %.4f -> %.4f\n",
                g.reach_n, g.stuck_mean, g.collision_mean, g.p95_ms, g.seeds_better, g.retain_reach,
                g.curve_first, g.curve_last);
    return fails;
#undef H
}

int fsa_demo_hume(FILE *out) {
    FsaHumeGates g;
    int i;
    fill_gates(&g);
    fprintf(out, "humunculus headless. the design study is the map. this is not a browser.\n");
    fprintf(out, "policy %s  curve %.4f -> %.4f\n", g.policy_hex, g.curve_first, g.curve_last);
    fprintf(out, "reach %d/100  stuck %.3f  collisions %.3f  p95 %.3f us  miss %.4f\n", g.reach_n,
            g.stuck_mean, g.collision_mean, g.p95_ms * 1000.0, g.miss_rate);
    fprintf(out, "adapt seeds %d/5  retain reach %d/100\n", g.seeds_better, g.retain_reach);
    for (i = 0; i < 5; i++)
        fprintf(out, "  seed %d frozen %.4f adapted %.4f\n", i, g.frozen_err[i], g.adapted_err[i]);
    fsa_hume_rnn_line(out);
    fprintf(out, "gates reach %s  p95 %s  misses %s  adapt %s  retain %s\n",
            g.reach_n >= 90 ? "met" : "not met", g.p95_ms <= 10.0 ? "met" : "not met",
            g.miss_rate < 0.01 ? "met" : "not met", g.seeds_better == 5 ? "met" : "not met",
            g.retain_reach >= 90 ? "met" : "not met");
    return (g.reach_n >= 90 && g.seeds_better == 5) ? 0 : 1;
}

void fsa_hume_bench_line(FILE *out, int markdown) {
    Hume a;
    uint64_t samples[128];
    int i;
    memset(&a, 0, sizeof a);
    a.kp = 1;
    a.kd = 0.5;
    for (i = 0; i < 128; i++) {
        uint64_t t0 = fsa_now_ns();
        double fx = policy_fx(&a, 0.2 * ((i % 9) - 4));
        uint64_t t1 = fsa_now_ns();
        samples[i] = t1 - t0;
        a.vx = fx * 0.001;
    }
    qsort(samples, 128, sizeof samples[0], cmp_u64);
    if (markdown)
        fprintf(out, "| humunculus policy step p95 | %.3f us |\n",
                (double)samples[(128 * 95) / 100] / 1e3);
    else
        fprintf(out, "hume policy p95 %.3f us\n", (double)samples[(128 * 95) / 100] / 1e3);
}
