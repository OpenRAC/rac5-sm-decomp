/* USA LEVEL_07.REL 0x1053E0.
 * Profile pinned linked 1132/1136 bytes.
 * 265 differing words, starting at +0x0.
 * Next trial. Compare the saved axis and normal lifetimes, then recover the
 * original per-batch frame and preserve each rand call.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float low, high;
} Range;

typedef struct {
    Range value28, value2C, lifetime, speed;
    unsigned int mode20;
    float limit34;
    unsigned int color;
} ParticleSettings;

typedef struct {
    Range value38, value3C, value44, lift;
    ParticleSettings *particle;
} EmitterSettings;

typedef struct {
    unsigned int color;
    Vec3 position, velocity;
    float age, inverse_lifetime, angle, value28, value2C;
    unsigned int mode;
    float value34, value38, value3C;
    unsigned int alpha;
    float value44;
} Particle;

extern void *func_099608(char *, int, int);
extern int rand(void);
extern float sqrtf(float);

static inline float interpolate(Range *range)
{
    float low = range->low;
    float delta = range->high - low;

    return low + delta * ((float)rand() * 4.656612873077393e-10f);
}

void func_1053E0(int emitter, int count, EmitterSettings *settings,
                 Vec3 *origin, Vec3 *end, Vec3 *up)
{
    Vec3 delta, axis, normal;
    ParticleSettings *particle_settings = settings->particle;
    float inverse;
    int emitted;

    delta.x = end->x - origin->x;
    delta.y = end->y - origin->y;
    delta.z = end->z - origin->z;
    inverse = 1.0f / sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    axis.x = inverse * delta.x;
    axis.y = inverse * delta.y;
    axis.z = inverse * delta.z;
    normal.x = up->y * axis.z - up->z * axis.y;
    normal.y = up->z * axis.x - up->x * axis.z;
    normal.z = up->x * axis.y - up->y * axis.x;

    while (count != 0) {
        Particle *particle = func_099608((char *)&emitted, emitter, count);
        Particle *limit;

        if (emitted == 0) {
            return;
        }
        limit = particle + emitted;
        for (; particle != limit; ++particle) {
            float speed, lift, along;
            float width;

            particle->age = 0.0f;
            particle->color = particle_settings->color;
            particle->inverse_lifetime = 1.0f / (interpolate(&particle_settings->lifetime) * 30.0f);
            particle->angle = (float)rand() * 4.656612873077393e-10f * 6.2831855f + 0.0f;
            particle->value28 = interpolate(&particle_settings->value28);
            particle->value2C = interpolate(&particle_settings->value2C);
            width = particle_settings->limit34 - 0.0f;
            particle->value34 = width * ((float)rand() * 4.656612873077393e-10f) + 0.0f;
            particle->mode = particle_settings->mode20;
            particle->value38 = interpolate(&settings->value38);
            particle->value3C = interpolate(&settings->value3C);
            particle->alpha = particle_settings->color >> 24;
            particle->value44 = interpolate(&settings->value44);

            speed = interpolate(&particle_settings->speed);
            if ((rand() >> 30) == 0) {
                speed = -speed;
            }
            particle->velocity.x = speed * normal.x;
            particle->velocity.y = speed * normal.y;
            particle->velocity.z = speed * normal.z;
            lift = interpolate(&settings->lift);
            particle->velocity.y += lift;
            along = (float)rand() * 4.656612873077393e-10f + 0.0f;
            particle->position.x = origin->x + delta.x * along;
            particle->position.y = origin->y + delta.y * along;
            particle->position.z = origin->z + delta.z * along;
        }
        count -= emitted;
    }
}
