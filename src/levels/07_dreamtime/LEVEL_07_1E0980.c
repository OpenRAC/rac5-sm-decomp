/* RAC5 role
 * Symbol: func_1E0980
 * Name: UpdateParticleStream
 * Kind: descriptive
 * Subsystem: Particles / Stream
 * Confidence: high
 * Behavior: Updates all particle blocks of one stream. Each particle
 *   advances its time and is removed by copying the last particle over it when
 *   it is past its end and fade time. Only every n-th particle is tested in a
 *   frame, once against the ground and once against objects, over the path of
 *   the next time step; a hit sets the end time of the particle and marks it,
 *   and a hit object is damaged through its class callback. A marked particle
 *   that reaches its end emits an impact effect, plays a sound and stops its
 *   own sound. The counters for the spread of the tests are advanced once per
 *   call.
 * Evidence: func_0213A0 and func_0216A8 are the ground and object path
 *   tests, the table D_0022DA58 holds amount, element and hit class,
 *   func_0F08C8 emits an effect at a position with a direction, func_1E0950
 *   stops the sound of a particle. The full layout of the settings record is
 *   not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1E0980; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1E0980 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Actor Actor;

typedef struct {
    char pad00[0x20];
    int (*damage)(Actor *actor, float amount, int element, int hit_class, const Vec4 *point, const Vec4 *direction, void *source);
} ActorClass;

struct Actor {
    char pad00[0x40];
    ActorClass *actor_class;
};

typedef struct {
    int kind;
    float amount;
    int element;
    int hit_class;
} DamageInfo;

typedef struct Sound Sound;

struct Sound {
    char pad00[0x10];
    Sound **handle;
};

typedef struct {
    float time;
    float end;
    float ground_time;
    float actor_time;
    Vec3 position;
    Vec3 velocity;
    unsigned int flags;
    Sound *sound;
} Particle;

typedef struct Block Block;

struct Block {
    Block *next;
    char pad04[8];
    Particle *particles;
    int count;
};

typedef struct {
    int field_00;
    float speed;
    int field_08;
    int ground_tests;
    int field_10;
    int actor_tests;
    char pad18[8];
    int hit_mask;
    int hit_filter;
    int effect;
    float effect_size;
    char pad30[0x64 - 0x30];
    float tail;
    float tail_rate;
    char pad6C[0x9C - 0x6C];
    float step;
    float hit_scale;
    float ground_step;
    char padA8[0xB0 - 0xA8];
    float actor_step;
    float actor_margin;
} Settings;

typedef struct {
    char pad00[8];
    Block *blocks;
    char pad0C[0x18 - 0xC];
    int count;
    Settings *settings;
    int ground_index;
    int actor_index;
    int damage;
    void *source;
} Stream;

typedef struct {
    Vec3 normal;
    int part;
    int kind;
    char pad14[0x20 - 0x14];
} Contact;

extern DamageInfo D_0022DA58[];

extern int func_0213A0(float distance, float *out, Contact *contact, const Vec3 *from, const Vec3 *direction, unsigned int mask,
                       unsigned int filter, unsigned int reject);
extern int func_0216A8(float *out, Contact *contact, Actor **target, const Vec3 *from, const Vec3 *direction, int mask, int filter,
                       float distance);
extern void func_0F08C8(unsigned int index, Vec3 *position, Vec3 *direction, float size);
extern void func_1E0838(Settings *settings, int which, Vec3 *position);
extern void func_1E0950(Particle *particle, Settings *settings);
extern void SND_StopPositionalSound(Sound *sound, int now) __asm__("SND_StopPositionalSound__FP14SND_Positionalb");

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static inline void SetPoint(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

static inline void SetDirection(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 0.0f;
}

static inline float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        break;
    case 2:
        return info->amount * 0.5f;
    }
    return info->amount;
}

static inline int Damage(Actor *actor, int damage, const Vec4 *point, const Vec4 *direction, void *source)
{
    DamageInfo *info;

    if (actor->actor_class->damage == 0)
        return -1;
    info = &D_0022DA58[damage];
    return actor->actor_class->damage(actor, DamageOf(info), info->element, info->hit_class, point, direction, source);
}

static inline void HitActor(Actor *actor, const Stream *stream, const Vec3 *position, const Vec3 *velocity)
{
    Vec4 point;
    Vec4 direction;

    if (actor != 0 && actor->actor_class->damage != 0) {
        SetPoint(&point, position);
        SetDirection(&direction, velocity);
        Damage(actor, stream->damage, &point, &direction, stream->source);
    }
}

static inline int HasFlag(unsigned char flags, unsigned char flag)
{
    return (flags & flag) != 0;
}

void func_1E0980(Stream *stream)
{
    Settings *settings = stream->settings;
    int ground_wait = stream->ground_index;
    int actor_wait = stream->actor_index;
    float speed = settings->speed;
    Block *block;
    Vec3 position;
    Contact ground;
    Contact contact;
    float ground_distance;
    float actor_distance;
    Actor *actor;
    int ground_reset;
    int actor_reset;
    int groups;

    groups = (stream->count + settings->ground_tests - 1) / settings->ground_tests;
    ground_reset = groups - 1;
    stream->ground_index = (ground_wait + 1) % groups;
    groups = (stream->count + settings->actor_tests - 1) / settings->actor_tests;
    actor_reset = groups - 1;
    stream->actor_index = (actor_wait + 1) % groups;
    for (block = stream->blocks; block != 0; block = block->next) {
        Particle *particle = block->particles;
        Particle *end = particle + block->count;

        do {
            float time = particle->time + settings->step;

            if (!(particle->end + (settings->tail + settings->tail_rate * time) < time)) {
                int flags = particle->flags;

                particle->time = time;
                if (HasFlag(flags, 1)) {
                    float next = particle->ground_time;

                    if (ground_wait != 0 && time < next) {
                        ground_wait--;
                    } else {
                        float until = next + settings->ground_step;
                        float start;

                        if (particle->end <= until) {
                            until = particle->end;
                            flags &= ~1;
                        }
                        start = speed * next;
                        AddScaled(&position, &particle->position, &particle->velocity, start);
                        if (func_0213A0(speed * until - start, &ground_distance, &ground, &position, &particle->velocity, 0x4868, 0x4000, 0)) {
                            flags = (flags & ~1) | 4;
                            particle->end = next + ground_distance * settings->hit_scale;
                        } else {
                            particle->ground_time = until;
                        }
                        ground_wait = ground_reset;
                    }
                }
                if (HasFlag(flags, 2)) {
                    float next = particle->actor_time;

                    if (next - time <= 0.0f || (actor_wait <= 0 && next - time < settings->actor_margin)) {
                        float until = next + settings->actor_step;
                        float start;
                        float length;

                        if (particle->end <= until) {
                            until = particle->end;
                            flags &= ~3;
                        }
                        start = speed * next;
                        length = speed * until - start;
                        if (length > 0.0f) {
                            AddScaled(&position, &particle->position, &particle->velocity, start);
                            if (func_0216A8(&actor_distance, &contact, &actor, &position, &particle->velocity, settings->hit_mask, settings->hit_filter, length)) {
                                particle->end = next + actor_distance * settings->hit_scale;
                                flags = (flags & ~3) | 4;
                                HitActor(actor, stream, &position, &particle->velocity);
                            } else {
                                particle->actor_time = until;
                            }
                        }
                        actor_wait = actor_reset;
                    } else {
                        actor_wait--;
                    }
                }
                if (HasFlag(flags, 4) && particle->end - time <= settings->step) {
                    AddScaled(&position, &particle->position, &particle->velocity, particle->end * settings->speed);
                    Negate(&ground.normal, &particle->velocity);
                    func_0F08C8(settings->effect, &position, &ground.normal, settings->effect_size);
                    func_1E0838(settings, 1, &position);
                    if (particle->sound != 0) {
                        SND_StopPositionalSound(particle->sound, 1);
                        particle->sound = 0;
                    }
                    flags &= ~4;
                }
                particle->flags = (unsigned char)flags;
                particle++;
            } else {
                func_1E0950(particle, settings);
                end--;
                if (particle == end)
                    break;
                *particle = *end;
                if (particle->sound != 0)
                    particle->sound->handle = &particle->sound;
            }
        } while (particle != end);
        block->count = end - block->particles;
    }
}
