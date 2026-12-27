/* RAC5 role
 * Symbol: func_1332B0
 * Name: EmitParticleAtPosition
 * Kind: inferred
 * Subsystem: Particles
 * Confidence: medium
 * Behavior: Randomizes size, spin and height around a supplied position and
 *   submits an effect.
 * Evidence: The random terms and source vector feed the emitter. The visual
 *   effect is inferred.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x134538
 */

typedef struct V3 {
    float x;
    float y;
    float z;
} V3;

extern int rand(void);

extern void func_0C9768(int type, int owner, float size, float life, float c, float d, float spin, V3 *pos, unsigned int mask, int colour, int a0, int i6, int i7);

static __inline__ float RandF(float scale, float bias)
{
    return (float)rand() * 4.6566129e-10f * scale + bias;
}

static __inline__ float RandS(float scale)
{
    return (float)rand() * 4.6566129e-10f * scale;
}

static __inline__ float Signed(float j, float bias, int n)
{
    return (j + bias) * ((float)(rand() % n) * 2.0f + -1.0f);
}

void func_1332B0(int a0, int a1, V3 *src)
{
    V3 p;
    float size;
    float spin;
    float life;

    size = RandF(0.056f, (1.0f / 25));
    spin = RandF(1.5707964f, 0.0f);
    life = RandF(0.2f, 0.05f);
    p.x = src->x;
    p.y = src->y;
    p.z = src->z;
    p.y = p.y + Signed(RandS(0.09f), 0.01f, 2);
    func_0C9768(1, a1, size, life, 0.75f, 0.0f, spin, &p, 0xFFFFFFFF, 0xFFFFFF, a0, 1, 0xF);
}
