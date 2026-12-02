/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x1A4660. 1396 of 1448 bytes, first differing word at +0x4. Reopen when the two angle clamps and matrix translation stores can be compared independently. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct Matrix { float e[16]; } Matrix;
typedef struct Obj Obj;

typedef struct {
    char pad00[4];
    Obj *target;
    int turn_index;
    Vec3 direction;
    char pad18[8];
    signed char turn_sign;
    char pad21[3];
    float pitch;
    float yaw;
    float lifetime;
} State;

struct Obj {
    float basis[12];
    Vec4 pos;
    char pad40[0x18];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float remaining;
};

extern Vec3 D_002261D8;
extern float D_002261E8[];
extern int rand(void);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern void func_0807B0(Obj *target, Vec3 *out, int a2, int a3);
extern void func_126420(Obj *out, float yaw, float pitch);
extern void func_123F10(Matrix *out, float angle);
extern void func_125128(Obj *out, Matrix *a, Obj *b);
extern void func_125D40(Vec3 *out, Obj *matrix, Vec3 *v);

static __inline__ float Wrap(float angle)
{
    if (3.1415927f < angle)
        angle -= 6.2831855f;
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ float Clamp(float value, float limit)
{
    if (value < -limit)
        return -limit;
    if (limit < value)
        return limit;
    return value;
}

void func_1A4660(Obj *object)
{
    Vec4 saved_position = object->pos;
    State *state = object->state;
    Vec3 axis;
    float length;

    if (state->target != 0) {
        if (state->target->flags & 6u)
            state->target = 0;
        if (state->target != 0) {
            Vec3 offset;
            float yaw;
            func_0807B0(state->target, &offset, 0, 0);
            offset.x -= object->pos.xyz.x;
            offset.y -= object->pos.xyz.y;
            offset.z -= object->pos.xyz.z;
            yaw = Wrap(atan2f(offset.x, offset.z) - state->yaw);
            if (1.5707964f < yaw || yaw < -1.5707964f) {
                state->target = 0;
            } else {
                const Vec4 identity_translation = {{0.0f, 0.0f, 0.0f}, 1.0f};
                float limit = D_002261E8[state->turn_index];
                float pitch;

                state->yaw = Wrap(state->yaw + Clamp(yaw, limit));
                pitch = atan2f(-offset.y, sqrtf(offset.x * offset.x + offset.z * offset.z));
                pitch = Wrap(pitch - state->pitch);
                state->pitch = Wrap(state->pitch + Clamp(pitch, limit * 0.0f));
                func_126420(object, state->yaw, state->pitch);
                object->pos = identity_translation;
                object->pos = saved_position;
            }
        }
    }
    axis = D_002261D8;
    if (state->target == 0 && state->lifetime * 0.1f < object->remaining) {
        Matrix rotation;
        float fraction = (state->lifetime - object->remaining) / state->lifetime;
        float angle = ((float)rand() * 4.656613e-10f + 0.0f) * fraction * state->turn_sign;

        func_123F10(&rotation, angle);
        func_125128(object, &rotation, object);
        axis.x = 0.0f;
        axis.y = 0.1f;
        axis.z = 0.9f;
    }
    func_125D40(&state->direction, object, &axis);
    length = state->direction.x * state->direction.x
           + state->direction.y * state->direction.y
           + state->direction.z * state->direction.z;
    if (!(length < 2.3841858e-7f)) {
        float inv = 1.0f / sqrtf(length);
        state->direction.x *= inv;
        state->direction.y *= inv;
        state->direction.z *= inv;
    }
}
