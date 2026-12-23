/* RAC5 role
 * Symbol: func_173420
 * Name: PickShockSoldierTarget
 * Kind: descriptive
 * Subsystem: Dreamtime / Enemy groups
 * Confidence: medium
 * Behavior: Searches the twelve-slot group named by the object's
 *   configuration for the first member of class 0x2BD88B60. When that member
 *   is not in mode 13 or 15 and a byte of its state is clear, stores it as the
 *   target and returns 7. Returns 8 when the configuration is disabled, no
 *   such member exists or the member is not usable.
 * Evidence: config/levels/class_callbacks.tsv gives the class number
 *   0x2BD88B60 to ShockSoldier02 in LEVEL_07. The loop bound is the number of
 *   used slots, counted again for every step. The meaning of the results 7 and
 *   8, of the two excluded modes and of the byte at 0xAB of the member's state
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x173420; one complete USA placement
 */

/* LEVEL_07.REL:0x173420 */
typedef struct {
    char pad00[0x24];
    int kind;
} Class;

typedef struct {
    char pad00[0xAB];
    unsigned char blocked;
} EntityState;

typedef struct {
    char pad00[0x40];
    Class *type;
    char pad44;
    unsigned char mode;
    char pad46[0x12];
    EntityState *state;
} Entity;

typedef struct {
    Entity *entity;
    char pad04[0x18];
} Slot;

typedef struct {
    char pad00[0x58];
    Slot *slots;
} Group;

typedef struct {
    char pad00[0x2C];
    Group *group;
    char pad30[0x10];
    unsigned char enabled;
} Config;

typedef struct {
    char pad00[0x30];
    Entity *target;
} State;

typedef struct {
    char pad00[0x54];
    Config *config;
    State *state;
} Object;

static __inline__ unsigned int CountMembers(Group *group)
{
    unsigned int count = 0;
    Slot *slot = group->slots;
    Slot *end = slot + 12;

    do {
        if (slot->entity != 0)
            count++;
        slot++;
    } while (slot < end);
    return count;
}

static __inline__ Slot *GetSlot(Group *group, unsigned int index)
{
    return &group->slots[index];
}

static __inline__ unsigned char IsUsable(Entity *entity)
{
    EntityState *state = entity->state;

    if (entity->mode == 15 || entity->mode == 13)
        return 0;
    return !state->blocked;
}

unsigned char func_173420(Object *object)
{
    Config *config = object->config;
    State *state = object->state;
    unsigned int i;
    int found;

    if (!config->enabled)
        return 8;
    found = 0;
    for (i = 0; i < CountMembers(config->group); i++) {
        Slot *slot = GetSlot(config->group, i);
        Entity *entity = slot->entity;

        if (entity != 0 && entity->type->kind == 0x2BD88B60) {
            if (IsUsable(entity)) {
                state->target = entity;
                found = 1;
            }
            break;
        }
    }
    return found ? 7 : 8;
}
