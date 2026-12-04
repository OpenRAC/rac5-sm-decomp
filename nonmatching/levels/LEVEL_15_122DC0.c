/* USA LEVEL_15.REL and LEVEL_21.REL:0x122DC0, 256-byte particle initializer.
 * On gnu-ee-trial-divpad, four final stores differ from +0xD4.
 * Reopen when the particle payload layout explains the order of these stores.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ParticleParams {
    float first, second;
    Vec3 position, velocity;
    float ratio;
    const float *params;
} ParticleParams;

extern void *func_07B5A8(char *record, int index, int extra);
extern float func_020E18(void);

void func_122DC0(int index, const Vec3 *position, const Vec3 *direction,
                 const float *params)
{
    int count;
    ParticleParams *particle = func_07B5A8((char *)&count, index, 1);

    if (count != 0) {
        Vec3 *velocity = &particle->velocity;
        Vec3 *destination = &particle->position;
        float factor = func_020E18();
        float value = params[3];
        float time = value / (params[0] * factor);
        float ratio = value / (value - params[2]);
        float reciprocal = 1.0f / time;
        float scale;

        destination->x = position->x;
        destination->y = position->y;
        destination->z = position->z;
        scale = value * reciprocal;
        velocity->x = scale * direction->x;
        velocity->y = scale * direction->y;
        velocity->z = scale * direction->z;
        particle->params = params;
        particle->first = 1.0f;
        particle->second = reciprocal;
        particle->ratio = ratio;
    }
}
