/* USA LEVEL_01.REL:0x15FB48. Spawn a preset sequence of projectile effects.
 * GNU EE division padding with the r5900-mfc1 assembler at -O2 -G0
 * links 872 of 868 bytes, differing in 185 words from +0x68. Retry with the initial
 * vector-address and preset-end lifetimes recovered, then verify both named
 * imports and the two placement-local data tables.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis;
    float w;
} MatrixRow;

typedef struct {
    MatrixRow rows[4];
} Mat4;

typedef struct {
    int count;
    int effects[4];
} EffectPreset;

typedef struct ProjectileLink ProjectileLink;

typedef struct {
    char prefix[0x1C];
    ProjectileLink *link;
    char other[0x1204 - 0x20];
    unsigned int direction_index;
} EffectState;

typedef struct {
    float x, z;
} DirectionSigns;

extern const EffectPreset D_0021F798[];
extern EffectState D_00393C08;
extern const DirectionSigns D_0021F828[4];

extern int rand(void);
extern float fabsf(float value);
extern float sqrtf(float value);

extern void func_125D40(Vec3 *out, const Mat4 *matrix, const Vec3 *direction);
extern void func_125E78(Vec3 *out, const Mat4 *matrix, const Vec3 *point);
extern void func_1270A0(Vec3 *right, Vec3 *up, Vec3 *forward,
                        const Vec3 *reference_up, const Vec3 *fallback);
extern void func_036AF8(EffectState *state, int effect, Vec3 *position,
                        Vec3 *velocity, Vec3 *right, Vec3 *up,
                        Vec3 *forward, unsigned int flags, float scale);

static __inline__ float NextRandom(float value)
{
    float quotient = (float)(int)(value * 7.826379260222893e-6f);

    return fabsf((value - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_15FB48(const Mat4 *matrix, int preset_index, unsigned int flags)
{
    const EffectPreset *preset = &D_0021F798[preset_index];
    const int *effect = preset->effects;
    float random = (float)rand();
    float next;
    const int *end = effect + preset->count;
    EffectState *state = &D_00393C08;
    const DirectionSigns *signs = D_0021F828;
    Vec3 local_velocity;
    Vec3 velocity;
    Vec3 local_point;
    Vec3 position;
    Vec3 direction;
    struct {
        Vec3 right;
        Vec3 up;
        Vec3 forward;
    } basis;

    /* The first emission starts at rand(), and later ones advance the seed. */
    goto emit;
    do {
        float second;
        const DirectionSigns *sign;
        int id;

        random = NextRandom(next);
    emit:
        second = NextRandom(random);
        sign = &signs[state->direction_index & 3u];
        id = *effect;

        state->direction_index++;
        local_velocity.x = (random * 1.8626454545422888e-11f + 0.016666667f) * sign->x;
        local_velocity.y = second * 4.6566129424663316e-11f + 0.06666667f;
        next = NextRandom(second);
        local_velocity.z = (next * 1.8626454545422888e-11f + 0.016666667f) * sign->z;
        func_125D40(&velocity, matrix, &local_velocity);

        local_point.x = local_velocity.x * 15.0f;
        local_point.y = 1.0f;
        local_point.z = local_velocity.z * 15.0f;
        func_125E78(&position, matrix, &local_point);

        {
            float inverse_length = 1.0f / sqrtf(velocity.x * velocity.x +
                                                velocity.y * velocity.y +
                                                velocity.z * velocity.z);
            direction.x = inverse_length * velocity.x;
            direction.y = inverse_length * velocity.y;
            direction.z = inverse_length * velocity.z;
        }

        effect++;
        func_1270A0(&basis.right, &basis.up, &direction, &matrix->rows[1].axis,
                    &matrix->rows[0].axis);
        basis.forward = direction;
        func_036AF8(state, id, &position, &velocity, &basis.right, &basis.up, &basis.forward, flags, 1.0f);
    } while (effect != end);
}
