/* USA LEVEL_17.REL:0x16A318, SpawnBuilding initializer. */
typedef struct Vec {
    float x, y, z;
} Vec;

typedef struct Entity Entity;

typedef union Link {
    unsigned int offset;
    Entity *entity;
} Link;

typedef struct SpawnParameters {
    Link targets[5];
    Link optional;
} SpawnParameters;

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

typedef struct State {
    unsigned int team;
    char pad04[8];
    unsigned short slot;
    unsigned char mode, span;
    Entity *owner;
    float timer;
    char pad18[4];
    unsigned char has_target, target_mode;
    char pad1E[0xA];
    int handle;
} State;

struct Entity {
    char pad00[0x40];
    Class *definition;
    unsigned char variant;
    char pad45[0xF];
    SpawnParameters *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct SlotTable {
    char bytes[0x68];
} SlotTable;

extern void *memset(void *, int, unsigned int);
extern unsigned int func_112590(void);
extern void func_16ABE0(void);
extern int func_11D478(unsigned int, unsigned int);
extern int func_074FD0(void *, void *, void *);
extern void func_086898(SlotTable *, unsigned short *, Vec *, Vec *, unsigned int);
extern char *D_001A7EA4;
extern SlotTable D_001CF6F8[2];

static __inline__ int resolve(Link *link)
{
    Entity *entity;

    if (!link->offset)
        return 0;
    entity = (Entity *)(D_001A7EA4 + link->offset);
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

int func_16A318(Entity *object)
{
    State *state;
    SpawnParameters *parameters;
    unsigned int flags, i;
    Vec min, max;

    if (func_112590()) {
        func_16ABE0();
        return -1;
    }
    state = object->state;
    parameters = object->params;
    memset(state, 0, sizeof(*state));
    switch (object->definition->variants[object->variant].id) {
    case 0x6CC61D05U:
        state->team = 0;
        state->has_target = 0;
        break;
    case 0x7339BD7AU:
        state->team = 0;
        state->has_target = 1;
        break;
    case 0xA8A32700U:
        state->has_target = 0;
        state->team = 1;
        break;
    case 0xE998B445U:
        state->has_target = 1;
        state->team = 1;
        break;
    }
    for (i = 0; i < 5; i++)
        resolve(&parameters->targets[i]);
    if (state->has_target && !resolve(&parameters->optional))
        return 0;

    state->handle = func_11D478(state->team, !state->has_target);
    state->target_mode = state->has_target;
    state->owner = object;
    state->mode = 2;
    state->slot = 0xFFFF;
    flags = feature_flags(object);
    if (func_074FD0(&min, &max, state->owner)) {
        int span = max.x - min.x > 8.0f || max.z - min.z > 8.0f;

        state->span = span;
        func_086898(&D_001CF6F8[span], &state->slot, &min, &max, flags);
    }
    state->timer = 125.0f;
    return 1;
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 700/696 bytes and 138 differing words. First difference at +0x4.
 * Recover branch order and record lifetimes for the five relocation slots and the optional link.
 */
