/* RAC5 role
 * Symbol: func_0F54E8
 * Name: AssignObjectSlots
 * Kind: inferred
 * Subsystem: Resources / Slot table
 * Confidence: medium
 * Behavior: Enters all objects of one handler type in a table of 1024 slots.
 *   The object group is found by the key of the handler. For each object the
 *   handler returns a number: from 2 upwards it is the slot itself, and an
 *   empty slot gets the id, the object and the type; below 2 the slot with the
 *   id of the object is searched and, when it is empty, gets the object and
 *   the type. Returns nothing.
 * Evidence: The caller fills the ids of the same table, calls this function
 *   for five types and then runs the init function of the handler for every
 *   slot that has a type. D_0015B710 is the group table and D_0016F368 the
 *   handler table. The purpose of the slots is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0F54E8, LEVEL_21.REL + 0x0F54E8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0F54E8 */
typedef struct {
    char pad00[0x5C];
    int id;
    char pad60[0x20];
} Object;

typedef struct {
    int id;
    int type;
    Object *object;
} Slot;

typedef struct {
    unsigned int key;
    void (*init)(int, void *);
    int (*index)(Object *);
} Handler;

typedef struct {
    char pad00[0xC];
    Object *objects;
    char pad10[0x14];
    unsigned int key;
    char pad28[8];
    int count;
    char pad34[0x10];
} Group;

typedef struct {
    char pad00[0x34];
    Group *groups;
    unsigned int count;
} Table;

extern Table *D_0015B710;
extern Handler D_0016F368[5];

static __inline__ Group *FindGroup(Table *table, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->groups[i].key == key)
            return &table->groups[i];
    }
    return 0;
}

static __inline__ void Attach(Slot *slots, Slot *end, Object *object, int type)
{
    int id = object->id;
    Slot *slot = slots;

    while (slot != end) {
        if (slot->id == id) {
            if (slot->object == 0) {
                slot->object = object;
                slot->type = type;
            }
            break;
        }
        slot++;
    }
}

void func_0F54E8(Slot *slots, int type)
{
    Group *group = FindGroup(D_0015B710, D_0016F368[type].key);
    Object *object;
    Object *end;
    Slot *last;

    if (group == 0)
        return;
    object = group->objects;
    end = object + group->count;
    last = slots + 0x400;
    for (; object != end; object++) {
        Handler *handler = &D_0016F368[type];
        int index = handler->index(object);

        if (index >= 2) {
            Slot *slot = &slots[index];

            if (slot->object == 0) {
                slot->id = object->id;
                slot->object = object;
                slot->type = type;
            }
        } else {
            Attach(slots, last, object, type);
        }
    }
}
