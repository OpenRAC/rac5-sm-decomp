/* Emits one particle and offsets its position by the initial velocity. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct ParticleParams {
    float first, second;
    Vec3 position, velocity;
    const float *params;
} ParticleParams;

extern void *func_07B5A8(char *record, int index, int extra);

void func_123FA0(int index, const Vec3 *position, const Vec3 *direction,
                 const float *params)
{
    int count;
    ParticleParams *particle = func_07B5A8((char *)&count, index, 1);

    if (count != 0) {
        Vec3 *velocity = &particle->velocity;
        Vec3 *destination = &particle->position;
        float scale = -params[3];

        velocity->x = scale * direction->x;
        velocity->y = scale * direction->y;
        velocity->z = scale * direction->z;
        destination->x = position->x - velocity->x;
        destination->y = position->y - velocity->y;
        destination->z = position->z - velocity->z;
        particle->params = params;
        particle->first = 1.0f;
        particle->second = 0.0f;
    }
}
