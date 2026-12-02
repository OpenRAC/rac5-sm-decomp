/* USA LEVEL_04.REL body at 0x1D81A8. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 512 of 476 bytes, 90 differing words.
 * First differing word at +0xC in the representative placement.
 * Confirm the child-state writes and LEVEL_08 local bindings.
 */
typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char unknown_00[0x24];
    unsigned int kind;
    char unknown_28[0x1C];
} SpawnEntry;

typedef struct {
    char unknown_00[0x34];
    SpawnEntry *entries;
    unsigned int entryCount;
} SpawnTable;

typedef struct {
    char unknown_00[8];
    Object *owner;
    void *context;
    char unknown_10[0x38];
    unsigned char firstCount;
    unsigned char secondCount;
} State;

typedef struct {
    char unknown_00[0x40];
    Object *first[4];
    Object *second[4];
} Children;

struct Object {
    char unknown_00[0x30];
    Vec3 position;
    char unknown_3c[0x18];
    Children *children;
    State *state;
};

extern SpawnTable *D_002201B0;
extern Object *func_07F9D0(SpawnEntry *entry, unsigned int kind, const void *transform, int limit);
extern void func_1D5D60(Object *obj, Vec3 *point);
extern void func_1D5CD8(char *object, int value);

static __inline__ float DistanceXZ(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;
    return x * x + z * z;
}

Object *func_1D81A8(const void *transform, void *context, Object *owner)
{
    SpawnEntry *entry = 0;
    SpawnTable *table = D_002201B0;
    const unsigned int kind = 0x33948147;
    unsigned int i;
    Object *child;
    Vec3 *position;

    for (i = 0; i < table->entryCount; ++i) {
        if (table->entries[i].kind == kind) {
            entry = &table->entries[i];
            break;
        }
    }
    if (entry == 0)
        return 0;

    child = func_07F9D0(entry, kind, transform, 0xFF);
    position = &child->position;
    func_1D5D60(owner, position);
    func_1D5CD8((char *)owner, (int)child);
    child->state->context = context;
    child->state->owner = owner;

    for (i = 0; i < owner->state->firstCount; ++i) {
        if (DistanceXZ(position, &owner->children->first[i]->position) <= 1.0f)
            goto raise;
    }
    for (i = 0; i < owner->state->secondCount; ++i) {
        if (DistanceXZ(position, &owner->children->second[i]->position) <= 1.0f)
            goto raise;
    }
    return child;

raise:
    position->y += 0.086f;
    return child;
}
