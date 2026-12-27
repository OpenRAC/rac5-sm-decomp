/* RAC5 role
 * Symbol: func_113BD0
 * Name: UpdateEasedPathState
 * Kind: inferred
 * Subsystem: Actors / Path movement
 * Confidence: medium
 * Behavior: Update method of one state. It turns the object's heading toward
 *   its target, rebuilds the axes and advances the path phase. While the phase
 *   stays below one it places the object along the stored direction with eased
 *   acceleration and deceleration and sets a wrapped roll angle from the
 *   distance covered; at the end it leaves the current state and enters state
 *   3.
 * Evidence: func_0E5BB8 and func_0EB9C8 smooth and rebuild the axes, the
 *   weight formula is a trapezoidal speed profile with the blend length of the
 *   configuration, and the state table D_00170328 supplies the leave and enter
 *   callbacks. What func_110B20 draws or updates is not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x114EC0
 */

/* LEVEL_15.REL:0x114EC0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    int a0;
    void (*f4)(Object *);
    void (*enter)(Object *);
    void (*leave)(Object *);
    char pad10[0xC];
} State;

typedef struct {
    State *items;
    int count;
} StateTable;

typedef struct {
    char pad00[0xB8];
    float step;
    float blend;
    float turns;
} Config;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

struct Object {
    char pad0[0x4];
    int state;
    float phase;
    float remaining;
    float *angle;
    char pad14[0x58];
    Vec3 direction;
    float distance;
    Transform basis;
    char padAC[0x180];
    Vec3 origin;
    Vec3 target;
    char pad244[0xC];
    float turn;
    Config *config;
};

extern Transform D_002F3D98;
extern char D_002ECBA8[];
extern StateTable D_00170328;
extern float floorf(float x);
extern void func_110B20(Object *object, void *camera);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *fallback);

static __inline__ void AddScaled(Vec3 *out, Vec3 *base, Vec3 *dir, float k)
{
    out->x = base->x + dir->x * k;
    out->y = base->y + dir->y * k;
    out->z = base->z + dir->z * k;
}

static __inline__ void SetState(Object *object, int state)
{
    State *entry;

    entry = &D_00170328.items[object->state];
    if (entry->leave != 0) {
        entry->leave(object);
    }
    object->state = state;
    entry = &D_00170328.items[object->state];
    if (entry->enter != 0) {
        entry->enter(object);
    }
}

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Orient(Transform *out, Vec3 *forward, Vec3 *up)
{
    func_0EB9C8(&out->axis[0], &out->axis[1], forward, up, &out->axis[0]);
    Copy(&out->axis[2], forward);
}

void func_113BD0(Object *object)
{
    Transform *world = &D_002F3D98;
    Config *config = object->config;
    float phase;
    float blend;
    float tail;
    float weight;
    float distance;

    func_110B20(object, D_002ECBA8);
    func_0E5BB8(&object->basis.axis[2], &object->turn, &object->target, (0.1666666716337204f * STEP), 0.8464816808700562f);
    Orient(&object->basis, &object->basis.axis[2], &world->axis[1]);
    phase = object->phase + config->step;
    if (1.0f <= phase) {
        SetState(object, 3);
        return;
    }
    object->phase = phase;
    object->remaining -= 1.0f;
    blend = config->blend;
    tail = 1.0f - blend;
    if (phase < blend) {
        weight = phase * 0.5f * phase / (blend * tail);
    } else if (tail < phase) {
        weight = 1.0f - (1.0f - phase) * 0.5f * (1.0f - phase) / (blend * tail);
    } else {
        weight = (phase - blend * 0.5f) / tail;
    }
    distance = object->distance * weight;
    AddScaled(&object->basis.position, &object->origin, &object->direction, distance);
    distance *= config->turns;
    distance -= floorf(distance * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
    *object->angle = distance;
}
