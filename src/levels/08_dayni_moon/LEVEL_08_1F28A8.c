/* RAC5 role
 * Symbol: func_1F28A8
 * Name: RefillSwarmTargets
 * Kind: descriptive
 * Subsystem: Actors / Targeting
 * Confidence: medium
 * Behavior: Collects up to 32 objects within 15 units of the object's
 *   position, then removes those whose flag bits do not match and the one
 *   object the owner excludes. Each of the five unlocked target slots whose
 *   kind is not 1 and whose object is no longer usable receives the next
 *   collected object, starting again at the first one when the list ends.
 *   Returns the number of objects left in the list.
 * Evidence: func_01CD60 fills the object array and returns its length, and
 *   an object counts as gone when a flag in 0xE is set or when its class key
 *   is 0x23823240 or 0x804865E2 in certain modes. When the list is empty the
 *   slots still read its first entry, as the original does; the names of the
 *   two class keys are still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F28A8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1F28A8 */
typedef struct Class {
    char pad_00[0x24];
    unsigned int key_24;
} Class;

typedef struct Object {
    char pad_00[0x40];
    Class *class_40;
    unsigned char part_44;
    unsigned char mode_45;
    char pad_46[0x64 - 0x46];
    unsigned int flags_64;
} Object;

typedef struct Owner {
    char pad_00[0x59C];
    Object *excluded_59C;
} Owner;

typedef struct TargetSlot {
    int kind_00;
    Object *object_04;
    int pad_08[3];
} TargetSlot;

typedef struct Holder {
    Owner *owner_00;
    TargetSlot slots_04[5];
    char pad_68[0x84 - 0x68];
    unsigned char locked_84[5];
} Holder;

typedef struct Self {
    char pad_00[0x30];
    float position_30[3];
    char pad_3C[0x58 - 0x3C];
    Holder *holder_58;
} Self;

extern unsigned int func_01CD60(Object **out, int capacity, float *position, int set, int clear, int mode, int kind, float radius);

static __inline__ int IsGone(Object *object)
{
    int gone = 0;

    if ((object->flags_64 & 0xE) != 0 || (object->class_40->key_24 == 0x23823240 && object->mode_45 >= 3)
        || (object->class_40->key_24 == 0x804865E2 && object->mode_45 != 3))
        gone = 1;
    return gone;
}

static __inline__ int NeedsTarget(TargetSlot *slot)
{
    switch (slot->kind_00) {
    case 0:
        return IsGone(slot->object_04);
    case 1:
        return 0;
    default:
        return 1;
    }
}

unsigned int func_1F28A8(Self *self)
{
    Object *found[32];
    Holder *holder = self->holder_58;
    unsigned int count = func_01CD60(found, 32, self->position_30, 0x129, 0x101, 2, 1, 15.0f);
    unsigned int i;
    unsigned int j;

    for (i = 0; i < count; i++) {
        if ((found[i]->flags_64 & 0x40F) != 1 || found[i] == holder->owner_00->excluded_59C) {
            count--;
            found[i] = found[count];
            i--;
        }
    }
    for (j = 0, i = 0; j < 5; j++) {
        TargetSlot *slot = &holder->slots_04[j];

        if (holder->locked_84[j] == 0 && NeedsTarget(slot)) {
            slot->kind_00 = 0;
            slot->object_04 = found[i];
            i++;
            if (i == count)
                i = 0;
        }
    }
    return count;
}
