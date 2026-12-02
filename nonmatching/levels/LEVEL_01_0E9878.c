/* USA LEVEL_01.REL, 0x0E9878. Choose a particle's initial color, offsets,
 * lifetime and fade rates. */
typedef struct {
    float x, y, z;
} ParticlePoint;

typedef struct {
    float matrix[16];
} ParticleMatrix;

typedef struct {
    float lower, upper;
} FloatRange;

typedef struct {
    FloatRange radius;
    FloatRange size;
    FloatRange growth;
    FloatRange spin;
    int first_lifetime;
    int last_lifetime;
    FloatRange fade_time;
    float cone;
} ParticleSettings;

typedef struct {
    ParticlePoint offset;
    const ParticleSettings *settings;
    ParticleMatrix *transform;
    int age;
    int lifetime;
    float fade_in;
    float fade_out;
    unsigned char spin;
    unsigned char follow;
    unsigned char reserved_26[2];
    float opacity;
    float peak_opacity;
} ParticleFade;

typedef struct {
    unsigned char reserved_00[4];
    unsigned char reverse_rotation;
    unsigned char reserved_05;
    unsigned char angle;
    unsigned char reserved_07;
    unsigned int color;
    ParticlePoint origin;
    float size;
    unsigned int base_color;
    ParticlePoint position;
    float growth;
    ParticleFade fade;
} Particle;

extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern unsigned int func_120FB8(unsigned int, unsigned int, float);
extern void func_125E78(
    ParticlePoint *, ParticleMatrix *, ParticlePoint *);

static __inline__ float random_fraction(void)
{
    return (float)rand() * 0.0000000004656612873077392578125f;
}

static __inline__ float sample_range(const FloatRange *range)
{
    float lower = range->lower;
    float length = range->upper - lower;

    return lower + length * random_fraction();
}

void func_0E9878(Particle *particle)
{
    ParticleFade *fade = &particle->fade;
    const ParticleSettings *settings = fade->settings;
    float radius, cone;
    unsigned char flat;
    int first, span;

    particle->base_color = func_120FB8(0xAAAAAA, 0x707070, random_fraction());
    particle->color = particle->base_color;
    radius = sample_range(&settings->radius);
    cone = settings->cone;
    flat = __builtin_fabsf(cone) <= 0.00001f;
    if (flat) {
        if (fade->transform) {
            fade->offset.x = 0.0f;
            fade->offset.y = radius;
            fade->offset.z = 0.0f;
        } else {
            particle->position.x = particle->origin.x;
            particle->position.z = particle->origin.z;
            particle->position.y = particle->origin.y + radius;
        }
    } else {
        float angle, cos_angle, sin_angle;
        float horizontal;

        cone *= random_fraction();
        angle = 2.0f * random_fraction() * 3.1415927410125732421875f;
        cos_angle = cosf(angle);
        sin_angle = sinf(angle);

        if (fade->transform) {
            fade->offset.y = cosf(cone) * radius;
            horizontal = sinf(cone) * radius;
            fade->offset.x = horizontal * cos_angle;
            fade->offset.z = horizontal * sin_angle;
        } else {
            horizontal = sinf(cone) * radius;
            particle->position.z = particle->origin.z + horizontal * sin_angle;
            particle->position.x = particle->origin.x + horizontal * cos_angle;
            particle->position.y = particle->origin.y + cosf(cone) * radius;
        }
    }

    if (fade->transform)
        func_125E78(
            &particle->position, fade->transform, &fade->offset);

    particle->size = sample_range(&settings->size);
    particle->growth = sample_range(&settings->growth);
    particle->angle = rand() % 256;
    fade->spin = (int)(sample_range(&settings->spin) * 256.0f);
    if (!fade->spin)
        fade->spin = 1;
    particle->reverse_rotation = rand() & 1;
    if (particle->reverse_rotation)
        fade->spin = -fade->spin;

    first = settings->first_lifetime;
    span = settings->last_lifetime - first;
    if (span != 0)
        first += rand() % span;
    fade->age = 0;
    fade->lifetime = first;
    fade->peak_opacity = (float)(rand() % 47 + 80);
    fade->opacity = 0.0f;
    {
        float duration = sample_range(&settings->fade_time);

        fade->fade_in = fade->peak_opacity / duration;
    }
    {
        float duration = sample_range(&settings->fade_time);

        fade->fade_out = -fade->peak_opacity / duration;
    }
}

/* Local linked comparison at LEVEL_01: 980 of 1000 bytes, 216 differing words, first at +0x0.
 * Recover how the original groups random samples and float temporaries.
 */
