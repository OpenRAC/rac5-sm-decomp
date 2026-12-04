/* USA LEVEL_01.REL:1CFF28. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 936 of 948 bytes, 173 differing words. First byte at +0x8.
 * Reopen when particle state and settings fields are reconciled with the
 * callers, then the lifetime-limit and return branches can be matched against
 * both shapes.
 */

typedef struct { float x, y, z, w; } Vector;
typedef struct { float m[9]; } Matrix3;

typedef struct {
    Vector motion;
    Vector rotation;
    signed char collision_delay;
} ParticleState;

typedef struct {
    float radius;
    float fade_time;
    float gravity;
} ParticleSettings;

typedef struct {
    Vector axis[3];
    Vector position;
    char pad_40[5];
    unsigned char hit;
    char pad_46[0x1e];
    unsigned int flags;
    unsigned int color;
    char pad_6c[4];
    float lifetime;
} Particle;

extern void func_07C670(void *object, int release);
extern void func_124090(Matrix3 *out, float *axis, float angle);
extern void func_1259F0(float *, float *, float *);
extern void func_1D0770(Particle *object, ParticleState *state, const ParticleSettings *settings);
extern float sqrtf(float value);

static __inline__ void normalize_axis(Vector *axis)
{
    float squared = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;

    if (!(squared < 2.3841858e-7f)) {
        float inverse = 1.0f / sqrtf(squared);
        axis->x *= inverse;
        axis->y *= inverse;
        axis->z *= inverse;
    }
}

int func_1CFF28(Particle *object, ParticleState *state,
                const ParticleSettings *settings, float scale)
{
    Matrix3 rotation;
    float lifetime;

    lifetime = object->lifetime - state->motion.w;
    object->lifetime = lifetime;
    if (lifetime <= 0.0f || object->position.y < -120.0f) {
        func_07C670(object, 1);
        return 0;
    }

    if (lifetime < settings->fade_time) {
        object->flags |= 0x08000000u;
        object->color = ((unsigned int)(int)(lifetime * 255.0f / settings->fade_time) << 24)
                      | 0x00ffffffu;
    }
    if (object->hit != 0)
        return 1;

    if (0.0001f < __builtin_fabsf(state->rotation.w)) {
        func_124090(&rotation, &state->rotation.x, state->rotation.w);
        func_1259F0(
            &object->axis[0].x, &object->axis[0].x, rotation.m);
    }

    state->motion.y -= settings->gravity;
    object->position.x += state->motion.x;
    object->position.y += state->motion.y;
    object->position.z += state->motion.z;
    if (state->collision_delay <= 0) {
        Vector *x = &object->axis[0];
        Vector *y = &object->axis[1];
        Vector *z = &object->axis[2];

        func_1D0770(object, state, settings);
        state->collision_delay = 2;
        normalize_axis(z);
        normalize_axis(y);
        x->x = y->y * z->z - y->z * z->y;
        x->y = y->z * z->x - y->x * z->z;
        x->z = y->x * z->y - y->y * z->x;
        if (scale != 1.0f) {
            z->x *= scale;
            z->y *= scale;
            z->z *= scale;
            y->x *= scale;
            y->y *= scale;
            y->z *= scale;
            x->x *= scale;
            x->y *= scale;
            x->z *= scale;
        }
    }
    --state->collision_delay;
    return 1;
}
