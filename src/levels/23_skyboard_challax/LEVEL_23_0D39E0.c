/* RAC5 role
 * Symbol: func_0D39E0
 * Name: UpdateRadialParticle
 * Kind: descriptive
 * Subsystem: Particles / Radial burst
 * Confidence: high
 * Behavior: Update function of a radial particle. It adds one thirtieth of a
 *   second to the age, moves the particle along its direction, turns its axis
 *   and blends the four color channels between the start and end color. When
 *   the life is over it frees the particle.
 * Evidence: func_08D1C8 is the particle destroy function and D_001C9798 the
 *   particle being updated. The function at LEVEL_01:0x0DCAF8 creates the
 *   particles and installs this body as their update function.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0D39E0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0D39E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 velocity;
    float age;
    float lifetime;
    unsigned char from[4];
    unsigned char to[4];
    float field_1C;
    float sine;
    float cosine;
    float blend;
    float step;
} Motion;

typedef struct Particle {
    void (*update)(struct Particle *particle);
    unsigned int field_04;
    unsigned int color;
    Vec3 position;
    float field_18;
    float axis_x;
    float axis_y;
    Motion motion;
} Particle;

extern struct {
    Particle *particle;
} D_001C9798;
extern void func_08D1C8(Particle *particle);

static inline void AddScaled(Vec3 *out, const Vec3 *step, float amount)
{
    out->x += step->x * amount;
    out->y += step->y * amount;
    out->z += step->z * amount;
}

static inline void SetAlpha(unsigned int *color, int value)
{
    *color = (*color & 0x00FFFFFF) | (value << 24);
}

static inline void SetBlue(unsigned int *color, int value)
{
    *color = (*color & 0xFF00FFFF) | (value << 16);
}

static inline void SetGreen(unsigned int *color, int value)
{
    *color = (*color & 0xFFFF00FF) | (value << 8);
}

static inline void SetRed(unsigned int *color, int value)
{
    *color = (*color & 0xFFFFFF00) | value;
}

static inline int Blend(int from, int to, float amount)
{
    return (int)((to - from) * amount) + from;
}

static inline void Rotate(Particle *particle, float sine, float cosine)
{
    float y = cosine * particle->axis_y - sine * particle->axis_x;
    float x = cosine * particle->axis_x + sine * particle->axis_y;

    particle->axis_x = x;
    particle->axis_y = y;
}

static inline void Free(Particle *particle)
{
    if (particle != 0) {
        if (particle == D_001C9798.particle) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                D_001C9798.particle = 0;
            } while (0);
        } else {
            func_08D1C8(particle);
        }
    }
}

void func_0D39E0(Particle *particle)
{
    Motion *motion = &particle->motion;

    motion->age += 0.033333335f;
    if (motion->age >= motion->lifetime) {
        Free(particle);
        return;
    }
    AddScaled(&particle->position, &motion->velocity, 0.033333335f);
    Rotate(particle, motion->sine, motion->cosine);
    SetAlpha(&particle->color, Blend(motion->from[3], motion->to[3], motion->blend));
    SetBlue(&particle->color, Blend(motion->from[2], motion->to[2], motion->blend));
    SetGreen(&particle->color, Blend(motion->from[1], motion->to[1], motion->blend));
    SetRed(&particle->color, Blend(motion->from[0], motion->to[0], motion->blend));
    motion->blend += motion->step;
}
