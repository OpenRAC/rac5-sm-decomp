/* RAC5 role
 * Symbol: func_133130
 * Name: EmitRandomParticle
 * Kind: descriptive
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Emits a particle at the supplied position with randomized size,
 *   spin and drift.
 * Evidence: func_0C9768 receives the position, two colors and the random
 *   parameters. The effect name is unknown.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x1343B8
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

extern int rand(void);

extern void func_0C9768(int type, int owner, V3 *pos, float size, float life, float c, float d, float spin, unsigned int mask, unsigned int colour, int a0, int i6, int i7);

static __inline__ float RandF(float scale, float bias)
{
    return (float)rand() * 4.6566129e-10f * scale + bias;
}

void func_133130(int a0, int a1, V3 *pos)
{
    float size;
    float spin;
    float d;
    float life;

    size = RandF((0.0066666677594184875f * 30.0f / 25.0f), 0.04f);
    spin = RandF(1.5707963705062866f, 0.0f);
    d = RandF(-(0.0016666667070239782f * STEP), -0.004f);
    life = RandF(0.15000000596046448f, 0.15000000596046448f);
    func_0C9768(1, a1, pos, size, life, 0.75f, d, spin, 0xFF037CFA, 0xA0037CFA, a0, 1, 0);
}
