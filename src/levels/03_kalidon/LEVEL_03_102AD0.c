/* RAC5 role
 * Symbol: func_102AD0
 * Name: UpdateSpinningParticle
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Particle callback: picks a random spin between -0.029 and 0.029,
 *   gives it a random sign, adds 0.03, stores the result in the particle and
 *   calls func_0E4D28 to update it. Returns nothing.
 * Evidence: The function at LEVEL_01:0x104300 stores the address of this
 *   routine in the callback slot of the same record. rand is called twice;
 *   that the field at 0x18 is a spin is an inference.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x102AD0; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x102AD0 */
typedef struct {
    char pad_00[0x18];
    float spin;
} Fx;

extern int rand(void);
extern void func_0E4D28(Fx *effect);

static inline float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static inline int RandomInt(int count)
{
    return rand() % count;
}

static inline float RandomScaled(float scale)
{
    return Random() * scale;
}

static inline float RandomSign(void)
{
    return RandomInt(2) * 2.0f + -1.0f;
}

static inline float RandomSignedRange(float low, float high)
{
    return (RandomScaled(high - low) + low) * RandomSign();
}

void func_102AD0(Fx *effect)
{
    effect->spin = RandomSignedRange(-0.029f, 0.029f) + 0.03f;
    func_0E4D28(effect);
}
