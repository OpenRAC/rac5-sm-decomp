/* RAC5 role
 * Symbol: func_024F98
 * Name: FindNextUsableGadget
 * Kind: descriptive
 * Subsystem: Gadgets / Quick select
 * Confidence: medium
 * Behavior: Finds the gadget that follows the given one in an eight-slot
 *   quick select list and returns its number, or 0 when none is usable. It
 *   starts after the slot of the current gadget, or at slot 0 when the gadget
 *   is not listed, wraps around and tries eight slots. A gadget is usable when
 *   func_0218D0 accepts it and it either does not need the amount checked by
 *   func_021990 or has a nonzero amount left.
 * Evidence: func_024F30 returns the slot of a gadget in the same two lists:
 *   D_001950C0 when the second parameter is set, else the list at 0x864 of the
 *   record D_001950B4. func_0218D0 and func_021A48 look up the gadget record
 *   in the 25 row gadget table. That the word at 0x40 is the ammunition left
 *   is inferred.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x024F98; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x024F98 */
typedef struct {
    char pad_00[0x40];
    int amount;
    char pad_44[0x54 - 0x44];
} Cell;

typedef struct {
    char pad_000[0x864];
    int slots[8];
} Owner;

extern Owner *D_001950B4;
extern int D_001950C0[];

extern int func_024F30(int target, int use_global);
extern void *func_0218D0(unsigned int item, int column);
extern int func_021990(int item);
extern Cell *func_021A48(unsigned int item, int column);

int func_024F98(int current, int use_global)
{
    int index = func_024F30(current, use_global);
    unsigned int i;

    index = index >= 0 ? ++index : 0;
    for (i = 0; i < 8; i++, index++) {
        int *slots;
        int item;

        index = index > 8 ? 0 : index;
        slots = use_global ? D_001950C0 : D_001950B4->slots;
        item = slots[index];
        if (func_0218D0(item, use_global)) {
            if (!func_021990(item))
                return item;
            if (func_021A48(item, use_global)->amount != 0)
                return item;
        }
    }
    return 0;
}
