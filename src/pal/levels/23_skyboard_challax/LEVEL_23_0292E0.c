/* RAC5 role
 * Symbol: func_0292E0
 * Name: EmitImpactDebris
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: high
 * Behavior: Emit five particles at the impact point using the scaled impulse speed and
 *   equal emission parameters of 0.75187963 divided by 30/25.
 * Evidence: BreakGroupPiece passes the transformed center and speed times the instance
 *   scale. The count passed to EmitDebrisParticles is the floor of 5.985.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x029378
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern float floorf(float);
extern void func_0F21A0(float, float, int, void *, int);
extern int D_001FED08;
extern char D_001C78F8[];
extern char D_001FEBD0[];

void func_0292E0(float param, float *vec)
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
    int mode = D_001FED08;
    float n;

    s.p = D_001C78F8;
    s.q = D_001FEBD0;
    s.a = vec[0];
    s.b = vec[1];
    s.c = vec[2];
    s.d = param * 0.0f;
    s.e = param * 0.1f;
    s.f = param;
    s.g = param;
    n = floorf(5.9850006f);
    if (0.0f < n) {
        func_0F21A0((0.75187963f / STEP), (0.75187963f / STEP), mode, &s, (int)n);
    }
}
