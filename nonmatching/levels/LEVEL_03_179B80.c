/* USA LEVEL_03.REL:0x179B80. Resolves the setup references and allocates
 * one of two effect records using the object's bounds and attributes.
 * Pinned GNU EE emits 588 of 584 bytes and first differs at the entry.
 * Reopen with the shared callback ABI and the split live ranges of the setup references and bounds.
 */
typedef struct Object Object;

typedef union {
    unsigned int offset;
    Object *object;
} ObjectReference;

typedef struct {
    ObjectReference first;
    ObjectReference second;
    ObjectReference required_if_present;
    unsigned int bit;
    ObjectReference optional;
} Setup;

typedef struct {
    unsigned short handle;
    unsigned char state;
    unsigned char pool;
    Object *owner;
    char unknown_08[0x40];
    unsigned int field_48;
    unsigned int field_4C;
    unsigned char selected;
} Slot;

typedef struct {
    char unknown[0xC];
    void *option_0C;
    void *option_10;
    void *option_14;
    char unknown_18[0x1C];
} ModelEntry;

typedef struct {
    char unknown_00[4];
    ModelEntry *entries;
    char unknown_08[0x37];
    unsigned char field_3F;
} Model;

struct Object {
    char unknown_00[0x40];
    Model *model;
    unsigned char model_index;
    char unknown_45[0xF];
    Setup *setup;
    Slot *slot;
    char unknown_5C[8];
    unsigned int flags;
    char unknown_68[0xF];
    unsigned char timer;
};

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern char *D_0021F414;
extern unsigned char D_0020E7EC;
extern char D_0024A578[];
extern unsigned int func_027408(int index, unsigned int bit);
extern int func_081B70(void *low, void *high, void *object);
extern void func_094EA0(char *pool, Slot *slot, Vec4 *low, Vec4 *high,
                        unsigned int flags);

static __inline__ Object *resolve_reference(unsigned int offset)
{
    return (Object *)(D_0021F414 + offset);
}

static __inline__ int resolve_required(ObjectReference *reference)
{
    unsigned int offset = reference->offset;

    if (offset == 0) {
        return 0;
    }
    reference->object = resolve_reference(offset);
    return 1;
}

static __inline__ int resolve_model_reference(ObjectReference *reference)
{
    unsigned int offset = reference->offset;
    Object *object;

    if (offset == 0) {
        return 1;
    }
    object = resolve_reference(offset);
    if (object->model == 0) {
        reference->object = 0;
        return 0;
    }
    reference->object = object;
    return 1;
}

int func_179B80(Object *object)
{
    Setup *setup = object->setup;
    unsigned int bit = setup->bit - 1;
    Slot *slot;
    ModelEntry *model_entry;
    unsigned int flags;
    unsigned int pool;
    Vec4 low;
    Vec4 high;

    if (bit >= 11) {
        return 0;
    }
    setup->bit = bit;
    if (!resolve_required(&setup->first)) {
        return 0;
    }
    if (!resolve_required(&setup->second)) {
        return 0;
    }
    if (!resolve_model_reference(&setup->required_if_present)) {
        return 0;
    }
    resolve_model_reference(&setup->optional);

    slot = object->slot;
    if (D_0020E7EC != 0) {
        slot->field_4C = 0;
        slot->field_48 = 0;
        slot->selected = func_027408(0x4E, (unsigned char)setup->bit) != 0;
    }
    slot->state = 2;
    slot->handle = 0xFFFF;
    slot->owner = object;

    model_entry = &object->model->entries[object->model_index];
    flags = (object->flags & 0x1420) | 0x1;
    if (model_entry->option_0C != 0) {
        flags |= 0x80;
    }
    if (model_entry->option_10 != 0) {
        flags |= 0x100;
    }
    if (model_entry->option_14 != 0) {
        flags |= 0x200;
    }
    if (object->model->field_3F == 1) {
        flags |= 0x800;
    }
    if ((object->flags & 8) != 0) {
        flags |= 0x400;
    }
    if (func_081B70(&low, &high, object) == 0) {
        return 0;
    }

    pool = 8.0f < high.x - low.x || 8.0f < high.z - low.z;
    slot->pool = pool;
    func_094EA0(D_0024A578 + pool * 0x68, slot, &low, &high, flags);
    object->timer = 50;
    return 1;
}
