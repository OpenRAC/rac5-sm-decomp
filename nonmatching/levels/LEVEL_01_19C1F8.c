/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x19C1F8. 908 of 916 bytes on gnu-ee-trial-divpad, first differing word at +0x0. Reopen when the live floating-point values across rand and the two neighboring layout variants are resolved. */
struct Obj19C590 {
    char pad00[0x30];
    float pos30[3];
    char pad3C[0x18];
    float *velocity;
};

extern int rand(void);
extern float sqrtf(float x);

static __inline__ float Dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ void AddScaled3(float *dst, const float *src, float scale)
{
    dst[0] += src[0] * scale;
    dst[1] += src[1] * scale;
    dst[2] += src[2] * scale;
}

static __inline__ void Scale3(float *dst, float scale)
{
    dst[0] *= scale;
    dst[1] *= scale;
    dst[2] *= scale;
}

int func_19C1F8(struct Obj19C590 *o, float *out, float *pos, void *sub)
{
    const float *normal = sub;
    float *velocity = o->velocity;
    float normal_speed = -Dot3(normal, velocity);
    float tangent[3];
    float speed;
    float tangent_length_squared;

    if (normal_speed < 0.0f)
        return 0;
    if (0.7f <= normal[1] && velocity[1] < 0.0f &&
        (-0.040000003f <= velocity[1] || -0.040000003f <= normal_speed * 0.5f) &&
        velocity[0] * velocity[0] + velocity[2] * velocity[2] < 1.5625f)
        return 1;

    AddScaled3(velocity, normal, normal_speed);
    Scale3(velocity, 0.95f);
    tangent[0] = normal[1] * velocity[2] - normal[2] * velocity[1];
    tangent[1] = normal[2] * velocity[0] - normal[0] * velocity[2];
    tangent[2] = normal[0] * velocity[1] - normal[1] * velocity[0];
    speed = sqrtf(Dot3(velocity, velocity));
    tangent_length_squared = Dot3(tangent, tangent);
    if (9.9999994e-11f < tangent_length_squared) {
        float inverse_length = 1.0f / sqrtf(tangent_length_squared);
        float blend;

        Scale3(tangent, inverse_length);
        blend = (float)rand() * 4.656612873077393e-10f * 1.6f + -0.8f;
        Scale3(velocity, 1.0f - __builtin_fabsf(blend));
        AddScaled3(velocity, tangent, speed * blend);
    } else {
        velocity[3] = 0.0f;
    }
    AddScaled3(velocity, normal, normal_speed * 0.5f);
    return 0;
}
