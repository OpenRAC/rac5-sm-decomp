/* RAC5 role
 * Symbol: func_025618
 * Name: FindNextUsableGadget
 * Kind: descriptive
 * Subsystem: Gadgets / Quick select
 * Confidence: medium
 * Behavior: Finds the gadget that follows the given one in an eight-slot
 *   quick select list and returns its number, or 0 when none is usable. It
 *   starts after the slot of the current gadget, or at slot 0 when the gadget
 *   is not listed, wraps around and tries eight slots. A gadget is usable when
 *   func_021F50 accepts it and it either does not need the amount checked by
 *   func_022010 or has a nonzero amount left.
 * Evidence: func_0255B0 returns the slot of a gadget in the same two lists:
 *   D_001A1AC0 when the second parameter is set, else the list at 0x864 of the
 *   record D_001A1AB4. func_021F50 and func_0220C8 look up the gadget record
 *   in the 25 row gadget table. That the word at 0x40 is the ammunition left
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x025618; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x025618 */
typedef struct {
    char pad_00[0x40];
    int amount;
    char pad_44[0x54 - 0x44];
} Cell;

typedef struct {
    char pad_000[0x864];
    int slots[8];
} Owner;

extern Owner *D_001A1AB4;
extern int D_001A1AC0[];

extern int func_0255B0(int target, int use_global);
extern void *func_021F50(unsigned int item, int column);
extern int func_022010(int item);
extern Cell *func_0220C8(unsigned int item, int column);

int func_025618(int current, int use_global)
{
    int index = func_0255B0(current, use_global);
    unsigned int i;

    index = index >= 0 ? ++index : 0;
    for (i = 0; i < 8; i++, index++) {
        int *slots;
        int item;

        index = index > 8 ? 0 : index;
        slots = use_global ? D_001A1AC0 : D_001A1AB4->slots;
        item = slots[index];
        if (func_021F50(item, use_global)) {
            if (!func_022010(item))
                return item;
            if (func_0220C8(item, use_global)->amount != 0)
                return item;
        }
    }
    return 0;
}
