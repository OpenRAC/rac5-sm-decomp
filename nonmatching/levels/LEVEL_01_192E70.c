/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x192E70. 1068 of 1080 bytes, first differing word at +0x0. Reopen with a source form that reproduces the scalar direction sampling schedule and the mixed-argument emission call. */
typedef struct { float x, y, z; } Vec3;
typedef struct Voice Voice;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Obj;

typedef struct {
    char pad00[0x14];
    float sound_params[4];
} Sound;

extern float D_00224600;
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern unsigned int func_024238(unsigned int id);
extern void func_0809D0(Obj *object, int sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char priority, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_0E4C48(int mode, Vec3 *pos, Vec3 *direction, unsigned int color,
                        int a4, int kind, int a6, int a7, int a8, int context,
                        float f0, float f1, float f2, float f3,
                        float f4, float f5, float f6, float f7);

static __inline__ Vec3 random_direction(void)
{
    Vec3 dir;
    float angle, cosine, sine, radius;

    dir.z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-9f - 3.1415927f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = sqrtf(1.0f - dir.z * dir.z);
    dir.x = cosine * radius;
    dir.y = sine * radius;
    return dir;
}

void func_192E70(Obj *object)
{
    float spread = D_00224600;
    unsigned int i;
    Sound *sound;

    for (i = 0; i < 32; ++i) {
        Vec3 pos = random_direction();
        Vec3 dir;
        float last, fade, variation, phase;

        pos.x += object->pos.x;
        pos.y += object->pos.y;
        pos.z += object->pos.z;
        dir = random_direction();
        dir.x *= 0.15f;
        dir.y *= 0.15f;
        dir.z *= 0.15f;

        last = (float)rand() * 4.656613e-10f * spread + 0.0f;
        fade = (float)rand() * 4.656613e-10f * -0.40000004f + 0.20000002f;
        variation = (float)rand() * 4.656613e-10f;
        phase = (float)rand() * 4.656613e-10f * -0.5f + 0.25f;
        func_0E4C48(0, &pos, &dir, 0x5599cc99u, 1, (i & 1) ? 0x28 : 0x29,
                    1, 1, 0, -1, phase, 0.01f, 30.000597f, 15.0002985f, fade,
                    variation * spread + 0.0f, 1.0f, last);
    }
    sound = (Sound *)func_024238(6);
    if (sound != 0) {
        func_0809D0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->sound_params[0], sound->sound_params[1],
                    sound->sound_params[2], sound->sound_params[3]);
    }
}
