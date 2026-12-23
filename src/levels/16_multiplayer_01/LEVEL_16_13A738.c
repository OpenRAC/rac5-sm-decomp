/* RAC5 role
 * Symbol: func_13A738
 * Name: ActivateMultiplayerCrankedObject
 * Kind: descriptive
 * Subsystem: Moby / Cranked object
 * Confidence: high
 * Behavior: Activates a cranked object in a multiplayer level. It resolves
 *   the offsets of its two linked objects and finds the definition of its
 *   variant in a table of nine records, returning 0 when the first link or the
 *   definition is missing. In a running match it returns -1 for one kind of
 *   definition and otherwise puts the object in its raised position. It then
 *   sets an icon for two variants, looks up three sounds, files its bounds in
 *   a collision grid and returns 1.
 * Evidence: The class callback table names the address
 *   CrankedObject::activate, and the single player function at
 *   LEVEL_01:0x15E100 has the same structure. func_106E98 looks a sound up by
 *   signature and func_086158 inserts the bounds in a grid of D_001DE3F8. That
 *   func_112E00 tells a running match, and that the word at 0x6C is an icon,
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x13A738; one complete USA placement
 */

/* LEVEL_16.REL:0x13A738 */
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
    char pad_68[4];
    unsigned int icon_6C;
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

extern unsigned int D_001B48A4;
extern const Definition D_001D24D0[9];
extern Grid D_001DE3F8[];

extern unsigned int func_112E00(void);
extern unsigned int func_115338(unsigned int index);
extern void *func_106E98(unsigned int signature);
extern int func_0748A0(void *low, void *high, void *object);
extern void func_086158(Grid *grid, Link *link, Vec4 *low, Vec4 *high, unsigned int flags);

static inline int ResolveObject(unsigned int *slot)
{
    unsigned int offset = *slot;
    Object *target;

    if (offset == 0)
        return 0;
    target = (Object *)(D_001B48A4 + offset);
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

    if (func_0748A0(&low, &high, link->owner_10)) {
        wide = SelectGrid(high.x - low.x, high.z - low.z);
        link->region_0F = wide;
        func_086158(&D_001DE3F8[wide], link, &low, &high, flags);
    }
}

int func_13A738(Object *object)
{
    State *state = object->state_58;
    Config *config = object->config_54;
    unsigned int variant_id;
    unsigned int i;

    state->active_00 = 0;
    if (!ResolveObject(&config->primary_00))
        return 0;
    ResolveObject(&config->secondary_20);
    state->timer_1C = 0;

    variant_id = object->class_40->variants_04[object->variant_44].variant_id_20;
    object->definition_46 = 0xFF;
    for (i = 0; i < 9; i++) {
        if (D_001D24D0[i].variant_id_00 == variant_id) {
            object->definition_46 = i;
            break;
        }
    }
    if (object->definition_46 == 0xFF)
        return 0;

    if (func_112E00()) {
        if (D_001D24D0[object->definition_46].only_unraised_18)
            return -1;
        object->mode_45 = 3;
        object->position_30.y += D_001D24D0[object->definition_46].raised_y_08;
    }
    if (variant_id == 0x1D97B38F)
        object->icon_6C = func_115338(0);
    else if (variant_id == 0xA5BF1C90)
        object->icon_6C = func_115338(1);

    config->sounds_10[0] = func_106E98(D_001D24D0[object->definition_46].primary_sound_20);
    config->sounds_10[1] = func_106E98(D_001D24D0[object->definition_46].alternate_sound_1C);
    config->sounds_10[2] = func_106E98(D_001D24D0[object->definition_46].stop_sound_24);

    InitLink(&state->link_04, object);
    InsertLink(&state->link_04, GetRegionFlags(object) | D_001D24D0[object->definition_46].region_flags_34);
    return 1;
}
