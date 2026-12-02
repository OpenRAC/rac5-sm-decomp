/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x194F68. 1180 of 1176 bytes, first differing word at +0x28. Reopen after tracing live particle operands across the third random draw and the color conversion. */
typedef struct Target Target;

typedef struct {
    char pad00[0xF8];
    int kind;
} Owner;

typedef struct {
    Owner *owner;
    char pad04[4];
    Target *target;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Obj;

extern void *D_00208798, *D_0020879C;
extern unsigned int D_00224860[2], D_00224868[2];
extern void func_0807B0(Target *target, float *out, int a2, int a3);
extern int func_024EA0(int kind, int id);
extern void func_1D4320(void *group, float *pos, float *direction,
                        float x0, float x1, float x2, float x3,
                        int color, float x4, float x5);
extern float cosf(float angle);
extern float sqrtf(float x);
extern int rand(void);

static __inline__ unsigned int Blend(unsigned int a, unsigned int b,
                                     float a_weight, float b_weight)
{
    return (unsigned int)(int)((float)a * a_weight + (float)b * b_weight);
}

void func_194F68(Obj *object)
{
    State *state = object->state;
    Target *target = state->target;
    float pos[3];
    float direction[3];
    float angle, cosine, sine, radius, duration, mix, inv;
    unsigned int a, b, color;
    void *group;
    int index;

    if (target == 0)
        return;
    func_0807B0(target, pos, 0, 0);
    direction[2] = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = sqrtf(1.0f - direction[2] * direction[2]);
    direction[1] = sine * radius;
    direction[0] = cosine * radius;

    duration = (float)rand() * 4.656613e-10f * 0.080000006f + 0.07f;
    index = func_024EA0(13, state->owner->kind);
    mix = (float)rand() * 4.6566123179658803e-10f;
    inv = 1.0f - mix;
    a = D_00224860[index];
    b = D_00224868[index];
    color = Blend(a & 255u, b & 255u, inv, mix)
          | Blend((a >> 8) & 255u, (b >> 8) & 255u, inv, mix) << 8
          | Blend((a >> 16) & 255u, (b >> 16) & 255u, inv, mix) << 16
          | Blend(a >> 24, b >> 24, inv, mix) << 24;

    group = D_00208798;
    if ((rand() >> 30) != 0)
        group = D_0020879C;
    func_1D4320(group, pos, direction, 0.100000009f, 0.400000036f, duration,
                8.00015926f, (int)color, 3.0000596f, 0.0f);
}
