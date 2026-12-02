/* LEVEL_15/21:0x10B650 prepares the movement curve and copies its starting pose. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial-divpad.
 * 696 of 676 linked bytes in length, 147 differing words.
 * First differing word at body offset 0x0.
 * Reopen when further source evidence is available. Recover the normalized and fallback direction paths and the local lifetimes around the ramp helper.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
} Mat3;

typedef struct {
    float x, y, z, w;
} Quat;

typedef struct {
    char pad00[0xC];
    float speed, acceleration;
    char pad14[0xB4];
    char effect[1];
} Config;

typedef struct {
    char pad00[8];
    float time, rate, ramp, endScale, duration;
    Vec3 delta;
    unsigned char queued;
    char pad29[3];
    float fadeStart, fadeRate;
    char pad34[0x80];
    Quat pose;
    Vec3 position;
    char padD0[4];
    char queue[0x110];
    Vec3 start;
    char pad1F0[0xC];
    Vec3 end;
    Quat savedPose;
    char pad218[0x18];
    Config *config;
    char pad234[0x74];
    float fade;
} Object;

extern Mat3 D_002F3D68;
extern float sqrtf(float);
extern void func_0E5AD8(float *, float *, float *, float, float, float);
extern void func_10B2B8(Mat3 *, Vec3 *);
extern void func_0E8A98(void *, void *);
extern int *func_0FCE60(void *, int);
extern void func_0FD520(int *, char *);
extern void func_0FD598(void);

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void func_10B650(Object *object)
{
    Vec3 delta, direction;
    Mat3 rotation;
    float ramp, duration, part;
    float rate, fadeStart, fadeRate;
    const Vec3 *fallback = &D_002F3D68.axis[2];
    Config *config = object->config;

    delta.x = object->end.x - object->start.x;
    delta.y = object->end.y - object->start.y;
    delta.z = object->end.z - object->start.z;
    if (LengthSquared(&delta) < 2.384185791015625e-7f) {
        direction.x = fallback->x;
        direction.y = fallback->y;
        direction.z = fallback->z;
    } else {
        float inv = 1.0f / sqrtf(LengthSquared(&delta));
        direction.x = inv * delta.x;
        direction.y = inv * delta.y;
        direction.z = inv * delta.z;
    }
    func_0E5AD8(&ramp, &duration, &part, sqrtf(LengthSquared(&delta)),
                config->speed, config->acceleration);
    rate = 1.0f / duration;
    fadeStart = ramp * rate;
    fadeRate = 1.0f / (1.0f - fadeStart);
    fadeStart = -fadeStart * fadeRate;
    func_10B2B8(&rotation, &direction);
    object->ramp = part;
    object->rate = rate;
    object->time = 0.0f;
    object->endScale = 1.0f / part;
    object->duration = 1.0f / (2.0f - part);
    object->delta = delta;
    object->fadeStart = fadeStart;
    object->fadeRate = fadeRate;
    object->queued = 0;
    func_0E8A98(&object->pose, &rotation);
    object->position = object->start;
    object->savedPose = object->pose;
    func_0FD520(func_0FCE60(object->queue, (int)func_0FD598), config->effect);
    object->fade = 1.0f;
}
