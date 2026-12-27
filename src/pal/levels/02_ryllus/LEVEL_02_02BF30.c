/* RAC5 role
 * Symbol: func_02BF30
 * Name: EmitImpactDebris
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Emit five particles at the impact point using the scaled impulse speed and
 *   equal emission parameters of 0.75187963 divided by 30/25.
 * Evidence: BreakGroupPiece passes the transformed center and speed times the instance
 *   scale. The count passed to EmitDebrisParticles is the floor of 5.985.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x02C028
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float floorf(float);
extern void func_105468(float, float, int, void *, int);
extern int D_00248D88;
extern char D_00209178[];
extern char D_00248C50[];

void func_02BF30(float param, float *vec)
{
    struct {
        float a;
        float b;
        float c;
        float d;
        float e;
        float f;
        float g;
        void *p;
        void *q;
    } s;
    int mode = D_00248D88;
    float n;

    s.p = D_00209178;
    s.q = D_00248C50;
    s.a = vec[0];
    s.b = vec[1];
    s.c = vec[2];
    s.d = param * 0.0f;
    s.e = param * 0.1f;
    s.f = param;
    s.g = param;
    n = floorf(5.9850006f);
    if (0.0f < n) {
        func_105468((0.75187963f / STEP), (0.75187963f / STEP), mode, &s, (int)n);
    }
}
