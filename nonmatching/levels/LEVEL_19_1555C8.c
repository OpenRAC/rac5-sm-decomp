/* Checks vertical and horizontal separation before the model callback.
 * USA LEVEL_19.REL at 0x1555C8. pinned/gnu-ee-trial with -O2 -G0.
 * LEVEL_19.REL at 0x1555C8, 224/248 bytes, 62 differing words, first at
 * +0x0.
 * Reopen with the callback slot contract and evidence for the pair of
 * horizontal differences stored in the retail frame.
 */
typedef struct {
    float x, y, z, w;
} Vector;

typedef struct Target Target;
typedef struct {
    char pad0[0x20];
    void (*event)(Target *, int, int, const Vector *, float);
} TargetModel;

struct Target {
    char pad0[0x30];
    Vector position;
    TargetModel *model;
};

typedef struct {
    char pad0[0x40];
    Target *target;
} State;

typedef struct {
    char pad0[0x20];
    Vector offset;
    Vector position;
    char pad40[0x18];
    State *state;
} Object;

typedef struct {
    char pad0[0x14];
    float strength;
    char pad18[8];
} StrengthRecord;

extern int D_001D16A0;
extern StrengthRecord D_001CFED0[];

int func_1555C8(Object *object)
{
    State *state = object->state;
    Target *target = state->target;
    float y = object->position.y;
    Vector point;
    float dx, dz;

    if (!(__builtin_fabsf(y - target->position.y) <= 1.5f))
        return 0;
    point.x = object->position.x + object->offset.x;
    point.z = object->position.z + object->offset.z;
    dx = point.x - target->position.x;
    dz = point.z - target->position.z;
    if (!(dx * dx + dz * dz <= 0.5625f))
        return 0;
    point.y = y;
    point.w = 0.0f;
    target = state->target;
    target->model->event(target, 2, 2, &point,
                         D_001CFED0[D_001D16A0 - 16].strength);
    return 1;
}
