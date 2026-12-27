/* RAC5 role
 * Symbol: func_113750
 * Name: UpdateAimState
 * Kind: inferred
 * Subsystem: Level 15 / State machine
 * Confidence: medium
 * Behavior: Update method of one state. It counts a timer down, aims the
 *   object at the point D_002ECBA8, turns its forward axis toward that aim
 *   direction and rebuilds the other two axes. It enters state 2 when the
 *   value at 0x248 is negative, or state 4 when the second timer runs out,
 *   calling the leave hook of the old state and the enter hook of the new one.
 * Evidence: func_110B20 is the function that writes the normalized direction
 *   from the object to a point, func_0E5BB8 turns a direction toward a target
 *   and func_0EB9C8 builds two axes from a forward vector. The state table
 *   D_00170328 is the one used by the update method LEVEL_15:113BD0. The
 *   object class and the meaning of the value at 0x248 are not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x114A40
 */

/* LEVEL_15.REL:0x114A40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    int pad00;
    void (*update)(Object *);
    void (*enter)(Object *);
    void (*leave)(Object *);
    char pad10[0xC];
} State;

typedef struct {
    State *items;
    int count;
} StateTable;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

struct Object {
    char pad00[4];
    int state;
    float timer;
    float remaining;
    char pad10[0x7C - 0x10];
    Transform basis;
    char padAC[0x238 - 0xAC];
    Vec3 target;
    char pad244[4];
    float energy;
    char pad24C[4];
    float turn;
};

extern Transform D_002F3D98;
extern Vec3 D_002ECBA8;
extern StateTable D_00170328;

extern void func_110B20(Object *object, Vec3 *point);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *fallback);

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

static __inline__ void SetState(Object *object, int state)
{
    State *entry;

    entry = &D_00170328.items[object->state];
    if (entry->leave != 0)
        entry->leave(object);
    object->state = state;
    entry = &D_00170328.items[object->state];
    if (entry->enter != 0)
        entry->enter(object);
}

void func_113750(Object *object)
{
    Transform *world = &D_002F3D98;

    object->timer -= 1.0f;
    func_110B20(object, &D_002ECBA8);
    func_0E5BB8(&object->basis.axis[2], &object->turn, &object->target, (0.1666666716337204f * STEP), 0.8464816808700562f);
    Orient(&object->basis, &object->basis.axis[2], &world->axis[1]);
    if (object->energy < 0.0f) {
        SetState(object, 2);
    } else {
        float remaining = object->remaining - 1.0f;

        if (remaining <= 0.0f)
            SetState(object, 4);
        else
            object->remaining = remaining;
    }
}
