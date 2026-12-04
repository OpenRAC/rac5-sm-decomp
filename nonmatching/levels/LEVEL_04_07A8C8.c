/* USA LEVEL_04 0x07A8C8, gnu-ee-trial-divpad with gnu-ee-trial.
 * Linked body 412/420 bytes, 82 differing words.
 * First differing word at +0x54.
 * Recover the FPR constant lifetime across allocation and the first random call. The signed-literal rewrite reproduced the same linked code.
 */

/* Initializes a particle and samples a second position around its origin. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Particle {
    void *update;
    unsigned int flags;
    unsigned int color;
    Vec3 position;
    float value;
    float sine;
    float cosine;
    void *owner;
    Vec3 center;
    int delay;
    int age;
    const void *emitter;
} Particle;

typedef struct Emitter {
    unsigned int color;
    float radius;
    char unknown[0x10];
    float value;
} Emitter;

extern char D_0007AAC0[];
extern unsigned short D_002B25E8;
extern Particle *func_096A80(int, int, int, int, int);
extern void func_07AD40(Vec3 *, Vec3 *, float);
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);

void func_07A8C8(void *owner, void *settings, void *origin, int context, int delay)
{
    const Emitter *emitter = settings;
    const Vec3 *position = origin;
    Particle *particle = func_096A80(1, 1, D_002B25E8, 0, 0);

    if (particle) {
        float angle;
        float cosine;
        float sine;
        Vec3 *first;
        Vec3 *second;

        particle->update = D_0007AAC0;
        particle->value = emitter->value;
        particle->color = emitter->color;
        angle = (float)rand() * 4.656612873077393e-10f * 6.2831854820251465f
            - 3.1415927410125732f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f)
            sine = -sine;
        particle->sine = sine;
        particle->cosine = cosine;

        first = &particle->position;
        first->x = position->x;
        first->y = position->y;
        first->z = position->z;
        particle->delay = delay;
        particle->age = 0;
        particle->owner = owner;
        particle->emitter = emitter;
        second = &particle->center;
        second->x = position->x;
        second->y = position->y;
        second->z = position->z;
        func_07AD40(first, second, ((const Emitter *)particle->emitter)->radius);
    }
}
