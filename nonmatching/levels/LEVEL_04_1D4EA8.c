/* USA LEVEL_04.REL body at 0x1D4EA8. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 620 of 612 bytes, 154 differing words.
 * First differing word at +0x4 in the representative placement.
 * Recover the state record types governing the update and call sequence.
 */
typedef struct Object Object;

typedef struct {
    unsigned int words[16];
} CameraConfig;

typedef struct {
    char unknown_00[0x960];
    unsigned long long flags;
} GlobalState;

typedef struct {
    void (*setActive)(Object *, int);
} EntryOps;

typedef struct {
    Object *object;
    EntryOps *ops;
} Entry;

typedef struct {
    char unknown_00[8];
    void (*setActive)(Object *, int);
} ObjectOps;

typedef struct {
    ObjectOps *ops;
} ChildState;

typedef struct {
    Entry entries[8];
    CameraConfig **cameraConfig;
    unsigned char entryCount;
    unsigned char unknown_45;
    unsigned char active;
    unsigned char childCount;
    unsigned char otherCount;
    unsigned char finalCount;
    unsigned char cameraCounter;
} State;

typedef struct {
    Object *children[16];
    Object *others[4];
    Object *finals[4];
} ObjectList;

struct Object {
    char unknown_00[0x54];
    ObjectList *list;
    void *state;
    char unknown_5c[8];
    unsigned int flags;
};

extern GlobalState D_0024F950;
extern CameraConfig D_0024A3F8;
extern unsigned char D_0020858E;
extern void func_1710F8(Object *object, int transitioning);
extern void func_171660(Object *object, int transitioning);
extern void func_0B8850(void);

void func_1D4EA8(Object *object, int active)
{
    State *state = object->state;
    ObjectList *list;
    unsigned int flag = (active ^ 1) & 1;
    unsigned int i;

    state->active = active;
    D_0024F950.flags = (D_0024F950.flags & ~(1ULL << 42)) | ((unsigned long long)flag << 42);
    for (i = 0; i < state->entryCount; ++i) {
        Entry *entry = &state->entries[i];
        Object *child = entry->object;
        child->flags = (child->flags & ~0x20) | (flag << 5);
        if (entry->ops->setActive != 0)
            entry->ops->setActive(child, active);
    }

    list = object->list;
    for (i = 0; i < state->childCount; ++i) {
        Object *child = list->children[i];
        ChildState *childState = child->state;
        childState->ops->setActive(child, active);
    }
    for (i = 0; i < state->otherCount; ++i)
        func_1710F8(list->others[i], active);
    for (i = 0; i < state->finalCount; ++i)
        func_171660(list->finals[i], active);

    if (active != 0) {
        if (state->cameraConfig != 0) {
            CameraConfig *config = *state->cameraConfig;
            D_0020858E = 1;
            D_0024A3F8 = *config;
        }
    } else {
        func_0B8850();
        state->cameraCounter = 0;
        D_0020858E = 0;
    }
}
