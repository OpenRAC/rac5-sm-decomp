/* USA LEVEL_18.REL:0x159368, MegaCannon initializer. */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Entity Entity;

typedef union Link {
    unsigned int offset;
    Entity *entity;
} Link;

typedef struct ClassVariant {
    char pad00[0xC];
    unsigned int feature0, feature1, feature2;
    char pad18[8];
    unsigned int id;
    char pad24[0x10];
} ClassVariant;

typedef struct Class {
    char pad00[4];
    ClassVariant *variants;
    char pad08[0x37];
    unsigned char special;
} Class;

typedef struct Parameters {
    Link required[3];
    Link special[2];
    Link optional;
    int resource;
} Parameters;

typedef struct State {
    char pad00[0x160];
    unsigned short slot;
    unsigned char mode, span;
    Entity *owner;
    char pad168[0x20];
    unsigned char phase, retry;
    char pad18A[0xA];
    float gain;
    char pad198[4];
    int handle;
    char pad1A0[4];
    unsigned char enabled;
    char pad1A5[0x43];
    unsigned char pending;
    char pad1E9[3];
    int timer;
    char pad1F0[0x10];
} State;

struct Entity {
    char pad00[0x40];
    Class *definition;
    unsigned char variant;
    char pad45[0xF];
    Parameters *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[4];
    unsigned int resource;
    char pad70[4];
    short activity;
};

typedef struct SlotTable {
    char bytes[0x68];
} SlotTable;

extern void *memset(void *, int, unsigned int);
extern unsigned int func_111BB8(void);
extern void func_075998(void *);
extern unsigned int func_1140D8(unsigned int);
extern int func_073F50(void *, void *, void *);
extern void func_0857A0(SlotTable *, unsigned short *, Vec *, Vec *, unsigned int);
extern int func_106CB8(unsigned int, int);
extern char *D_001B5D24;
extern SlotTable D_001DE778[2];

static __inline__ int resolve(Link *link)
{
    Entity *entity;

    if (!link->offset)
        return 0;
    entity = (Entity *)(D_001B5D24 + link->offset);
    if (!entity->definition) {
        link->entity = 0;
        return 0;
    }
    link->entity = entity;
    return 1;
}

static __inline__ unsigned int feature_flags(Entity *object)
{
    unsigned int bits = (object->flags & 0x1420) | 1;
    ClassVariant *variant = object->definition->variants + object->variant;

    if (variant->feature0)
        bits |= 0x80;
    if (variant->feature1)
        bits |= 0x100;
    if (variant->feature2)
        bits |= 0x200;
    if (object->definition->special == 1)
        bits |= 0x800;
    if (object->flags & 8)
        bits |= 0x400;
    return bits;
}

static __inline__ int resolve_required_offset(Link *link)
{
    unsigned int offset = link->offset;

    if (offset)
        link->entity = (Entity *)(D_001B5D24 + offset);
    return offset != 0;
}

int func_159368(Entity *object)
{
    Parameters *parameters = object->params;
    State *state = object->state;
    unsigned int flags, i;
    Vec min, max;

    if (!resolve_required_offset(&parameters->special[0]))
        return 0;
    if (!resolve_required_offset(&parameters->special[1]))
        return 0;
    if (func_111BB8() == 2) {
        func_075998(parameters->special[0].entity);
        func_075998(parameters->special[1].entity);
        return -1;
    }
    if (!resolve(&parameters->optional))
        return 0;
    for (i = 0; i < 3; ++i)
        if (!resolve(&parameters->required[i]))
            return 0;

    memset(state, 0, sizeof(*state));
    object->resource = func_1140D8((unsigned char)parameters->resource);
    state->owner = object;
    state->mode = 2;
    state->slot = 0xFFFF;
    flags = feature_flags(object);
    if (func_073F50(&min, &max, state->owner)) {
        int span = max.x - min.x > 8.0f || max.z - min.z > 8.0f;

        state->span = span;
        func_0857A0(&D_001DE778[span], &state->slot, &min, &max, flags);
    }
    state->gain = 1.0f;
    state->handle = func_106CB8(0x39, 8);
    state->phase = 3;
    state->retry = 0xFF;
    state->timer = 0;
    state->enabled = 0;
    state->pending = 0;
    object->activity = -2;
    return 1;
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 672/692 bytes and 162 differing words. First difference at +0x24.
 * Recover the order and lifetimes for the required and definition-checked link groups.
 */
