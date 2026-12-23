/* RAC5 role
 * Symbol: func_18E3E0
 * Name: ResolveTargetLink
 * Kind: descriptive
 * Subsystem: Weapons / Activation
 * Confidence: high
 * Behavior: Turns the first word of the record of an object from an offset
 *   into an address. A word of 0 stays 0, and the word is cleared when the
 *   entry it leads to has a 0 at offset 0x40. Returns nothing.
 * Evidence: The offset is relative to D_0024FC54, and the test of the word
 *   at 0x40 is the one that the accepted LEVEL_08:0x030048 and
 *   LEVEL_08:0x015290 use for a valid link. The neighbour LEVEL_08:0x18DFC0
 *   passes the same first word to another function. No direct call exists: the
 *   address is stored in the class record of FarmerVehicle at
 *   LEVEL_08:0x26C66C, in the slot that holds LEVEL_09:0x183560 in the record
 *   of Lvl09Spark. The original name of the slot is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x18E3E0; 19 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x18E3E0 */
typedef struct {
    char pad_00[0x40];
    int link;
} Entry;

typedef struct {
    char pad_00[0x54];
    int *target;
} Object;

extern int D_0024FC54;

void func_18E3E0(Object *object)
{
    int *target = object->target;

    if (*target != 0) {
        Entry *entry = (Entry *)(D_0024FC54 + *target);

        if (entry->link == 0)
            *target = 0;
        else
            *target = (int)entry;
    }
}
