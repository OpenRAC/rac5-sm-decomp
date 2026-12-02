/* USA LEVEL_01.REL:0x15E100, retained C attempt.
 * Initializes a CrankedObject and registers its linked bounds.
 * pinned / gnu-ee-trial, -O2 -G0.
 * Linked 844 of 856 bytes, 175 differing words, first at +0x1C.
 * Reopen with a measured form for the two-link snapshot and
 * independent placement references for the bounds and sound tables.
 */
typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xC];
    int word_0C;
    int word_10;
    int word_14;
    char pad_18[8];
    unsigned int variant_id;
    char pad_24[0x10];
} Variant;

typedef struct {
    char pad_00[4];
    Variant *variants;
    char pad_08[0x37];
    unsigned char kind;
} Class;

typedef struct {
    unsigned int primary;
    char pad_04[0xC];
    int sounds[3];
    char pad_1C[4];
    unsigned int secondary;
} CrankConfig;

typedef struct RegionLink {
    struct RegionLink *next;
    char pad_04[0xA];
    unsigned char kind, region;
    Object *owner;
    struct RegionLink *previous;
} RegionLink;

typedef struct {
    unsigned int active;
    RegionLink link;
    unsigned int timer;
} CrankState;

struct Object {
    char pad_00[0x30];
    Vec4 position;
    Class *type;
    unsigned char variant, mode, definition;
    char pad_47[0xD];
    CrankConfig *config;
    CrankState *state;
    int instance_id;
    char pad_60[4];
    unsigned int flags;
};

typedef struct {
    unsigned int variant_id;
    char pad_04[4];
    float raised_y;
    char pad_0C[0xC];
    unsigned char only_unraised;
    char pad_19[3];
    unsigned int alternate_sound, primary_sound, stop_sound;
    char pad_28[0xC];
    unsigned int region_flags;
    char pad_38[4];
} CrankDefinition;

typedef struct {
    char bytes[0x68];
} RegionPool;

extern unsigned int D_00206D94;
extern CrankDefinition D_0021F040[];
extern RegionPool D_0022F6F8[];
extern int func_0286F0(int);
extern int func_12A068(unsigned int);
extern int func_081D90(void *, void *, void *);
extern void func_095570(RegionPool *, RegionLink *, Vec4 *, Vec4 *, unsigned int);

static inline int relocate_object(unsigned int *slot)
{
    unsigned int offset = *slot;
    Object *target;

    if (offset == 0)
        return 0;
    target = (Object *)(D_00206D94 + offset);
    if (target->type == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (unsigned int)target;
    return 1;
}

int func_15E100(Object *object)
{
    CrankState *state = object->state;
    CrankConfig *config = object->config;
    RegionLink *link;
    Vec4 lo, hi;
    unsigned int variant_id, flags, wide;
    unsigned int i;
    Variant *variant;
    struct {
        Object *objects[2];
    } links, resolved;

    state->active = 0;
    if (!relocate_object(&config->primary))
        return 0;
    relocate_object(&config->secondary);
    state->timer = 0;

    variant_id = object->type->variants[object->variant].variant_id;
    object->definition = 0xFF;
    for (i = 0; i < 9; ++i) {
        if (D_0021F040[i].variant_id == variant_id) {
            object->definition = i;
            break;
        }
    }
    if (object->definition == 0xFF)
        return 0;

    resolved.objects[0] = (Object *)config->primary;
    resolved.objects[1] = (Object *)config->secondary;
    links = resolved;
    for (i = 0; i < 2; ++i) {
        if (links.objects[i] != 0 && func_0286F0(links.objects[i]->instance_id)) {
            if (D_0021F040[object->definition].only_unraised)
                return 0;
            object->mode = 3;
            object->position.y += D_0021F040[object->definition].raised_y;
        }
    }

    config->sounds[0] = func_12A068(D_0021F040[object->definition].primary_sound);
    config->sounds[1] = func_12A068(D_0021F040[object->definition].alternate_sound);
    config->sounds[2] = func_12A068(D_0021F040[object->definition].stop_sound);

    link = &state->link;
    link->owner = object;
    link->kind = 2;
    link->previous = 0;
    link->next = 0;
    variant = &object->type->variants[object->variant];
    flags = (object->flags & 0x1420) | 1;
    if (variant->word_0C)
        flags |= 0x80;
    if (variant->word_10)
        flags |= 0x100;
    if (variant->word_14)
        flags |= 0x200;
    if (object->type->kind == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    flags |= D_0021F040[object->definition].region_flags;
    if (func_081D90(&lo, &hi, link->owner)) {
        wide = 8.0f < hi.x - lo.x || 8.0f < hi.z - lo.z;
        link->region = wide;
        func_095570(&D_0022F6F8[wide], link, &lo, &hi, flags);
    }
    return 1;
}
