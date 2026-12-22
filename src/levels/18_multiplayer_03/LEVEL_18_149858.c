/* RAC5 role
 * Symbol: func_149858
 * Name: BeginSlotRemoval
 * Kind: descriptive
 * Subsystem: Moby / Group slots
 * Confidence: medium
 * Behavior: Starts the removal of the object in one slot of a group. It
 *   stores the object in the removal record with the same index, clears flag 1
 *   and flags 2 and 4 of the object and lowers the matching use counter of its
 *   draw record when the flag was set, sets flag 0x20, and marks the record
 *   active with a start value from the global D_001BEEB8. Then func_0163A8
 *   refreshes a copy for the object and func_1494E8 frees the slot.
 * Evidence: The slots are 0x1C bytes and the removal records at 0x180 are
 *   0x14 bytes in the table at 0x58 of the owner. func_1494E8 clears the slot
 *   flag and lowers the slot count, and the slot walk skips a slot whose word
 *   at 0x188 is set. That the float is a duration, and what the two draw
 *   counters count, is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x149858; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x149858 */
typedef struct DrawInfo {
    char pad00[0x40];
    unsigned short first_count;
    unsigned short second_count;
} DrawInfo;

typedef struct Object {
    char pad00[0x40];
    DrawInfo *draw;
    char pad44[0x20];
    int flags;
} Object;

typedef struct Slot {
    Object *object;
    char pad04[0x18];
} Slot;

typedef struct Removal {
    Object *object;
    float time;
    int active;
    char pad0C[8];
} Removal;

typedef struct SlotTable {
    Slot slots[12];
    void *probes[12];
    Removal removals[12];
} SlotTable;

typedef struct Owner {
    char pad00[0x58];
    SlotTable *table;
} Owner;

extern struct {
    float value;
} D_001BEEB8;

extern void func_0163A8(Object *object);
extern void func_1494E8(Owner *owner, int index);

static inline void LeaveFirstMode(Object *object)
{
    if (object->flags & 1) {
        if (object->draw)
            object->draw->first_count--;
    }
    object->flags &= ~1;
}

static inline void LeaveSecondMode(Object *object)
{
    if (object->flags & 6) {
        if (object->draw)
            object->draw->second_count--;
    }
    object->flags &= ~6;
}

void func_149858(Owner *owner, int index)
{
    SlotTable *table = owner->table;

    table->removals[index].object = table->slots[index].object;
    LeaveFirstMode(table->removals[index].object);
    LeaveSecondMode(table->removals[index].object);
    table->removals[index].object->flags |= 0x20;
    table->removals[index].active = 1;
    table->removals[index].time = D_001BEEB8.value;
    func_0163A8(table->removals[index].object);
    func_1494E8(owner, index);
}
