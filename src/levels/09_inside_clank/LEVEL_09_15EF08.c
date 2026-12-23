/* RAC5 role
 * Symbol: func_15EF08
 * Name: AcquireClassTarget
 * Kind: descriptive
 * Subsystem: Moby / Target slots
 * Confidence: medium
 * Behavior: Returns 8 when the owner's configuration is not active.
 *   Otherwise it walks the slots of the configured group, up to the number of
 *   filled slots, to the first object whose class key is 0xB2D1DADA. When that
 *   object is not in state 13 or 11 and its byte at 0xAD is 0, it becomes the
 *   target and the result is 7; in all other cases the result is 8.
 * Evidence: The group has twelve slots of 28 bytes with the object pointer
 *   first, and the filled ones are counted again before every step. The target
 *   is stored at 0x30 of the owner's state. What the class key, the two states
 *   and the byte at 0xAD mean, and who reads the results 7 and 8, is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x15EF08; one complete USA placement
 */

/* LEVEL_09.REL:0x15EF08 */
typedef struct Actor {
    char pad00[0xAD];
    unsigned char hidden;
} Actor;

typedef struct Class {
    char pad00[0x24];
    unsigned int key;
} Class;

typedef struct Object {
    char pad00[0x40];
    Class *cls;
    char pad44;
    unsigned char state;
    char pad46[0x12];
    Actor *actor;
} Object;

typedef struct Slot {
    Object *object;
    char pad04[0x18];
} Slot;

typedef struct Group {
    char pad00[0x58];
    Slot *slots;
} Group;

typedef struct Config {
    char pad00[0x2C];
    Group *group;
    char pad30[0xC];
    unsigned char active;
} Config;

typedef struct State {
    char pad00[0x30];
    Object *target;
} State;

typedef struct Owner {
    char pad00[0x54];
    Config *config;
    State *state;
} Owner;

static __inline__ unsigned int CountObjects(Group *group)
{
    unsigned int count = 0;
    Slot *slot = group->slots;
    Slot *end = slot + 12;

    do {
        if (slot->object != 0)
            count++;
        slot++;
    } while (slot < end);
    return count;
}

static __inline__ Slot *GetSlot(Group *group, unsigned int index)
{
    return &group->slots[index];
}

static __inline__ int IsAvailable(Object *object)
{
    Actor *actor = object->actor;

    if (object->state == 13 || object->state == 11)
        return 0;
    return actor->hidden == 0;
}

unsigned char func_15EF08(Owner *owner)
{
    Config *config = owner->config;
    State *state = owner->state;
    Object *object;
    unsigned int i;
    int found;

    if (config->active == 0)
        return 8;
    found = 0;
    for (i = 0; i < CountObjects(config->group); i++) {
        object = GetSlot(config->group, i)->object;
        if (object != 0 && object->cls->key == 0xB2D1DADA) {
            if ((unsigned char)IsAvailable(object)) {
                state->target = object;
                found = 1;
            }
            break;
        }
    }
    return found ? 7 : 8;
}
