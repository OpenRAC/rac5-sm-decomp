/* SPDX-License-Identifier: GPL-3.0-or-later */
/* USA LEVEL_01.REL 0x1883C8. First differing word at +0x0 on the default route. Reopen after comparing the emitter loop layout and floating-point scheduling. */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad00[0x18];
    Vec3 axis;
    Vec3 origin;
} Emitter;

typedef struct {
    float weight;
    float pad04;
    float life;
    float pad0C;
    float speed;
    float pad14;
    float trail;
    char pad18[0x10];
    float weight_range;
    float life_range;
    float speed_range;
} Params;

typedef struct N0973E8 {
    int f0;
    struct N0973E8 *f4;
    struct N0973E8 *f8;
    struct N0973E8 *fC;
    unsigned short f10;
    unsigned short f12;
    Emitter *emitter;
    char pad18[8];
    Params *params;
} Group;

typedef struct {
    float offset;
    float pad04;
    float inclination;
    float pad0C;
    float offset_range;
    float inclination_range;
} Range;

typedef struct {
    float life_remaining;
    float inverse_life;
    Vec3 pos;
    Vec3 velocity;
    Vec3 trail;
    float weight;
    float trail_length;
} Particle;

extern int rand(void);
extern char *func_097690(char *written, Group *group, int count);
extern void func_121A28(Vec3 *out, Vec3 *axis, float inclination, float azimuth);

static __inline__ float next_sample(float state)
{
    float quotient = (float)(int)(state * 7.826379260222893e-06f);
    return __builtin_fabsf((state - quotient * 127773.0f) * 16807.0f
                         - quotient * 2836.0f);
}

void func_1883C8(Group *group, Range *range, int count, float elapsed, float step)
{
    Params *params = group->params;
    Emitter *emitter = group->emitter;
    Vec3 axis = emitter->axis;
    Vec3 origin = emitter->origin;
    float trail = params->trail;
    float weight = params->weight;
    float weight_range = params->weight_range;
    float life = params->life;
    float life_range = params->life_range;
    float speed = params->speed;
    float speed_range = params->speed_range;
    float offset = range->offset;
    float offset_range = range->offset_range;
    float inclination = range->inclination;
    float inclination_range = range->inclination_range;
    float sample = (float)rand();

    do {
        int written;
        Particle *particle = (Particle *)func_097690((char *)&written, group, count);
        Particle *end;
        if (written == 0)
            return;
        end = particle + written;
        for (; particle != end; ++particle) {
            Vec3 direction;
            float position_offset = offset + offset_range * sample;
            float strength, inverse_life, velocity, tilt, azimuth, trail_length;

            sample = next_sample(sample);
            strength = weight + weight_range * sample;
            sample = next_sample(sample);
            inverse_life = life + life_range * sample;
            sample = next_sample(sample);
            velocity = speed + speed_range * sample;
            sample = next_sample(sample);
            tilt = inclination + inclination_range * sample;
            sample = next_sample(sample);
            azimuth = sample * 2.925836239953128e-09f - 3.1415927f;
            sample = next_sample(sample);

            func_121A28(&direction, &group->emitter->axis, tilt, azimuth);
            inverse_life = 1.0f / inverse_life;
            trail_length = elapsed * trail;
            particle->weight = strength;
            particle->trail_length = trail_length;
            particle->inverse_life = inverse_life;
            particle->velocity.x = direction.x * velocity;
            particle->velocity.y = direction.y * velocity;
            particle->velocity.z = direction.z * velocity;
            particle->pos.x = origin.x + direction.x * position_offset + particle->velocity.x * elapsed;
            particle->pos.y = origin.y + direction.y * position_offset + particle->velocity.y * elapsed;
            particle->pos.z = origin.z + direction.z * position_offset + particle->velocity.z * elapsed;
            particle->life_remaining = 1.0f - elapsed * inverse_life;
            particle->trail.x = origin.x + axis.x * trail_length;
            particle->trail.y = origin.y + axis.y * trail_length;
            particle->trail.z = origin.z + axis.z * trail_length;
            elapsed += step;
        }
        count -= written;
    } while (count > 0);
}
