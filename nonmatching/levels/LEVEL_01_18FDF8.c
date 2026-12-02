/*
 * USA LEVEL_01.REL:0x18FDF8, gnu-ee-trial-divpad -O2 -G0.
 * 364/384 linked bytes, 91 differing words,
 * first difference at +0x0.
 * Reopen when evidence can reconcile the 18EF60 declaration with the live
 * object argument and trace the two-dimensional vector lifetime.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Object {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x18];
    struct Path *path;
    struct State *state;
} Object;

typedef struct {
    Object *object;
    char pad04[0x18];
} PathEntry;

typedef struct {
    char pad00[0x58];
    PathEntry *entries;
} PathGroup;

typedef struct Path {
    char pad00[0x2C];
    unsigned char lane;
    char pad2D[0x37];
    PathGroup *groups[11];
} Path;

typedef struct State {
    char pad00[0x4F8];
    unsigned char index;
} State;

extern float sqrtf(float value);
extern void func_032890(Path *path, Vec3 *point, unsigned char lane);
extern void func_032020(Path *path, Vec3 *point, int lane, Vec3 *position);

int func_18FDF8(Object *object, float limit_squared)
{
    Path *path = object->path;
    unsigned char index = object->state->index;
    unsigned char i;
    PathGroup *group;
    Vec3 point;

    if (index >= 11)
        return 0;
    group = path->groups[index];
    if (group == 0)
        return 0;

    for (i = 0; i < 12; i++) {
        Object *other = group->entries[i].object;
        float dx;
        float dz;
        float distance_squared;
        float scale;

        if (other == 0)
            continue;
        dx = object->position.x - other->position.x;
        dz = object->position.z - other->position.z;
        distance_squared = dx * dx + dz * dz;
        if (limit_squared <= distance_squared)
            continue;

        scale = 2.5f / sqrtf(distance_squared) - 1.0f;
        point.x = object->position.x + dx * scale;
        point.z = object->position.z + dz * scale;
        func_032890(path, &point, path->lane);
        func_032020(path, &point, path->lane, &object->position);
        return 1;
    }
    return 0;
}
