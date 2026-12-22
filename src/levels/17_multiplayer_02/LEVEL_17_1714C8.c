/* RAC5 role
 * Symbol: func_1714C8
 * Name: RefillTrackingSlots
 * Kind: descriptive
 * Subsystem: Weapons / Homing
 * Confidence: medium
 * Behavior: Collects up to 32 objects within 15 units of the caller and
 *   removes those whose flag word fails a mask test, the owner of the tracker,
 *   objects of class 0x9A64B044, and objects of class 0xC7358C6B that
 *   func_037C18 rejects. Each of the five unlocked slots whose mode is 0 with
 *   a target that is gone, or whose mode is neither 0 nor 1, receives mode 0
 *   and the next object of the list, cycling through it. Returns the number of
 *   objects kept.
 * Evidence: func_01A3D8 fills an array of object pointers for a position and
 *   a range, and func_037C18 is the accepted check between two player-linked
 *   objects. What the slots are used for afterwards and the two class hashes
 *   in the gone test are not identified. The slots are filled even when the
 *   list is empty.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x1714C8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x1714C8 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x24];
    unsigned int type;
} Class;

typedef struct {
    int mode;
    Obj *target;
    char pad_08[0x0C];
} Slot;

typedef struct {
    char pad_00[0x59C];
    Obj *obj;
} Owner;

typedef struct {
    Owner *owner;
    Slot slots[5];
    char pad_68[0x1C];
    unsigned char locked[5];
} Tracker;

struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x04];
    Class *cls;
    char pad_44[0x01];
    unsigned char state;
    char pad_46[0x12];
    void *data;
    char pad_5C[0x08];
    unsigned int flags;
};

extern unsigned int func_01A3D8(Obj **out, int max, float *pos, int all_of, int any_of, int none_of, int unk, float range);
extern int func_037C18(const void *actor, const void *other);

static __inline__ int TargetGone(Obj *target)
{
    return (target->flags & 0xE) != 0
        || (target->cls->type == 0x23823240 && target->state >= 3)
        || (target->cls->type == 0x804865E2 && target->state != 3);
}

static __inline__ int SlotAvailable(Slot *slot)
{
    switch (slot->mode) {
    case 0:
        return TargetGone(slot->target);
    case 1:
        return 0;
    }
    return 1;
}

int func_1714C8(Obj *obj)
{
    Obj *found[32];
    Tracker *tracker;
    Obj *target;
    unsigned int count;
    unsigned int i;
    unsigned int slot;
    unsigned int next;

    tracker = (Tracker *)obj->data;
    count = func_01A3D8(found, 0x20, obj->pos, 0x129, 0x101, 6, 1, 15.0f);
    for (i = 0; i < count; i++) {
        target = found[i];
        if ((target->flags & 0x40F) != 1
            || target == tracker->owner->obj
            || (target->cls->type == 0xC7358C6B && func_037C18(*(void **)target->data, obj) == 0)
            || found[i]->cls->type == 0x9A64B044) {
            count--;
            found[i] = found[count];
            i--;
        }
    }
    for (slot = 0, next = 0; slot < 5; slot++) {
        if (tracker->locked[slot] == 0 && SlotAvailable(&tracker->slots[slot])) {
            tracker->slots[slot].mode = 0;
            tracker->slots[slot].target = found[next];
            next++;
            if (next == count) {
                next = 0;
            }
        }
    }
    return count;
}
