/* RAC5 role
 * Symbol: func_0E6678
 * Name: UpdateFallingParticle
 * Kind: descriptive
 * Subsystem: Particles / Motion
 * Confidence: medium
 * Behavior: Update of a falling particle. It gives the particle a random
 *   spin of either direction. Above the floor height it runs the common drift
 *   update and returns 0. At the floor it puts the particle just above it,
 *   sets a start and an end size, a fade rate from its opacity and a small
 *   downward drift, installs the ground update and returns 1.
 * Evidence: func_0D0940 is the common sprite drift update and func_0E65B0
 *   the update that takes over on the ground. Its callers act on the result 1,
 *   for example by releasing the particle. What the particle shows is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0E6678; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0E6678 */
typedef struct Particle Particle;

typedef struct {
    float x;
    float y;
    float z;
    float startSize;
    float endSize;
    char pad14[0x20 - 0x14];
    float fraction;
    char pad24[4];
    unsigned int color;
    float fadeRate;
    char pad30[0x3C - 0x30];
    float floorHeight;
} Motion;

struct Particle {
    void (*update)(Particle *particle);
    char pad04[0x10 - 0x04];
    float height;
    char pad14[4];
    float spin;
    char pad1C[0x24 - 0x1C];
    Motion motion;
};

extern int rand(void);
extern void func_0D0940(Particle *particle);
extern void func_0E65B0(Particle *particle);

static inline int RandomIndex(int count)
{
    return count ? rand() % count : 0;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;
    float value = (float)rand() * 4.656612873077393e-10f * range;

    value += low;
    return value;
}

static inline float RandomSign(void)
{
    return -1.0f + 2.0f * RandomIndex(2);
}

static inline void UpdateSpin(Particle *particle)
{
    particle->spin = RandomRange(-0.029f, 0.029f) * RandomSign() + 0.03f;
}

int func_0E6678(Particle *particle)
{
    Motion *motion;

    UpdateSpin(particle);
    motion = &particle->motion;
    if (particle->height < motion->floorHeight) {
        particle->height = motion->floorHeight + 0.03f;
        motion->startSize = 15.0002985f;
        motion->endSize = 7.50014925f;
        motion->fadeRate = (motion->color >> 24) / (motion->startSize - motion->endSize);
        motion->fraction = 0.0f;
        motion->y = -0.002f;
        motion->x = motion->z = motion->fraction;
        particle->update = func_0E65B0;
        return 1;
    }
    func_0D0940(particle);
    return 0;
}
