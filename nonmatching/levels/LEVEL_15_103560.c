/* LEVEL_15/21:0x103560 updates the interpolated path or enters the next state. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial.
 * 584 of 600 linked bytes in length, 72 differing words.
 * First differing word at body offset 0x14.
 * Reopen when further source evidence is available. Recover when the heading base is bound relative to path setup and how it stays live through the orthogonal-basis call.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct Object Object;
typedef void (*Callback)(Object *);
typedef struct {
    char pad00[8];
    Callback enter, leave;
    char pad10[0xC];
} State;

typedef struct {
    char pad00[0x6C];
    float step, blendEnd;
    char effects[1];
} Config;

typedef struct {
    char entries[0x108];
    unsigned int head, count;
} Queue;

struct Object {
    char pad0[0x4];
    int state;
    float phase;
    char * effect;
    char pad10[0x40];
    Vec3 direction;
    float distance;
    Transform basis;
    char pad90[0x64];
    Queue queue;
    char pad204[0xC];
    Vec3 origin;
    Vec3 target;
    char pad228[0x10];
    float turn;
    Config * config;
};

extern Transform D_002F3D98;
extern void func_0E5BB8(Vec3 *, float *, Vec3 *, float, float);
extern void func_0EB9C8(Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern char D_002ECBA8[];
extern State *D_0016FA00;
extern void func_1008E8(char *, void *);
extern float D_002ECF08;
extern void func_0FD140(void);
extern char *func_0FCE88(Queue *, int, float);
extern void func_0FD100(char *, char *);
extern void func_0EB788(float *, float *, float *, int);

void func_103560(Object *object)
{
    Transform *world = &D_002F3D98;
    Config *config = object->config;
    float phase, blend, tail, weight, distance;
    Callback callback;
    Vec3 previous, motion;

    func_1008E8((char *)object, D_002ECBA8);
    func_0E5BB8(&object->basis.axis[2], &object->turn, &object->target, 0.3333333432674408f, D_002ECF08);
    func_0EB9C8(&object->basis.axis[0], &object->basis.axis[1],
                &object->basis.axis[2], &world->axis[1], &object->basis.axis[0]);
    phase = object->phase + config->step;
    if (1.0f <= phase) {
        func_0FD100(func_0FCE88(&object->queue, (int)func_0FD140, 0.05128205195069313f),
                    config->effects);
        callback = D_0016FA00[object->state].leave;
        if (callback)
            callback(object);
        object->state = 2;
        callback = D_0016FA00[2].enter;
        if (callback)
            callback(object);
        return;
    }
    object->phase = phase;
    blend = config->blendEnd;
    tail = 1.0f - blend;
    if (phase < blend) {
        weight = (phase * 0.5f) * phase / (blend * tail);
    } else if (tail < phase) {
        float left = 1.0f - phase;
        weight = 1.0f - (left * 0.5f) * left / (blend * tail);
    } else {
        weight = (phase - blend * 0.5f) / tail;
    }
    distance = object->distance * weight;
    previous = object->basis.position;
    object->basis.position.x = object->origin.x + object->direction.x * distance;
    object->basis.position.y = object->origin.y + object->direction.y * distance;
    object->basis.position.z = object->origin.z + object->direction.z * distance;
    motion.x = object->basis.position.x - previous.x;
    motion.y = object->basis.position.y - previous.y;
    motion.z = object->basis.position.z - previous.z;
    func_0EB788((float *)(object->effect + 0x1C), (float *)&object->basis, (float *)&motion, 0);
}
