/* USA LEVEL_15 and LEVEL_21 at 0x1126C0. Measured 2 December 2026.
 * pinned, gnu-ee-trial assembler, -quiet -O2 -G0.
 * Linked 812 of 876 bytes at each placement.
 * 219 differing words, first at +0x0.
 * Reopen after the following review.
 * Recover the original frame and the lifetime of the axis and spin vector
 * pointers, then compare the float RNG schedule around the first direction
 * helper.
 */

/* The accepted 02C080 provides a control for the float RNG step. */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int f00;
    float f04;
    int f08;
    int f0C;
    char pad10[0xF8];
    int f108;
    int f10C;
} EventQueue;

typedef struct {
    char pad00[0x20];
    unsigned char enabled;
    char pad21[3];
    float start;
    float period;
} EventConfig;

typedef struct {
    char pad00[0x20];
    float directionMix;
    float speedMin;
    float speedMax;
    float spinMix;
    float spinScale;
    char pad34[0xE0];
    EventConfig event;
} Config;

typedef struct {
    char pad00[8];
    Vec3 cachedPosition;
    Vec3 velocity;
    Vec3 spin;
    float f2C;
    char pad30[8];
    float f38;
    unsigned char f3C;
    char pad3D[0x2F];
    Vec3 offsetStep;
    char pad78[4];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 translation;
    char padAC[0x64];
    EventQueue queue;
    Vec3 position;
    Vec3 offset;
    char pad238[0x1C];
    Config *config;
    char pad258[0x74];
    float f2CC;
} Object;

extern Vec3 D_002F3D68[3];

extern int rand(void);
extern float fabsf(float x);
extern void func_0E6C80(Vec3 *out, const Vec3 *axis, float mix, float angle);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *upHint, Vec3 *fallback);
extern int *func_0FCE60(EventQueue *queue, int key);
extern void func_0FD520(int *event, EventConfig *config);
extern void *func_0FD598(void *out, void *event, float step);

static __inline__ float step_random(float x)
{
    int n = (int)(x * 7.826379260222893e-06f);

    return fabsf((x - (float)n * 127773.0f) * 16807.0f - (float)n * 2836.0f);
}

void func_1126C0(Object *obj)
{
    Vec3 direction;
    Config *cfg = obj->config;
    float seed = (float)rand();
    float r1, r2, r3, r4;
    float speed;
    float spinScale;
    int *event;

    obj->offset.x += obj->offsetStep.x * -0.5f;
    obj->offset.y += obj->offsetStep.y * -0.5f;
    obj->offset.z += obj->offsetStep.z * -0.5f;

    r1 = step_random(seed);
    r2 = step_random(r1);
    r3 = step_random(r2);
    r4 = step_random(r3);

    func_0E6C80(&direction, &obj->forward,
                cfg->directionMix + (1.0f - cfg->directionMix) * (seed * 4.656612873077393e-10f),
                r1 * 2.925836239953128e-09f - 3.1415927410125732f);

    speed = cfg->speedMin + (cfg->speedMax - cfg->speedMin) * (r2 * 4.656612873077393e-10f);
    func_0E6C80(&obj->spin, &D_002F3D68[1],
                cfg->spinMix + (1.0f - cfg->spinMix) * (r3 * 4.656612873077393e-10f),
                r4 * 2.925836239953128e-09f - 3.1415927410125732f);

    spinScale = cfg->spinScale;
    obj->spin.x *= spinScale;
    obj->spin.y *= spinScale;
    obj->spin.z *= spinScale;
    obj->f2C = 1.0f;
    obj->velocity.x = speed * direction.x;
    obj->velocity.y = speed * direction.y;
    obj->velocity.z = speed * direction.z;
    func_0EB9C8(&obj->right, &obj->up, &direction, &D_002F3D68[1], &D_002F3D68[0]);

    obj->forward.x = direction.x;
    obj->forward.y = direction.y;
    obj->forward.z = direction.z;
    obj->translation.x = obj->position.x;
    obj->translation.y = obj->position.y;
    obj->translation.z = obj->position.z;
    obj->cachedPosition.x = obj->position.x;
    obj->cachedPosition.y = obj->position.y;
    obj->cachedPosition.z = obj->position.z;
    obj->f3C = 0;
    obj->f38 = 30.0f;
    event = func_0FCE60(&obj->queue, (int)func_0FD598);
    func_0FD520(event, &cfg->event);
    obj->f2CC = 1.0f;
}
