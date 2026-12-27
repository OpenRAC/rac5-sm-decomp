/* RAC5 role
 * Symbol: func_07DA48
 * Name: UpdateObjectBeams
 * Kind: descriptive
 * Subsystem: Particles / Beams
 * Confidence: medium
 * Behavior: Update callback of a particle group. A beam of the first kind
 *   moves from its start point to a point above its owner, then follows the
 *   owner while its width and length grow to full size. A beam of the second
 *   kind grows, then leaves its place with an increasing speed while it
 *   shrinks to half size. Each phase has its own duration. A finished beam is
 *   removed: the first one by moving the start of the batch, any other one by
 *   copying a later record over it. The first index and the count of the batch
 *   are stored again.
 * Evidence: The accepted LEVEL_01:0x075998 registers this address with the
 *   draw callback at 0x077548 for records of 68 bytes, and LEVEL_01:0x078008
 *   fills the same record; no direct call exists. The record copied over a
 *   finished beam is the one after the last, because the end is lowered only
 *   after the copy. The phase names follow from the way the fields change.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x07DBF8
 */

/* LEVEL_02.REL:0x07DBF8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned int color;
    float fall_time;
    float hold_time;
    float length;
    float width;
    float eye_offset;
    float up_offset;
} Settings;

typedef struct {
    char pad_00[0x10];
    Vec3 up;
    char pad_1C[0x14];
    Vec3 position;
} Owner;

typedef struct {
    Owner *owner;
    Settings *settings;
    Vec3 position;
    Vec3 velocity;
    Vec3 origin;
    float rate;
    float time;
    float speed;
    float width;
    float length;
    unsigned char follows;
    unsigned char sideways;
    unsigned char rising;
    char pad_43;
} Particle;

typedef struct ParticleList {
    struct ParticleList *previous;
    struct ParticleList *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleList;

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void LerpVector(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = Lerp(a->x, b->x, t);
    out->y = Lerp(a->y, b->y, t);
    out->z = Lerp(a->z, b->z, t);
}

static __inline__ void Approach(Particle *particle, const Vec3 *target, float t)
{
    Vec3 *position = &particle->position;

    position->x = (target->x - particle->origin.x) * t + particle->origin.x;
    position->y = (target->y - particle->origin.y) * t + particle->origin.y;
    position->z = (target->z - particle->origin.z) * t + particle->origin.z;
}

static __inline__ float Shorten(float length, int sideways)
{
    if (sideways)
        return length * 0.75f;
    return length;
}

static __inline__ unsigned char UpdateRising(Particle *particle)
{
    Settings *settings = particle->settings;
    float length = 0.0f; /* the retail code loads this 0 first and also clears the time with it */
    float width;

    particle->time += particle->rate;
    if (!particle->follows) {
        Vec3 target;

        if (particle->time > 1.0f) {
            particle->time = 0.0f;
            particle->rate = (1.0f / 25) / settings->hold_time;
            particle->follows = 1;
            return 1;
        }
        length = settings->length * 0.5f;
        AddScaled(&target, &particle->owner->position, &particle->owner->up, settings->up_offset);
        Approach(particle, &target, particle->time);
    } else {
        if (particle->time > 1.0f)
            return 0;
        width = Lerp(settings->width * 0.5f, settings->width, particle->time);
        length = Lerp(settings->length * 0.5f, settings->length, particle->time);
        particle->width = width;
    }
    particle->length = length;
    return 1;
}

static __inline__ unsigned char UpdateFalling(Particle *particle)
{
    Settings *settings = particle->settings;
    float length = 0.0f; /* the retail code loads this 0 first and also clears the time with it */
    float width;

    if (particle->follows) {
        float time = particle->time + particle->rate;

        particle->time = time;
        if (time > 1.0f) {
            particle->time = 0.0f;
            particle->follows = 0;
            particle->rate = (1.0f / 25) / settings->fall_time;
            return 1;
        }
        length = Shorten(Lerp(0.001f, settings->length, time), particle->sideways);
        particle->width = Lerp(0.001f, settings->width, time);
    } else {
        particle->time += particle->rate;
        if (particle->time > 1.0f)
            return 0;
        particle->speed += (0.033333335f * STEP * STEP);
        AddScaled(&particle->position, &particle->position, &particle->velocity, particle->speed);
        width = Lerp(settings->width, settings->width * 0.5f, particle->time);
        length = Lerp(settings->length, settings->length * 0.5f, particle->time);
        particle->width = width;
    }
    particle->length = length;
    return 1;
}

void func_07DA48(ParticleList *list)
{
    ParticleList *group;

    for (group = list->next; group != list; group = group->next) {
        Particle *first = group->particles + group->first;
        Particle *end = first + group->count;
        Particle *particle = first;

        do {
            unsigned char alive = 1; /* the retail code loads this 1 before it tests rising */

            if (particle->rising)
                alive = UpdateRising(particle);
            else
                alive = UpdateFalling(particle);
            if (!alive) {
                if (particle == first) {
                    first++;
                    particle = first;
                    continue;
                }
                *particle = *end;
                end--;
            }
            particle++;
        } while (particle != end);
        group->count = end - first;
        group->first = first - group->particles;
    }
}
