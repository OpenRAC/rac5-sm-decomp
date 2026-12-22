/* RAC5 role
 * Symbol: func_19D280
 * Name: ActivateStatue
 * Kind: descriptive
 * Subsystem: Moby / Statue
 * Confidence: high
 * Behavior: Activates a statue. It resolves the offsets of the two linked
 *   objects and returns 0 when one is missing. It stores the object class
 *   record with key 0xF44DD93F, saves the matrix of the statue and its up
 *   vector, and clears two words of the state. When a progress bit is already
 *   set, it copies the matrix of the linked source object. Last it files the
 *   bounds of the statue in one of two collision grids and returns 1.
 * Evidence: The function is the activate slot of the class Lvl07Statue. The
 *   class search walks the 0x44-byte records of D_0021B090 like the search in
 *   LEVEL_07:0x0576F0. func_027810 tests bit 2 of record 0x32, func_083F28
 *   computes the bounds and func_0970F8 inserts them in the grid. The meaning
 *   of the progress bit is inferred.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19D280; one complete USA placement
 */

/* LEVEL_07.REL:0x19D280 */
typedef struct Object Object;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Matrix {
    Vec4 side;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[0x34 - 0x18];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Link {
    unsigned int next_00;
    unsigned int source_04;
} Link;

typedef struct State {
    unsigned short index_00;
    unsigned char kind_02;
    unsigned char region_03;
    Object *owner_04;
    Matrix matrix_08;
    Vec3 up_48;
    int word_54;
    int word_58;
} State;

struct Object {
    Matrix matrix_00;
    Class *class_40;
    unsigned char variant_44;
    char pad_45[0x54 - 0x45];
    Link *link_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x78 - 0x68];
    unsigned int low_78 : 16;
    unsigned int mode_78 : 4;
    unsigned int high_78 : 12;
};

typedef struct ObjectClass {
    char pad_00[0x24];
    int signature_24;
    char pad_28[0x44 - 0x28];
} ObjectClass;

typedef struct Catalog {
    char pad_00[0x34];
    ObjectClass *entries_34;
    unsigned int count_38;
} Catalog;

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern Catalog *D_0021B090;
extern unsigned int D_0021B094;
extern struct {
    ObjectClass *found;
} D_0021D094;
extern Grid D_00244FF8[];

extern unsigned int func_027810(int index, unsigned int bit);
extern int func_083F28(void *low, void *high, void *object);
extern void func_0970F8(Grid *grid, State *state, Vec4 *low, Vec4 *high, unsigned int flags);

static inline int ResolveObject(unsigned int *slot)
{
    unsigned int offset = *slot;
    Object *target;

    if (offset == 0)
        return 0;
    target = (Object *)(D_0021B094 + offset);
    if (target->class_40 == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)target;
    return 1;
}

static inline ObjectClass *FindClass(int signature)
{
    unsigned int i;

    for (i = 0; i < D_0021B090->count_38; i++) {
        if (D_0021B090->entries_34[i].signature_24 == signature)
            return &D_0021B090->entries_34[i];
    }
    return 0;
}

static inline void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->side.x = s->side.x;
    d->side.y = s->side.y;
    d->side.z = s->side.z;
    d->side.w = s->side.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->position.x = s->position.x;
    d->position.y = s->position.y;
    d->position.z = s->position.z;
    d->position.w = s->position.w;
}

static inline unsigned int GetFlag(const Object *object, int bit)
{
    return (object->flags_64 >> bit) & 1;
}

static inline unsigned int GetRegionFlags(const Object *object)
{
    const Variant *variant = &object->class_40->variants_04[object->variant_44];
    unsigned int flags = (object->flags_64 & 0x1420) | 1 | (variant->word_0C ? 0x80 : 0);

    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->class_40->kind_3F == 1)
        flags |= 0x800;
    if (GetFlag(object, 3))
        flags |= 0x400;
    return flags;
}

static inline void InitLink(State *state, Object *owner)
{
    state->owner_04 = owner;
    state->kind_02 = 2;
    state->index_00 = 0xFFFF;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void InsertLink(State *state, unsigned int flags)
{
    Vec4 low;
    Vec4 high;
    int wide;

    if (func_083F28(&low, &high, state->owner_04)) {
        wide = SelectGrid(high.x - low.x, high.z - low.z);
        state->region_03 = wide;
        func_0970F8(&D_00244FF8[wide], state, &low, &high, flags);
    }
}

int func_19D280(Object *object)
{
    Link *link = object->link_54;
    State *state = object->state_58;

    object->mode_78 = 2;
    if (!ResolveObject(&link->source_04))
        return 0;
    if (!ResolveObject(&link->next_00))
        return 0;
    D_0021D094.found = FindClass(0xF44DD93F);
    CopyMatrix(&state->matrix_08, &object->matrix_00);
    Copy3(&state->up_48, (Vec3 *)&object->matrix_00.up);
    state->word_54 = 0;
    state->word_58 = 0;
    if (func_027810(0x32, 2)) {
        object->flags_64 |= 0x10;
        CopyMatrix(&object->matrix_00, &((Object *)link->source_04)->matrix_00);
    }
    InitLink(state, object);
    InsertLink(state, GetRegionFlags(object));
    return 1;
}
