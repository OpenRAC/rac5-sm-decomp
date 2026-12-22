/* RAC5 role
 * Symbol: func_030508
 * Name: UpdateParticleSystem
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Advances every particle in the groups of a system by one frame.
 *   It adds one to the age, takes one from the time left and removes a
 *   particle whose age passes the configured life or whose time is over. A
 *   particle that is about to touch something calls the contact callback of
 *   the system. A free particle takes a movement and collision step, while a
 *   resting one only has its spin slowed. The spin is then applied to the
 *   rotation matrix. A resting particle that has waited long enough sinks with
 *   a constant acceleration and is removed once it is below its own size. A
 *   removed particle is replaced by the last one of its group, and the group
 *   count is written back.
 * Evidence: func_02C0B0 is the particle step (life, position, velocity,
 *   contact ring) and func_104D58 rotates a 3x3 matrix around an axis from a
 *   sine and a cosine. The flag masks 0x15, 0x10 and 4 match the ones used in
 *   func_02C0B0. Group items are 0x84 bytes and the last item is copied over
 *   the removed one. func_030500 is an empty function, so its purpose is
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x030508; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x030508 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float elements[9];
} Rotation;

typedef struct {
    Vec3 axis;
    float sine;
    float cosine;
} Spin;

typedef struct {
    unsigned char flags;
    char reserved01[3];
    Vec3 velocity;
    Spin spin;
    float elapsed;
    Vec3 normal;
    float remaining;
} ParticleMotion;

typedef struct {
    Rotation rotation;
    Vec3 position;
    ParticleMotion motion;
    float age;
    float scale;
    float time_left;
    float flight_time;
    float initial_y;
    char reserved7c[4];
    int type;
} Particle;

typedef struct ParticleGroup {
    struct ParticleGroup *next;
    char reserved04[8];
    Particle *items;
    int count;
} ParticleGroup;

typedef struct {
    float gravity;
    float spin_drag;
    float reserved08[0x13];
} MotionParameters;

typedef struct {
    float lifetime;
    char reserved04[0x18];
    float launch_delay;
    float flight_acceleration;
    char reserved24[4];
    MotionParameters motion;
} ParticleConfig;

typedef struct {
    char reserved00[0x10];
    float flight_limit;
    char reserved14[0xb4];
    float collision_scale;
    char reservedcc[0x18];
} ParticleType;

typedef struct ParticleSystem ParticleSystem;
typedef void (*ContactCallback)(ParticleSystem *, Vec3 *, Vec3 *);

struct ParticleSystem {
    char reserved00[8];
    ParticleGroup *groups;
    char reserved0c[0x10];
    ParticleConfig *config;
    ParticleType *types;
    ContactCallback *callbacks;
};

typedef struct {
    Vec3 point;
    Vec3 normal;
} ContactResult;

struct PendingContactQueue;
extern struct PendingContactQueue D_001E3E88;

extern float sqrtf(float);
extern void func_02C0B0(ParticleMotion *, struct PendingContactQueue *, Vec3 *,
                        ContactResult *, const MotionParameters *, float, float);
extern void func_104D58(Rotation *, const Rotation *, int,
                        float, float, float, float, float);
extern void func_030500(void);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int IsTouching(ParticleMotion *motion)
{
    return (motion->flags & 0x15) == 0x10 && motion->remaining <= 1.0f;
}

static __inline__ void SlowSpin(Spin *spin, float keep)
{
    float cosine = spin->cosine * keep + (1.0f - keep);
    float sine = spin->sine * keep;
    float inverse = 1.0f / Sqrt(cosine * cosine + sine * sine);

    spin->cosine = cosine * inverse;
    spin->sine = sine * inverse;
}

static __inline__ void StepMotion(ParticleMotion *motion, struct PendingContactQueue *queue, Vec3 *position,
                                  ContactResult *contact, const MotionParameters *parameters, float radius, float left)
{
    if (motion->flags & 4)
        SlowSpin(&motion->spin, parameters->spin_drag);
    else
        func_02C0B0(motion, queue, position, contact, parameters, radius, left);
}

static __inline__ void ApplySpin(Particle *particle, ParticleMotion *motion)
{
    func_104D58(&particle->rotation, &particle->rotation, 0, particle->motion.spin.axis.x, particle->motion.spin.axis.y,
                particle->motion.spin.axis.z, motion->spin.sine, motion->spin.cosine);
}

void func_030508(ParticleSystem *system)
{
    ContactCallback on_contact = *system->callbacks;
    ParticleConfig *config = system->config;
    float lifetime = config->lifetime;
    ParticleGroup *group;
    ContactResult contact;

    for (group = system->groups; group != 0; group = group->next) {
        Particle *particle = group->items;
        Particle *end = particle + group->count;

        do {
            float age = particle->age + 1.0f;
            float left;
            float radius;
            ParticleType *type;

            if (age > lifetime)
                goto remove;
            particle->age = age;
            left = particle->time_left - 1.0f;
            if (left < 0.0f)
                goto remove;
            particle->time_left = left;

            if (on_contact != 0 && (unsigned char)IsTouching(&particle->motion))
                on_contact(system, &particle->position, &particle->motion.velocity);

            type = &system->types[particle->type];
            radius = type->collision_scale * particle->scale;
            StepMotion(&particle->motion, &D_001E3E88, &particle->position, &contact, &config->motion, radius,
                       config->lifetime - particle->age);
            ApplySpin(particle, &particle->motion);

            if (particle->motion.flags & 4) {
                float time;

                if (particle->flight_time == 1.0e30f) {
                    particle->flight_time = -config->launch_delay;
                    particle->initial_y = particle->position.y;
                }
                time = particle->flight_time + 1.0f;
                if (time > 0.0f) {
                    float offset = config->flight_acceleration * 0.5f * time * time;

                    if (offset < -(radius + particle->scale * (type->flight_limit * 2.0f + 1.0f)))
                        goto remove;
                    particle->position.y = particle->initial_y + offset;
                }
                particle->flight_time = time;
            }
            particle++;
            continue;

        remove:
            end--;
            ((void (*)(Particle *particle))func_030500)(particle);
            *particle = *end;
        } while (particle != end);

        group->count = end - group->items;
    }
}
