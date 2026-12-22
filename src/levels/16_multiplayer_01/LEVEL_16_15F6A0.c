/* RAC5 role
 * Symbol: func_15F6A0
 * Name: InitSmokeRingParticles
 * Kind: descriptive
 * Subsystem: Moby / MushroomCloud
 * Confidence: medium
 * Behavior: Fills every particle record from start to end. Each gets two
 *   colors blended at random between two tuning colors, with one of two tuning
 *   pairs selected by the last argument, a random life span and a place on a
 *   circle of the tuned radius around the emitter. It moves only upward, at a
 *   random speed, gets a random rotation stored as sine and cosine, and the
 *   fade rate comes from the tuned fade time.
 * Evidence: The body has the same record layout, random helpers and color
 *   selection as the neighbor LEVEL_03:1A8498, which fills the smoke of the
 *   mushroom cloud. func_101378 blends two packed four-channel colors. The
 *   caller was not checked, so the use as a ring of smoke is inferred from the
 *   fixed radius.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x15F6A0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x15F6A0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    char pad_00[0x18];
    int late_first_18;
    int late_first_1C;
    int late_second_20;
    int late_second_24;
    char pad_28[0x10];
    float radius_38;
    char pad_3C[4];
    float life_min_40;
    float life_max_44;
    int first_48;
    int first_4C;
    int second_50;
    int second_54;
    char pad_58[4];
    float speed_min_5C;
    float speed_max_60;
    char pad_64[4];
    float fade_68;
} Tuning;

typedef struct {
    Vec3 position_00;
    char pad_0C[0x18 - 0xC];
    Tuning *tuning_18;
} Emitter;

typedef struct {
    Vec3 position_00;
    Vec3 velocity_0C;
    float alpha_18;
    float rate_1C;
    float rate_20;
    float scale_24;
    int first_28;
    int second_2C;
    float sine_30;
    float cosine_34;
    int value_38;
    float life_3C;
    int state_40;
    Emitter *emitter_44;
} Smoke;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int func_101378(float blend, int a, int b);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomBlend(void)
{
    return rand() * 4.6566123e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec2 *in, float scale)
{
    out->x += in->x * scale;
    out->z += in->z * scale;
}

static __inline__ float SineFromCosine(float value)
{
    float square = 1.0f - value * value;

    return sqrtf(square);
}

void func_15F6A0(Emitter *emitter, Smoke *start, Smoke *end, int late)
{
    Tuning *tuning = emitter->tuning_18;
    Smoke *smoke;

    for (smoke = start; smoke != end; smoke++) {
        Vec2 direction;
        float angle;
        float turn;
        float cosine;
        float sine;
        float rate;
        float zero;

        smoke->value_38 = 0;
        smoke->state_40 = 1;
        if (late) {
            smoke->first_28 = func_101378(RandomBlend(), tuning->late_first_18, tuning->late_first_1C);
            smoke->second_2C = func_101378(RandomBlend(), tuning->late_second_20, tuning->late_second_24);
        } else {
            smoke->first_28 = func_101378(RandomBlend(), tuning->first_48, tuning->first_4C);
            smoke->second_2C = func_101378(RandomBlend(), tuning->second_50, tuning->second_54);
        }
        zero = 0.0f;
        smoke->life_3C = RandomRange(tuning->life_min_40, tuning->life_max_44);
        Copy(&smoke->position_00, &emitter->position_00);
        angle = RandomUnit();
        angle *= 2.0f;
        angle *= 3.1415927f;
        direction.x = cosf(angle);
        direction.z = sinf(angle);
        AddScaled(&smoke->position_00, &direction, tuning->radius_38);
        smoke->velocity_0C.y = RandomRange(tuning->speed_min_5C, tuning->speed_max_60);
        smoke->velocity_0C.z = zero;
        smoke->velocity_0C.x = zero;
        smoke->alpha_18 = 1.0f;
        rate = 1.0f / tuning->fade_68;
        smoke->scale_24 = 1.0f;
        smoke->emitter_44 = emitter;
        smoke->rate_1C = rate;
        smoke->rate_20 = rate;
        turn = RandomRange(-3.1415927f, 3.1415927f);
        cosine = cosf(turn);
        sine = SineFromCosine(cosine);
        if (turn < zero)
            sine = -sine;
        smoke->sine_30 = sine;
        smoke->cosine_34 = cosine;
    }
}
