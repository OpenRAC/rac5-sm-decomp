/* USA LEVEL_01.REL:1D02E0. Retained C reconstruction.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * 1168 of 1168 bytes, 273 differing words. First byte at +0x0.
 * Reopen when the caller's hit-record overlay and sound configuration structure
 * are consolidated and can drive the original frame and spilling schedule.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct {
    Vec4 velocity;
    Vec4 spin;
} Motion;
typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Particle;
typedef struct {
    char pad_00[0x0c];
    float rebound;
    float drag;
    void *sound;
} ContactSettings;
typedef struct PositionalSound PositionalSound;

extern unsigned int D_001F3FB8;
extern float sqrtf(float value);
extern int rand(void);
extern int SND_PlayPositionalSound(void *sound, const Vec3 *pos, float pitch,
                                   PositionalSound **out, unsigned int id)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

int func_1D02E0(Particle *object, Motion *motion, const ContactSettings *settings,
                const Vec4 *hit, Vec4 *resolved, const Vec3 *normal)
{
    Vec4 *velocity = &motion->velocity;
    float penetration = -(normal->x * velocity->x + normal->y * velocity->y
                          + normal->z * velocity->z);
    float drag;
    float speed;
    float axis_length;
    Vec3 axis;

    if (penetration < 0.0f)
        return 0;

    if (settings->sound != 0)
        SND_PlayPositionalSound(settings->sound, &object->position, 0.0f, 0, D_001F3FB8);

    if (0.7f <= normal->y && velocity->y < 0.0f && -0.040000003f <= velocity->y
        && velocity->x * velocity->x + velocity->z * velocity->z < 1.0f)
        return 1;

    velocity->x += normal->x * penetration;
    velocity->y += normal->y * penetration;
    velocity->z += normal->z * penetration;
    drag = settings->drag;
    velocity->x *= drag;
    velocity->y *= drag;
    velocity->z *= drag;

    speed = sqrtf(velocity->x * velocity->x + velocity->y * velocity->y
                  + velocity->z * velocity->z);
    axis.x = normal->y * velocity->z - normal->z * velocity->y;
    axis.y = normal->z * velocity->x - normal->x * velocity->z;
    axis.z = normal->x * velocity->y - normal->y * velocity->x;
    axis_length = axis.x * axis.x + axis.y * axis.y + axis.z * axis.z;
    if (9.9999994e-11f < axis_length) {
        float inverse = 1.0f / sqrtf(axis_length);
        float mix, deflection, keep;

        axis.x *= inverse;
        axis.y *= inverse;
        axis.z *= inverse;
        mix = (float)rand() * 0x1p-31f * 1.6f - 0.8f;
        deflection = speed * mix;
        keep = 1.0f - __builtin_fabsf(mix);
        velocity->x = velocity->x * keep + axis.x * deflection;
        velocity->z = velocity->z * keep + axis.z * deflection;
        velocity->y = velocity->y * keep + axis.y * deflection;

        if (speed <= 0.01f || 0.62831855f <= __builtin_fabsf(motion->spin.w))
            motion->spin.w *= 0.3f;
        else
            motion->spin.w *= (float)rand() * 0x1p-31f * 1.4000001f + 0.3f;
        if ((float)rand() * 0x1p-31f < 0.3f)
            motion->spin.w = -motion->spin.w;

        motion->spin.x = axis.x;
        motion->spin.y = axis.y;
        motion->spin.z = axis.z;
    } else {
        motion->spin.w = 0.0f;
    }

    penetration *= settings->rebound;
    velocity->x += normal->x * penetration;
    velocity->y += normal->y * penetration;
    velocity->z += normal->z * penetration;
    return 0;
}
