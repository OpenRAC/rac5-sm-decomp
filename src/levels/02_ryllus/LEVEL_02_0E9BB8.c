/* RAC5 role
 * Symbol: func_0E9BB8
 * Name: UpdateDriftingParticle
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Advances one particle by a frame. Its age grows by a step and
 *   the particle is released when the age reaches one. Otherwise position,
 *   rotation, colour and size are updated from the motion record, and while
 *   the lift is above 0.00001 the lift and the velocity are damped.
 * Evidence: func_09DF10 destroys a particle and D_0020B358 holds the
 *   particle that is being updated, so releasing that one only clears the
 *   record. func_127300 blends the start and end colour by the age, and the
 *   size is blended the same way. The accepted LEVEL_01:0x1394D0 and
 *   LEVEL_01:0x172560 clear the pointer of a particle right after the same
 *   release call.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0E9BB8; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0E9BB8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 velocity;
    int pad_0C;
    float turn_sin;
    float turn_cos;
    float start_size;
    float end_size;
    float lift;
    float damping;
    float age;
    float age_step;
    unsigned int start_color;
    unsigned int end_color;
} Motion;

typedef struct {
    char pad_00[8];
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
    Motion motion;
} Particle;

struct ActiveParticle {
    Particle *record;
};

extern struct ActiveParticle D_0020B358;

extern void func_09DF10(Particle *particle);
extern unsigned int func_127300(unsigned int from, unsigned int to, float ratio);

#define FREE_PARTICLE(slot)                    \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        if ((slot) != 0) {                     \
            if ((slot) == D_0020B358.record) { \
                D_0020B358.record = 0;         \
            } else {                           \
                func_09DF10(slot);             \
            }                                  \
            (slot) = 0;                        \
        }                                      \
    } while (0)

static __inline__ void Add(Vec3 *to, const Vec3 *step)
{
    to->x += step->x;
    to->y += step->y;
    to->z += step->z;
}

static __inline__ void Turn(float *sine, float *cosine, float turn_sin, float turn_cos)
{
    float c = turn_cos * *cosine - turn_sin * *sine;
    float s = turn_cos * *sine + turn_sin * *cosine;

    *sine = s;
    *cosine = c;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

void func_0E9BB8(Particle *particle)
{
    Motion *motion = &particle->motion;

    motion->age += motion->age_step;
    if (motion->age >= 1.0f) {
        FREE_PARTICLE(particle);
        return;
    }
    Add(&particle->position, &motion->velocity);
    Turn(&particle->sine, &particle->cosine, motion->turn_sin, motion->turn_cos);
    particle->color = func_127300(motion->start_color, motion->end_color, motion->age);
    particle->size = Lerp(particle->motion.start_size, particle->motion.end_size, motion->age);
    if (motion->lift > 0.00001f) {
        float damping = motion->damping;
        motion->lift *= damping;
        motion->velocity.y += (1.0f - damping) * motion->lift;
        motion->velocity.x *= damping;
        motion->velocity.z *= damping;
    }
}
