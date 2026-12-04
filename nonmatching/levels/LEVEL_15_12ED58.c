/* USA LEVEL_15.REL:0x12ED58, 1712 bytes.
 * Emit directional particles using the profile color at +0x28.
 * gnu-ee-trial-divpad links 1696 bytes with 401 differing words from +0x0.
 * Recover the live ranges of the six random samples and distinguish the exact square root fallback sites.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Matrix3 Matrix3;

typedef struct {
    float min, max;
} Range;

typedef struct {
    Range size, lifetime, speed, brightness;
    unsigned int pad20;
    unsigned int color_a, color_b;
} Profile;

typedef struct {
    Vec3 start, end;
    Range radius, direction_z;
    const Matrix3 *orientation;
    const Profile *profile;
} Emission;

typedef struct {
    float remaining, inverse_lifetime;
    Vec3 position, velocity;
    unsigned int color;
    float size;
    const Profile *profile;
} Particle;

extern Particle *func_07B5A8(int *allocated, int emitter, int requested);
extern void func_0EA938(Vec3 *out, const Matrix3 *matrix, const Vec3 *v);
extern int rand(void);
extern float fabsf(float x);
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float advance_random(float value)
{
    float q = (float)(int)(value * 7.826379260222893e-6f);

    return fabsf((value - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

void func_12ED58(int emitter, const Emission *params, int requested,
                   float position, float step)
{
    const float random_scale = 4.656612873077393e-10f;
    const Profile *profile = params->profile;
    const Matrix3 *orientation = params->orientation;
    float r0 = params->radius.min;
    float size0 = profile->size.min;
    float life0 = profile->lifetime.min;
    float speed0 = profile->speed.min;
    float bright0 = profile->brightness.min;
    float z0 = params->direction_z.min;
    float dr = (params->radius.max - r0) * random_scale;
    float dsize = (profile->size.max - size0) * random_scale;
    float dlife = (profile->lifetime.max - life0) * random_scale;
    float dspeed = (profile->speed.max - speed0) * random_scale;
    float dbright = (profile->brightness.max - bright0) * random_scale;
    float dz = (params->direction_z.max - z0) * random_scale;
    unsigned int color = profile->color_b;
    float red = (float)(color & 255u);
    float green = (float)((color >> 8) & 255u);
    float blue = (float)((color >> 16) & 255u);
    Vec3 start = params->start;
    Vec3 span;
    Vec3 local, world;
    float random;
    int emitted;
    Particle *particle, *end;

    span.x = params->end.x - start.x;
    span.y = params->end.y - start.y;
    span.z = params->end.z - start.z;
    random = (float)rand();
    do {
        particle = func_07B5A8(&emitted, emitter, requested);
        if (emitted == 0)
            return;
        end = particle + emitted;
        while (particle != end) {
            float radius = r0 + dr * random;
            float size, lifetime, speed, brightness, z, angle, xy;

            random = advance_random(random);
            size = size0 + dsize * random;
            random = advance_random(random);
            lifetime = life0 + dlife * random;
            random = advance_random(random);
            speed = speed0 + dspeed * random;
            random = advance_random(random);
            brightness = bright0 + dbright * random;
            random = advance_random(random);
            z = z0 + dz * random;
            random = advance_random(random);
            angle = random * 2.925836239953128e-9f + -3.141592741012573f;

            local.x = cosf(angle);
            local.y = sqrtf(1.0f - local.x * local.x);
            if (angle < 0.0f)
                local.y = -local.y;
            xy = sqrtf(1.0f - z * z);
            local.x *= xy;
            local.y *= xy;
            local.z = z;
            func_0EA938(&world, orientation, &local);

            particle->size = size;
            particle->profile = profile;
            particle->inverse_lifetime = 1.0f / lifetime;
            particle->position.x = start.x + span.x * position + world.x * radius;
            particle->position.y = start.y + span.y * position + world.y * radius;
            particle->position.z = start.z + span.z * position + world.z * radius;
            particle->velocity.x = world.x * speed;
            particle->velocity.y = world.y * speed;
            particle->velocity.z = world.z * speed;
            particle->remaining = 1.0f - position * particle->inverse_lifetime;
            particle->color = (color & 0xff000000u) |
                              ((unsigned int)(int)(blue * brightness) << 16) |
                              ((unsigned int)(int)(green * brightness) << 8) |
                              (unsigned int)(int)(red * brightness);
            position += step;
            particle++;
        }
        requested -= emitted;
    } while (requested > 0);
}
