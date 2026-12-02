/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x174FA8. 776 of 848 bytes on the default route, first differing word at +0x0. Reopen when a supported REL route reproduces the saved-register layout. */
typedef struct {
    float columns[4][4];
} Matrix;

typedef struct {
    float value[4];
} Vec4;

typedef struct Particle Particle;
struct Particle {
    void (*update)(Particle *);
    char pad04[4];
    unsigned int color;
    float start[3];
    float lifetime;
    unsigned int end_color;
    float end[3];
    float lifetime_scaled;
    Matrix *transform;
    float direction[3];
    char pad40[4];
    unsigned short active;
    short variant;
    float alpha_rate;
    float end_alpha_rate;
    float alpha;
    float end_alpha;
    float distance;
    float offset[3];
    unsigned int rgb;
    unsigned int end_rgb;
};

extern unsigned int D_00297DC0[];
extern void *func_093BC8(int group, int mode, unsigned int subtype, int kind);
extern void func_126100(Vec4 *out, Matrix *matrix, Vec4 *vector);
extern void func_174BD8(Particle *particle);
extern float sqrtf(float value);

void func_174FA8(unsigned char group, Matrix *transform, Vec4 *direction, const Vec4 *offset,
                 unsigned int color, unsigned int end_color, unsigned char animate_alpha,
                 unsigned char animate_end_alpha, int mode, int subtype_index,
                 float distance, float variant, float lifetime, float fade_time, float lifetime_scale)
{
    Particle *particle = func_093BC8(group, mode, (unsigned short)D_00297DC0[subtype_index], 0);
    Vec4 local;
    float delta[3];
    float length_squared;

    if (particle == 0)
        return;

    particle->color = color;
    particle->end_color = end_color;
    particle->update = func_174BD8;
    func_126100(&local, transform, direction);
    particle->start[0] = local.value[0] + transform->columns[3][0];
    particle->start[1] = local.value[1] + transform->columns[3][1];
    particle->start[2] = local.value[2] + transform->columns[3][2];

    delta[0] = -distance * transform->columns[1][0] + offset->value[0];
    delta[1] = -distance * transform->columns[1][1] + offset->value[1];
    delta[2] = -distance * transform->columns[1][2] + offset->value[2];
    particle->end[0] = particle->start[0] + delta[0];
    particle->end[1] = particle->start[1] + delta[1];
    particle->end[2] = particle->start[2] + delta[2];

    particle->lifetime_scaled = lifetime * lifetime_scale;
    particle->transform = transform;
    particle->lifetime = lifetime;
    particle->variant = (short)(int)variant;
    particle->active = 1;

    particle->direction[0] = direction->value[0];
    particle->direction[1] = direction->value[1];
    particle->direction[2] = direction->value[2];
    particle->offset[0] = offset->value[0];
    particle->offset[1] = offset->value[1];
    particle->offset[2] = offset->value[2];

    delta[0] = particle->end[0] - particle->start[0];
    delta[1] = particle->end[1] - particle->start[1];
    delta[2] = particle->end[2] - particle->start[2];
    length_squared = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    particle->distance = sqrtf(length_squared);

    if (animate_alpha != 0) {
        particle->alpha = (float)(color >> 24);
        particle->rgb = color & 0xffffffu;
        particle->alpha_rate = particle->alpha / fade_time;
    } else {
        particle->alpha_rate = 0.0f;
    }
    if (animate_end_alpha != 0) {
        particle->end_alpha = (float)(end_color >> 24);
        particle->end_rgb = end_color & 0xffffffu;
        particle->end_alpha_rate = particle->end_alpha / fade_time;
    } else {
        particle->end_alpha_rate = 0.0f;
    }
}
