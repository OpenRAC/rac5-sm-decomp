/* RAC5 role
 * Symbol: func_18FBD0
 * Name: EmitRandomParticle
 * Kind: inferred
 * Subsystem: Level objects
 * Confidence: medium
 * Behavior: Generates randomized motion and scale for one particle.
 * Evidence: Repeated RandF results feed func_0D2058 alongside two colors.
 *   The original name is unknown.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x190FD8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern int rand(void);

extern void func_0D2058(int one, int p2, int p3, float a, float b, float c, float d, float e, unsigned int k1, unsigned int k2, int obj, int one2, int type);

static __inline__ float RandF(float scale, float bias)
{
    return (float)rand() * 4.6566129e-10f * scale + bias;
}

void func_18FBD0(int obj, int p2, int p3)
{
    float a;
    float e;
    float d;
    float b;

    a = RandF((0.07500000298023224f * STEP), (0.07500000298023224f * STEP));
    e = RandF(1.5707963705062866f, 0.0f);
    d = RandF(0.00119999936f, (0.0033333336468786f * STEP));
    b = RandF(0.0599999874830246f, 0.15000000596046448f);
    func_0D2058(1, p2, p3, a, b, 0.5f, d, e, 0xFFFABD63, 0xA0CA7B07, obj, 1, 0xE);
}
