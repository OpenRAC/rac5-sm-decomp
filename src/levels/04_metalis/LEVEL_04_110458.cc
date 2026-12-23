/* RAC5 role
 * Symbol: func_110458
 * Name: EmitConeParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Emits the requested number of particles, in as many batches as
 *   the pool grants. Every particle starts at a random place on a disc and
 *   moves away inside a cone that widens with the distance from the middle;
 *   both are placed by the matrix of the source. Size, life, speed, spin and
 *   drag are drawn from the ranges of the style, and the start age grows by a
 *   fixed step from one particle to the next.
 * Evidence: func_09A760 returns room for particles and the granted count,
 *   func_132058 transforms the position and func_131F20 the velocity by the
 *   source matrix. The seed is stepped with the shared random generator
 *   constants 127773, 16807 and 2836. The field names of the particle are
 *   inferred from the way each value is computed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x110458; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x110458 */
extern "C" {
struct Vec3 {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
};

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    float first_min_00;
    float first_max_04;
    float last_min_08;
    float last_max_0C;
    float life_min_10;
    float life_max_14;
    float speed_min_18;
    float speed_max_1C;
    float spin_20;
    unsigned int color_24;
    float drag_min_28;
    float drag_max_2C;
} Style;

typedef struct {
    Matrix matrix_00;
    float radius_40;
    float spread_44;
    float value_48;
    Style *style_4C;
} Source;

typedef struct {
    float age_00;
    float rate_04;
    Vec3 position_08;
    Vec3 velocity_14;
    unsigned int color_20;
    int pad_24;
    float size_28;
    float growth_2C;
    float rotation_cos_30;
    float rotation_sin_34;
    float spin_cos_38;
    float spin_sin_3C;
    float alpha_40;
    float drag_44;
    float value_48;
} Particle;

extern float cosf(float x);
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern Particle *func_09A760(int *got, void *pool, int want);
extern void func_132058(Vec3 *out, const Matrix *matrix, const Vec3 *v);
extern void func_131F20(Vec3 *out, const Matrix *matrix, const Vec3 *v);

void func_110458(void *pool, Source *source, int requested, float start, float step);
}

static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *cosine = c;
    *sine = s;
}

void func_110458(void *pool, Source *source, int requested, float start, float step)
{
    int count;
    float radius = source->radius_40;
    Style *style = source->style_4C;
    float first_min = style->first_min_00;
    float first_step = (style->first_max_04 - first_min) * 4.656612873077393e-10f;
    float last_min = style->last_min_08;
    float last_step = (style->last_max_0C - last_min) * 4.656612873077393e-10f;
    float life_min = style->life_min_10;
    float life_step = (style->life_max_14 - life_min) * 4.656612873077393e-10f;
    float speed_min = style->speed_min_18;
    float speed_step = (style->speed_max_1C - speed_min) * 4.656612873077393e-10f;
    float spin_min = -style->spin_20;
    float spin_step = 2.0f * style->spin_20 * 4.656612873077393e-10f;
    float drag_min = style->drag_min_28;
    float drag_step = (style->drag_max_2C - drag_min) * 4.656612873077393e-10f;
    unsigned int color = style->color_24 & 0xFFFFFF;
    float alpha = (float)((style->color_24 >> 24) & 0xFF) + 0.9f;
    float spread = source->spread_44;
    float value = source->value_48;
    float time = start;
    float seed = (float)rand();

    while (requested > 0) {
        Particle *first_particle = func_09A760(&count, pool, requested);
        Particle *particle;
        Particle *end;

        if (count == 0)
            break;
        end = first_particle + count;
        for (particle = first_particle; particle != end; particle++) {
            float seed_unit = NextSeed(seed);
            float seed_first = NextSeed(seed_unit);
            float seed_last = NextSeed(seed_first);
            float seed_life = NextSeed(seed_last);
            float seed_speed = NextSeed(seed_life);
            float seed_angle = NextSeed(seed_speed);
            float seed_spin = NextSeed(seed_angle);
            float seed_rotation = NextSeed(seed_spin);
            float unit = seed_unit * 4.656612873077393e-10f;
            float offset = 0.0f + radius * unit;
            float first = first_min + first_step * seed_first;
            float last = last_min + last_step * seed_last;
            float life = life_min + life_step * seed_life;
            float speed = speed_min + speed_step * seed_speed;
            float angle = seed_angle * 2.925836239953128e-09f + -3.1415927410125732f;
            float spin = spin_min + spin_step * seed_spin;
            float rotation = seed_rotation * 2.925836239953128e-09f + -3.1415927410125732f;
            float drag;
            float rate;
            float cosine;
            float sine;
            float up;
            float side;

            seed = NextSeed(seed_rotation);
            drag = drag_min + drag_step * seed;
            SinCos(&sine, &cosine, angle);
            SinCos(&side, &up, unit * spread);
            rate = 1.0f / life;

            float radial = side * speed;
            Vec3 velocity;
            Vec3 direction = { { { cosine * radial, sine * radial, up * speed } } };
            velocity = direction;

            Vec3 position;
            Vec3 place = { { { cosine * offset, sine * offset, 0.0f } } };
            position = place;

            SinCos(&particle->rotation_sin_34, &particle->rotation_cos_30, rotation);
            SinCos(&particle->spin_sin_3C, &particle->spin_cos_38, spin);
            func_132058(&particle->position_08, &source->matrix_00, &position);
            func_131F20(&particle->velocity_14, &source->matrix_00, &velocity);
            particle->age_00 = 1.0f - time * rate;
            particle->rate_04 = rate;
            particle->color_20 = color;
            particle->size_28 = last;
            particle->growth_2C = first - last;
            particle->alpha_40 = alpha;
            particle->drag_44 = drag;
            particle->value_48 = value;
            time += step;
        }
        requested -= count;
    }
}
