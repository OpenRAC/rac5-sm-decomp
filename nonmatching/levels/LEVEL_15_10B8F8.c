/* LEVEL_15/21:0x10B8F8 updates the interpolated position and advances the callback state. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial.
 * 496 of 528 linked bytes in length, 120 differing words.
 * First differing word at body offset 0x8.
 * Reopen when further source evidence is available. Recover the position and fade field access order and review the shared vector helper shape.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int handler;
    float weight, age;
    char payload[0x4C];
} RingSlot;

typedef struct {
    RingSlot slots[3];
    unsigned int head, count;
} Queue;

typedef struct Object Object;
typedef void (*StateCallback)(Object *);

typedef struct {
    char pad00[8];
    StateCallback enter, leave;
    char pad10[0xC];
} State;

struct Object {
    char pad00[4];
    int state;
    float time, rate, ramp, endScale, duration;
    Vec3 delta;
    unsigned char queued;
    char pad29[3];
    float fadeStart, fadeRate;
    char pad34[0x90];
    Vec3 position;
    char padD0[4];
    Queue queue;
    Vec3 start;
    char pad1F0[0xB8];
    float fade;
};

extern State *D_0016FF50;
extern void func_0FD0E0(void);
extern char *func_0FCE88(Queue *, int, float);

void func_10B8F8(Object *object)
{
    float time = object->time + object->rate;
    float factor, at, ramp, left, fade, eased;
    StateCallback callback;

    if (1.0f <= time) {
        object->position.x = object->start.x + object->delta.x;
        object->position.y = object->start.y + object->delta.y;
        object->position.z = object->start.z + object->delta.z;
        callback = D_0016FF50[object->state].leave;
        if (callback)
            callback(object);
        object->state = 2;
        callback = D_0016FF50[2].enter;
        if (callback)
            callback(object);
    } else {
        at = time * object->duration;
        object->time = time;
        ramp = object->ramp * object->duration;
        left = object->duration - at;
        if (ramp <= left)
            factor = at + at;
        else
            factor = 1.0f - ((1.0f - time) * object->endScale) * left;
        object->position.x = object->start.x + object->delta.x * factor;
        object->position.y = object->start.y + object->delta.y * factor;
        object->position.z = object->start.z + object->delta.z * factor;

        fade = time * object->fadeRate + object->fadeStart;
        if (0.0f <= fade) {
            if (!object->queued) {
                object->queued = 1;
                func_0FCE88(&object->queue, (int)func_0FD0E0, 0.095238097f);
            }
            if (fade < 0.5f) {
                eased = (fade + fade) * fade;
            } else {
                float rest = 1.0f - fade;
                eased = 1.0f - (rest + rest) * rest;
            }
            object->fade = 1.0f - eased;
        }
    }
}
