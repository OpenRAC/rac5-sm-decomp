/* RAC5 role
 * Symbol: func_1636F0
 * Name: UpdateMushroomCloud
 * Kind: descriptive
 * Subsystem: Moby / MushroomCloud
 * Confidence: high
 * Behavior: While the smoke counter is not negative it calls func_164D38
 *   with two tuning values and counts down. Every frame the piece rises by the
 *   tuned step, lowers one byte value, and is scaled by one plus the tuned
 *   growth. When the piece's timer has run out its alpha is reduced, not below
 *   zero, and the packed colour is rebuilt from the alpha with a fixed second
 *   component of 204. If nothing marked the cloud as kept during the frame it
 *   is retired through func_06F008, and the mark is cleared.
 * Evidence: The class callback table names this function as
 *   MushroomCloud::update, func_1029C0 multiplies the object's matrix by the
 *   3x3 scale matrix and func_1981B8 converts a float to an unsigned integer.
 *   What the byte at 0x79 controls is still unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1636F0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1636F0 */
typedef struct Matrix3 {
    float m[9];
} Matrix3;

typedef struct Tuning {
    char pad_00[0x34];
    int texture_34;
    char pad_38[0x6C - 0x38];
    int count_6C;
    char pad_70[0x7C - 0x70];
    float rise_7C;
    float growth_80;
    char pad_84[4];
    unsigned char dim_88;
    char pad_89[0x90 - 0x89];
    float fade_90;
} Tuning;

typedef struct Cloud {
    char pad_00[0x10];
    float height_10;
    char pad_14[4];
    Tuning *tuning_18;
    float smoke_1C;
    char pad_20[4];
    float alpha_24;
    unsigned char kept_28;
} Cloud;

typedef struct Object {
    char pad_00[0x34];
    float height_34;
    char pad_38[0x58 - 0x38];
    Cloud *cloud_58;
    char pad_5C[0x68 - 0x5C];
    unsigned int color_68;
    char pad_6C[4];
    float timer_70;
    char pad_74[0x79 - 0x74];
    unsigned char value_79;
} Object;

extern void func_164D38(Cloud *cloud, int texture, int count);
extern void func_1029C0(Object *out, Object *left, Matrix3 *right);
extern int func_1981B8(float value);
extern void func_06F008(Object *object, int notify);

static __inline__ Matrix3 GrowthMatrix(Tuning *tuning)
{
    Matrix3 scale = { 0 };

    scale.m[0] = tuning->growth_80 + 1.0f;
    scale.m[4] = tuning->growth_80 + 1.0f;
    scale.m[8] = tuning->growth_80 + 1.0f;
    return scale;
}

static __inline__ float *Max(float *a, float *b)
{
    return *a < *b ? b : a;
}

static __inline__ void Rise(Object *object, Cloud *cloud)
{
    cloud->height_10 += cloud->tuning_18->rise_7C;
    object->height_34 += cloud->tuning_18->rise_7C;
}

static __inline__ unsigned int FadeColor(float alpha)
{
    unsigned int color = func_1981B8(alpha * 255.0f + 0.0f) << 24;

    color |= func_1981B8(alpha * 0.0f + 0.0f) << 16;
    color |= func_1981B8(alpha * 0.0f + 204.0f) << 8;
    color |= func_1981B8(alpha * 0.0f + 0.0f);
    return color;
}

static __inline__ void LowerToZero(float *value, float step)
{
    float zero;

    *value -= step;
    zero = 0.0f;
    *value = *Max(value, &zero);
}

void func_1636F0(Object *object)
{
    Cloud *cloud = object->cloud_58;
    Tuning *tuning = cloud->tuning_18;
    Matrix3 scale;
    unsigned char value;

    if (cloud->smoke_1C >= 0.0f) {
        func_164D38(cloud, tuning->texture_34, tuning->count_6C);
        cloud->smoke_1C -= 1.0f;
    }
    Rise(object, cloud);
    value = object->value_79 - 1;
    value -= tuning->dim_88;
    object->value_79 = value;
    scale = GrowthMatrix(tuning);
    func_1029C0(object, object, &scale);
    object->timer_70 -= 1.0f;
    if (object->timer_70 <= 0.0f)
        LowerToZero(&cloud->alpha_24, tuning->fade_90);
    object->color_68 = FadeColor(cloud->alpha_24);
    if (cloud->kept_28 == 0)
        func_06F008(object, 1);
    cloud->kept_28 = 0;
}
