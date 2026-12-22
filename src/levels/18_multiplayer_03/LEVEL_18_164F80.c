/* RAC5 role
 * Symbol: func_164F80
 * Name: InitSmokeParticles
 * Kind: descriptive
 * Subsystem: Moby / MushroomCloud
 * Confidence: high
 * Behavior: Fills every particle record from start to end. Each gets two
 *   colours blended at random between two tuning colours, with one of two
 *   tuning pairs selected by the last argument, a random life span, and the
 *   emitter's position moved by a random distance in a random horizontal
 *   direction. The velocity is cleared, a random rotation is stored as sine
 *   and cosine, and the fade rates come from the tuned hold and fade times.
 * Evidence: LEVEL_03:0x1A8250, which UpdateMushroomCloud calls, calls this
 *   function for each block of records. func_0FFBB0 blends two packed
 *   four-channel colours. The result of one rand call is unused, as in the
 *   original.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x164F80; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x164F80 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Tuning {
    char pad_00[0x10];
    float life_min_10;
    float life_max_14;
    int late_first_18;
    int late_first_1C;
    int late_second_20;
    int late_second_24;
    char pad_28[4];
    float radius_2C;
    float fade_30;
    char pad_34[0x48 - 0x34];
    int first_48;
    int first_4C;
    int second_50;
    int second_54;
    char pad_58[0x94 - 0x58];
    float hold_94;
} Tuning;

typedef struct Emitter {
    Vec3 position_00;
    char pad_0C[0x18 - 0xC];
    Tuning *tuning_18;
    char pad_1C[4];
    float value_20;
} Emitter;

typedef struct Smoke {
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
    float value_38;
    float life_3C;
    int state_40;
    Emitter *emitter_44;
} Smoke;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern int func_0FFBB0(float blend, int a, int b);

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

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->z = z;
    v->y = y;
}

static __inline__ float SineFromCosine(float value)
{
    float square = 1.0f - value * value;

    return sqrtf(square);
}

void func_164F80(Emitter *emitter, Smoke *start, Smoke *end, long late)
{
    Tuning *tuning = emitter->tuning_18;
    Smoke *smoke;

    for (smoke = start; smoke != end; smoke++) {
        float angle;
        float turn;
        float distance;
        float cosine;
        float sine;
        float rate;
        float zero;

        smoke->state_40 = 0;
        smoke->value_38 = emitter->value_20;
        if (late) {
            smoke->first_28 = func_0FFBB0(RandomBlend(), tuning->late_first_18, tuning->late_first_1C);
            smoke->second_2C = func_0FFBB0(RandomBlend(), tuning->late_second_20, tuning->late_second_24);
        } else {
            smoke->first_28 = func_0FFBB0(RandomBlend(), tuning->first_48, tuning->first_4C);
            smoke->second_2C = func_0FFBB0(RandomBlend(), tuning->second_50, tuning->second_54);
        }
        zero = 0.0f;
        smoke->life_3C = RandomRange(tuning->life_min_10, tuning->life_max_14);
        Copy(&smoke->position_00, &emitter->position_00);
        angle = RandomUnit();
        angle *= 2.0f;
        angle *= 3.1415927f;
        smoke->velocity_0C.x = cosf(angle);
        smoke->velocity_0C.z = sinf(angle);
        smoke->velocity_0C.y = zero;
        distance = tuning->radius_2C;
        distance *= RandomUnit();
        smoke->position_00.x += smoke->velocity_0C.x * distance;
        smoke->position_00.z += smoke->velocity_0C.z * distance;
        rand();
        Set(&smoke->velocity_0C, zero, zero, zero);
        turn = RandomRange(-3.1415927f, 3.1415927f);
        cosine = cosf(turn);
        sine = SineFromCosine(cosine);
        if (turn < zero)
            sine = -sine;
        smoke->sine_30 = sine;
        smoke->cosine_34 = cosine;
        smoke->alpha_18 = 1.0f;
        rate = tuning->hold_94 + tuning->fade_30;
        smoke->scale_24 = 1.0f;
        smoke->emitter_44 = emitter;
        rate = 1.0f / rate;
        smoke->rate_1C = rate;
        smoke->rate_20 = rate / 0.4f;
    }
}
