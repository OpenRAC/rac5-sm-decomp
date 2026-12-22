/* RAC5 role
 * Symbol: func_0EA298
 * Name: InitConeParticle
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Gives a new particle a random grey colour and a start point
 *   inside a cone: a random radius and a random tilt up to the cone angle,
 *   turned by a random amount around the vertical axis. The offset is added to
 *   the origin, or transformed by a matrix when the record has one. Size,
 *   growth, spin, rotation direction, life time and peak alpha are drawn from
 *   the tuning ranges, and the fade-in and fade-out rates are the peak alpha
 *   divided by random durations.
 * Evidence: func_124248 blends two packed colours and func_128E80 is the
 *   accepted VEC_MulMat4Vec3. Which effect uses the particle is not known from
 *   this function.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0EA298; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0EA298 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Matrix {
    float m[16];
} Matrix;

typedef struct Range {
    float low;
    float high;
} Range;

typedef struct Tuning {
    Range radius_00;
    Range size_08;
    Range growth_10;
    Range spin_18;
    int life_low_20;
    int life_high_24;
    Range fade_28;
    float cone_30;
} Tuning;

typedef struct Fade {
    Vec3 offset_00;
    Tuning *tuning_0C;
    Matrix *transform_10;
    int age_14;
    int life_18;
    float fade_in_1C;
    float fade_out_20;
    unsigned char spin_24;
    char pad_25[3];
    float alpha_28;
    float peak_2C;
} Fade;

typedef struct Particle {
    char pad_00[4];
    unsigned char reversed_04;
    char pad_05;
    unsigned char angle_06;
    char pad_07;
    unsigned int color_08;
    Vec3 origin_0C;
    float size_18;
    unsigned int base_color_1C;
    Vec3 position_20;
    float growth_2C;
    Fade fade_30;
} Particle;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern unsigned int func_124248(unsigned int a, unsigned int b, float blend);
extern void func_128E80(Vec3 *out, Matrix *matrix, Vec3 *in);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ int RandomBelow(int limit)
{
    return limit != 0 ? rand() % limit : 0;
}

static __inline__ int RandomInt(int low, int high)
{
    return low + RandomBelow(high - low);
}

static __inline__ int IsNearZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void func_0EA298(Particle *particle)
{
    Fade *fade = &particle->fade_30;
    Tuning *tuning = fade->tuning_0C;
    float radius;
    float cone;

    particle->base_color_1C = particle->color_08 = func_124248(0xAAAAAA, 0x707070, RandomUnit());
    radius = RandomRange(tuning->radius_00.low, tuning->radius_00.high);
    cone = tuning->cone_30;
    if ((unsigned char)IsNearZero(cone)) {
        if (fade->transform_10 != 0)
            Set(&fade->offset_00, 0.0f, radius, 0.0f);
        else {
            particle->position_20.x = particle->origin_0C.x;
            particle->position_20.y = particle->origin_0C.y + radius;
            particle->position_20.z = particle->origin_0C.z;
        }
    } else {
        float direction[2];
        float angle;

        cone *= RandomUnit();
        angle = RandomUnit();
        angle *= 2.0f;
        angle *= 3.1415927f;
        direction[0] = cosf(angle);
        direction[1] = sinf(angle);
        if (fade->transform_10 != 0) {
            float width;

            fade->offset_00.y = cosf(cone) * radius;
            width = sinf(cone) * radius;
            fade->offset_00.x = width * direction[0];
            fade->offset_00.z = width * direction[1];
        } else {
            float width = sinf(cone) * radius;

            particle->position_20.x = particle->origin_0C.x + direction[0] * width;
            particle->position_20.z = particle->origin_0C.z + direction[1] * width;
            particle->position_20.y = particle->origin_0C.y + cosf(cone) * radius;
        }
    }
    if (fade->transform_10 != 0)
        func_128E80(&particle->position_20, fade->transform_10, &fade->offset_00);
    particle->size_18 = RandomRange(tuning->size_08.low, tuning->size_08.high);
    particle->growth_2C = RandomRange(tuning->growth_10.low, tuning->growth_10.high);
    particle->angle_06 = RandomInt(0, 256);
    fade->spin_24 = (int)(RandomRange(tuning->spin_18.low, tuning->spin_18.high) * 256.0f);
    if (fade->spin_24 == 0)
        fade->spin_24 = 1;
    particle->reversed_04 = rand() & 1;
    if (particle->reversed_04)
        fade->spin_24 = -fade->spin_24;
    fade->life_18 = RandomInt(tuning->life_low_20, tuning->life_high_24);
    fade->age_14 = 0;
    fade->peak_2C = RandomInt(80, 127);
    fade->alpha_28 = 0.0f;
    fade->fade_in_1C = fade->peak_2C / RandomRange(tuning->fade_28.low, tuning->fade_28.high);
    fade->fade_out_20 = -fade->peak_2C / RandomRange(tuning->fade_28.low, tuning->fade_28.high);
}
