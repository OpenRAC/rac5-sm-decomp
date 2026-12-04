/* USA LEVEL_01.REL:0x035AC0. Updates and compacts the active particle groups.
 * Default GNU EE link: 964/1032 bytes, first difference +0x0.
 * Confirm the contact result size and the contract for the per-item leaf call.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float elements[9];
} Rotation;

typedef struct {
    unsigned char flags;
    char reserved01[3];
    Vec3 velocity;
    Vec3 axis;
    float sine;
    float cosine;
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
    float lifetime;
    char reserved04[0x18];
    float launch_delay;
    float flight_acceleration;
    char reserved24[4];
    float motion_parameters[0x15];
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
extern struct PendingContactQueue D_00234BC0;

extern float sqrtf(float);
extern void func_02F108(ParticleMotion *, struct PendingContactQueue *, Vec3 *,
                        ContactResult *, const float *, float, float);
extern void func_129130(Rotation *, const Rotation *,
                        float, float, float, float, float);
extern void func_035AB8(void);

void func_035AC0(ParticleSystem *system)
{
    ContactCallback on_contact = *system->callbacks;
    ParticleConfig *config = system->config;
    float lifetime = config->lifetime;
    ParticleGroup *group = system->groups;
    ContactResult contact;

    if (group != 0) {
        do {
            Particle *particle = group->items;
            Particle *end = particle + group->count;

            do {
                float age = particle->age + 1.0f;
                float time_left;
                float scale;
                ParticleType *type;

                if (lifetime < age)
                    goto remove_particle;
                time_left = particle->time_left - 1.0f;
                particle->age = age;
                if (time_left < 0.0f)
                    goto remove_particle;
                particle->time_left = time_left;

                if (on_contact != 0 && (particle->motion.flags & 0x15) == 0x10
                    && particle->motion.remaining <= 1.0f) {
                    on_contact(system, &particle->position, &particle->motion.velocity);
                }

                type = &system->types[particle->type];
                scale = type->collision_scale * particle->scale;
                if (particle->motion.flags & 4) {
                    float blend = config->motion_parameters[1];
                    float sine = particle->motion.sine * blend;
                    float cosine = particle->motion.cosine * blend + (1.0f - blend);
                    float inverse = 1.0f / sqrtf(cosine * cosine + sine * sine);
                    particle->motion.sine = sine * inverse;
                    particle->motion.cosine = cosine * inverse;
                } else {
                    func_02F108(&particle->motion, &D_00234BC0, &particle->position,
                                &contact, config->motion_parameters, scale,
                                config->lifetime - particle->age);
                }

                func_129130(&particle->rotation, &particle->rotation,
                            particle->motion.axis.x, particle->motion.axis.y,
                            particle->motion.axis.z, particle->motion.sine,
                            particle->motion.cosine);

                if (particle->motion.flags & 4) {
                    float time;
                    if (particle->flight_time == 1.0e30f) {
                        particle->initial_y = particle->position.y;
                        particle->flight_time = -config->launch_delay;
                    }
                    time = particle->flight_time + 1.0f;
                    if (0.0f < time) {
                        float offset = (config->flight_acceleration * 0.5f) * time * time;
                        float limit = type->flight_limit;
                        limit = -(scale + particle->scale * (limit + limit + 1.0f));
                        if (offset < limit)
                            goto remove_particle;
                        particle->position.y = particle->initial_y + offset;
                    }
                    particle->flight_time = time;
                }

                ++particle;
                continue;

            remove_particle:
                --end;
                func_035AB8();
                *particle = *end;
            } while (particle != end);

            group->count = end - group->items;
            group = group->next;
        } while (group != 0);
    }
}
