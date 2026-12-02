/* USA LEVEL_01.REL, pinned / gnu-ee-trial, -O2 -G0.
 * 988/1036 linked bytes, 254 differing words, first difference +0xC.
 * Reopening condition: Test the shared final cross-product component after the two axis choices and review the split caller prototype.
 */

/* Initialize the oriented effect record and its randomized direction.
 * The position flag controls whether the position pointer is retained. */
typedef struct EffectVector {
    float x;
    float y;
    float z;
} EffectVector;

typedef struct EffectAxis {
    float x;
    float y;
    float z;
    float w;
} EffectAxis;

typedef struct EffectState {
    float strength;
    unsigned int counter;
    float rise;
    float travel;
    const EffectVector *position;
    float initial_strength;
    short phase;
} EffectState;

typedef struct OrientedEffect {
    EffectAxis right;
    EffectAxis forward;
    EffectAxis up;
    EffectAxis position;
    char pad_40[5];
    unsigned char phase;
    char pad_46[0xE];
    EffectState *state;
} OrientedEffect;

extern const EffectVector D_00217E88;
extern const EffectVector D_00217E98;
extern int rand(void);
extern float sinf(float value);
extern float cosf(float value);
extern float sqrtf(float value);

static __inline__ void perpendicular(EffectAxis *out, const EffectAxis *direction,
                                     const EffectVector *axis)
{
    out->x = direction->y * axis->z - direction->z * axis->y;
    out->y = direction->z * axis->x - direction->x * axis->z;
    out->z = direction->x * axis->y - direction->y * axis->x;
}

void func_1B29A8(OrientedEffect *effect, const EffectVector *position,
                 const EffectVector *direction, int keep_position, float strength,
                 float speed, float min_pitch, float max_pitch)
{
    float length_squared;
    float yaw;
    float sine, cosine;
    float pitch;
    EffectVector right, up;
    EffectState *state;
    const float random_scale = 1.0f / 2147483648.0f;

    effect->phase = 0;
    effect->position.w = 1.0f;
    effect->right.w = 0.0f;
    effect->forward.w = 0.0f;
    effect->up.w = 0.0f;
    effect->forward.x = direction->x;
    effect->forward.y = direction->y;
    effect->forward.z = direction->z;

    if (direction->z < 0.8f)
        perpendicular(&effect->right, &effect->forward, &D_00217E98);
    else
        perpendicular(&effect->right, &effect->forward, &D_00217E88);

    length_squared = effect->right.x * effect->right.x + effect->right.y * effect->right.y +
                     effect->right.z * effect->right.z;
    if (!(length_squared < 2.3841858e-7f)) {
        float scale = 1.0f / sqrtf(length_squared);

        effect->right.x *= scale;
        effect->right.z *= scale;
        effect->right.y *= scale;
    }

    effect->up.x = effect->right.y * effect->forward.z - effect->right.z * effect->forward.y;
    effect->up.y = effect->right.z * effect->forward.x - effect->right.x * effect->forward.z;
    effect->up.z = effect->right.x * effect->forward.y - effect->right.y * effect->forward.x;
    effect->position.x = position->x;
    effect->position.y = position->y;
    effect->position.z = position->z;

    yaw = (float)rand() * random_scale;
    yaw = (yaw + yaw) * 3.1415927f;
    cosine = cosf(yaw);
    sine = sinf(yaw);
    up.x = sine * effect->up.x + effect->right.x * cosine;
    up.y = sine * effect->up.y + effect->right.y * cosine;
    up.z = sine * effect->up.z + effect->right.z * cosine;
    right.x = -cosine * effect->up.x + effect->right.x * sine;
    right.y = -cosine * effect->up.y + effect->right.y * sine;
    right.z = -cosine * effect->up.z + effect->right.z * sine;
    effect->right.x = right.x;
    effect->up.x = up.x;
    effect->right.y = right.y;
    effect->right.z = right.z;
    effect->up.y = up.y;
    effect->up.z = up.z;

    state = effect->state;
    pitch = min_pitch + (max_pitch - min_pitch) * ((float)rand() * random_scale);
    state->rise = sinf(pitch) * speed;
    speed *= cosf(pitch);
    state->strength = strength;
    state->initial_strength = strength;
    state->counter = 0;
    state->travel = speed;
    state->phase = rand() % 2048;
    if (keep_position)
        state->position = position;
    else
        state->position = 0;
}
