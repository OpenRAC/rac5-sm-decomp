/*
 * LEVEL_06.REL [0x15E060, 0x15E248).
 * pinned GCC, gnu-ee-trial assembler, -quiet -O2 -G0.
 * The isolated link produced 460 of 488 bytes with 116 differing words. First
 * difference +0x8.
 * Reopen on vector live ranges and the displaced sqrtf site. The otherwise unclaimed
 * stack-adjust instruction and zero word after the closed body require a separate
 * ownership review.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int type;
    float parameters[9];
} Shape;

typedef struct {
    unsigned char count;
    Shape *shapes;
} ShapeList;

typedef struct {
    unsigned char reserved_00[0x10];
    ShapeList *list;
    unsigned char reserved_14[0x20];
} ModelEntry;

typedef struct {
    unsigned char reserved_00[4];
    ModelEntry *entries;
} Model;

typedef struct Actor Actor;
struct Actor {
    unsigned char reserved_00[0x40];
    Model *model;
    unsigned char model_index;
};

typedef struct {
    Actor *actor;
    unsigned char reserved_04[0x18];
} Slot;

typedef struct {
    unsigned char reserved_00[0x58];
    Slot *slots;
} Search;

extern Vec3 D_00206D08;
extern float sqrtf(float value);
extern int func_01E988(float scale, int a, int b, Shape *items, int n, float *v);

int func_15E060(Actor **results, Search *search, Actor *ignored, Vec3 *origin, Vec3 *end)
{
    Vec3 delta;
    float squared;
    float length;
    float inverse_length;
    float direction[3];
    int remaining;
    int count = 0;
    Slot *slot;

    delta.x = end->x - origin->x;
    delta.y = end->y - origin->y;
    delta.z = end->z - origin->z;
    squared = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (squared < 2.3841858e-07f) {
        direction[0] = D_00206D08.x;
        direction[1] = D_00206D08.y;
        direction[2] = D_00206D08.z;
        length = 0.0f;
    } else {
        length = sqrtf(squared);
        inverse_length = 1.0f / length;
        direction[0] = inverse_length * delta.x;
        direction[2] = inverse_length * delta.z;
        direction[1] = inverse_length * delta.y;
    }

    for (remaining = 11, slot = search->slots; remaining >= 0; --remaining, ++slot) {
        Actor *actor = slot->actor;
        ShapeList *list;
        if (actor == 0 || actor == ignored)
            continue;
        list = actor->model->entries[actor->model_index].list;
        if ((unsigned char)func_01E988(length, (int)origin, (int)direction,
                list->shapes, list->count, (float *)actor) != 0) {
            results[count] = actor;
            ++count;
        }
    }
    return count;
}
