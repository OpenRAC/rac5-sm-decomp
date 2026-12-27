/* RAC5 role
 * Symbol: func_1900D0
 * Name: EmitRandomParticle
 * Kind: inferred
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Chooses random scale, spin and drift values and submits an
 *   effect.
 * Evidence: Four RandF calls feed func_0D2058. The visual effect is inferred.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x1914D8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int rand(void);

extern void func_0D2058(int one, int p2, int p3, float a, float b, float c, float d, float e, unsigned int k1, unsigned int k2, int obj, int one2, int type);

static __inline__ float RandF(float scale, float bias)
{
    return (float)rand() * 4.6566129e-10f * scale + bias;
}

void func_1900D0(int obj, int p2, int p3)
{
    float a;
    float e;
    float d;
    float b;

    a = RandF((0.0066666677594184875f * 30.0f / 25.0f), (1.0f / 25));
    e = RandF(1.5707964f, 0.0f);
    d = RandF(-(0.0016666667070239782f * STEP), -0.004f);
    b = RandF(0.030000001192092896f, 0.03999999910593033f);
    func_0D2058(1, p2, p3, a, b, 0.75f, d, e, 0xFF037CFA, 0xA0037CFA, obj, 1, 0);
}
