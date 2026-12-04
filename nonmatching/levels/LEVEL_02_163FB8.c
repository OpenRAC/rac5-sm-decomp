/* LEVEL_02 0x163FB8. Selects a nearby object after a planar-distance
   test. The pinned division-padding route links 436 of 444 bytes with
   97 differing words starting at +0. The named sqrtf call is retained
   but occurs at a different offset. Reopen with the original stack
   layout and the lifetime of the two input positions. */

typedef struct LevelObject LevelObject;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    LevelObject *object;
    char reserved_04[0x18];
} ObjectSlot;

typedef struct {
    char reserved[0x24];
    unsigned int class_id;
} ClassInfo;

typedef struct {
    char reserved[4];
    LevelObject *target;
} ObjectLink;

typedef struct {
    char reserved[0x6c];
    LevelObject *selected;
} SelectionState;

struct LevelObject {
    char reserved[0x30];
    Vec3 pos;
    char reserved_3c[4];
    ClassInfo *class_info;
    char reserved_44[0x10];
    ObjectLink *link;
    void *data;
    char reserved_5c[8];
    unsigned int flags;
};

extern int func_1B3CF0(LevelObject *object, LevelObject *source, float *delta);
extern float sqrtf(float value);

int func_163FB8(LevelObject *object)
{
    ObjectLink *link = object->link;
    SelectionState *state = object->data;
    unsigned int index;

    if (!link->target)
        return 1;
    if (link->target->flags & 6) {
        link->target = 0;
        return 0;
    }

    for (index = 0; index < 12; ++index) {
        LevelObject *candidate = ((ObjectSlot *)link->target->data)[index].object;
        float delta[3];
        float distance_squared;
        float factor;

        if (!candidate || candidate->class_info->class_id != 0x6a813ba3)
            continue;

        delta[0] = object->pos.x - candidate->pos.x;
        delta[1] = object->pos.y - candidate->pos.y;
        delta[2] = object->pos.z - candidate->pos.z;
        distance_squared = delta[0] * delta[0] + delta[2] * delta[2];
        if (distance_squared <= 1.8769f) {
            factor = 1.0f - 1.37f / sqrtf(distance_squared);
            delta[0] *= factor;
            delta[2] *= factor;
            if (func_1B3CF0(candidate, object, delta)) {
                state->selected = candidate;
                return 1;
            }
        }
    }
    return 0;
}
