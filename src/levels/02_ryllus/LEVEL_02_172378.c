/* RAC5 role
 * Symbol: func_172378
 * Name: ActivateCrankedObject
 * Kind: descriptive
 * Subsystem: Moby / Cranked object
 * Confidence: high
 * Behavior: Activates a cranked object. It resolves the offsets of its two
 *   linked objects, finds the definition of its variant in a table of nine
 *   records and returns 0 when the first link or the definition is missing.
 *   When a linked object is already in the finished list it moves the object
 *   to its raised position and sets mode 3. It then looks up its three sounds,
 *   files its bounds in one of two collision grids by size and returns 1.
 * Evidence: The function is the activate slot of the class CrankedObject.
 *   func_028ED8 searches the saved instance list, func_130418 looks a sound up
 *   by signature, func_088610 computes the bounds and func_09BC40 inserts them
 *   in the grid of D_00246BF8. Objects wider or deeper than 8 units use the
 *   second grid.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x172378; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x172378 */
typedef struct Object Object;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Variant {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[8];
    unsigned int variant_id_20;
    char pad_24[0x34 - 0x24];
} Variant;

typedef struct Class {
    char pad_00[4];
    Variant *variants_04;
    char pad_08[0x37];
    unsigned char kind_3F;
} Class;

typedef struct Config {
    unsigned int primary_00;
    char pad_04[0xC];
    void *sounds_10[3];
    char pad_1C[4];
    unsigned int secondary_20;
} Config;

typedef struct Link {
    struct Link *next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char region_0F;
    Object *owner_10;
    struct Link *previous_14;
} Link;

typedef struct State {
    unsigned int active_00;
    Link link_04;
    unsigned int timer_1C;
} State;

struct Object {
    char pad_00[0x30];
    Vec4 position_30;
    Class *class_40;
    unsigned char variant_44;
    unsigned char mode_45;
    unsigned char definition_46;
    char pad_47[0xD];
    Config *config_54;
    State *state_58;
    int instance_id_5C;
    char pad_60[4];
    unsigned int flags_64;
};

typedef struct Definition {
    unsigned int variant_id_00;
    char pad_04[4];
    float raised_y_08;
    char pad_0C[0xC];
    unsigned char only_unraised_18;
    char pad_19[3];
    unsigned int alternate_sound_1C;
    unsigned int primary_sound_20;
    unsigned int stop_sound_24;
    char pad_28[0xC];
    unsigned int region_flags_34;
    char pad_38[4];
} Definition;

typedef struct Grid {
    char bytes[0x68];
} Grid;

extern unsigned int D_0021BD54;
extern const Definition D_00235E90[9];
extern Grid D_00246BF8[];

extern int func_028ED8(int instance_id);
extern void *func_130418(unsigned int signature);
extern int func_088610(void *low, void *high, void *object);
extern void func_09BC40(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);

static inline int ResolveObject(unsigned int *slot)
{
    unsigned int offset = *slot;
    Object *target;

    if (offset == 0)
        return 0;
    target = (Object *)(D_0021BD54 + offset);
    if (target->class_40 == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)target;
    return 1;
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

static inline void InitLink(Link *link, Object *owner)
{
    link->owner_10 = owner;
    link->kind_0E = 2;
    link->previous_14 = 0;
    link->next_00 = 0;
}

static inline int SelectGrid(float width, float depth)
{
    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static inline void InsertLink(Link *link, unsigned int flags)
{
    Vec4 low;
    Vec4 high;
    int wide;

    if (func_088610(&low, &high, link->owner_10)) {
        wide = SelectGrid(high.x - low.x, high.z - low.z);
        link->region_0F = wide;
        func_09BC40(&D_00246BF8[wide], link, &low, &high, flags);
    }
}

int func_172378(Object *object)
{
    State *state = object->state_58;
    Config *config = object->config_54;
    unsigned int variant_id;
    unsigned int i;
    unsigned int j;

    state->active_00 = 0;
    if (!ResolveObject(&config->primary_00))
        return 0;
    ResolveObject(&config->secondary_20);
    state->timer_1C = 0;

    variant_id = object->class_40->variants_04[object->variant_44].variant_id_20;
    object->definition_46 = 0xFF;
    for (i = 0; i < 9; i++) {
        if (D_00235E90[i].variant_id_00 == variant_id) {
            object->definition_46 = i;
            break;
        }
    }
    if (object->definition_46 == 0xFF)
        return 0;

    {
        Object *links[2] = {(Object *)config->primary_00, (Object *)config->secondary_20};

        for (j = 0; j < 2; j++) {
            if (links[j] != 0 && func_028ED8(links[j]->instance_id_5C)) {
                if (D_00235E90[object->definition_46].only_unraised_18)
                    return 0;
                object->mode_45 = 3;
                object->position_30.y += D_00235E90[object->definition_46].raised_y_08;
            }
        }
    }

    config->sounds_10[0] = func_130418(D_00235E90[object->definition_46].primary_sound_20);
    config->sounds_10[1] = func_130418(D_00235E90[object->definition_46].alternate_sound_1C);
    config->sounds_10[2] = func_130418(D_00235E90[object->definition_46].stop_sound_24);

    InitLink(&state->link_04, object);
    InsertLink(&state->link_04, GetRegionFlags(object) | D_00235E90[object->definition_46].region_flags_34);
    return 1;
}
