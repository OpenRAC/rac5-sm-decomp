/* LEVEL_15/21:0x113BD0 updates the interpolated path or enters the next state. */

/* USA LEVEL_15 and LEVEL_21, gnu-ee-trial.
 * 552 of 564 linked bytes in length, 67 differing words.
 * First differing word at body offset 0x14.
 * Reopen when further source evidence is available. Recover the live heading base across the setup call and the weighted-distance value across the angle wrap.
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
    char pad00[0xB8];
    float step, blendEnd;
    float spin;
} Config;

struct Object {
    char pad0[0x4];
    int state;
    float phase;
    float remaining;
    float * yaw;
    char pad14[0x58];
    Vec3 direction;
    float distance;
    Transform basis;
    char padAC[0x180];
    Vec3 origin;
    Vec3 target;
    char pad244[0xC];
    float turn;
    Config * config;
};

extern Transform D_002F3D98;
extern void func_0E5BB8(Vec3 *, float *, Vec3 *, float, float);
extern void func_0EB9C8(Vec3 *, Vec3 *, Vec3 *, Vec3 *, Vec3 *);
extern char D_002ECBA8[];
extern State *D_00170328;
extern void func_110B20(char *, void *);
extern float floorf(float);

void func_113BD0(Object *object)
{
    Transform *world = &D_002F3D98;
    Config *config = object->config;
    float phase, blend, tail, weight, distance;
    Callback callback;

    func_110B20((char *)object, D_002ECBA8);
    func_0E5BB8(&object->basis.axis[2], &object->turn, &object->target, 0.1666666716337204f, 0.8464816808700562f);
    func_0EB9C8(&object->basis.axis[0], &object->basis.axis[1],
                &object->basis.axis[2], &world->axis[1], &object->basis.axis[0]);
    phase = object->phase + config->step;
    if (1.0f <= phase) {
        callback = D_00170328[object->state].leave;
        if (callback)
            callback(object);
        object->state = 3;
        callback = D_00170328[3].enter;
        if (callback)
            callback(object);
        return;
    }
    object->phase = phase;
    object->remaining -= 1.0f;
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
    object->basis.position.x = object->origin.x + object->direction.x * distance;
    object->basis.position.y = object->origin.y + object->direction.y * distance;
    object->basis.position.z = object->origin.z + object->direction.z * distance;
    distance *= config->spin;
    distance -= floorf(distance * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
    *object->yaw = distance;
}
