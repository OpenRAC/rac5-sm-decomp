/* RAC5 role
 * Symbol: func_0A7D70
 * Name: GetTableRangeIndex
 * Kind: descriptive
 * Subsystem: Table lookup
 * Confidence: high
 * Behavior: Returns the base index of the entry chosen by slot and type plus
 *   an index from 0 to 2. Returns 0 when the slot is 11 or more or the index
 *   is outside that range.
 * Evidence: func_0A7AB8 tests the slot against 11. Entries are pointers in
 *   rows of 12 bytes and the base is their second word. A null entry leaves
 *   the function without setting a return value, as in the original code.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0A7D70; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0A7D70 */
extern int func_0A7AB8(unsigned int value);
extern char D_00200060[];

int func_0A7D70(int index, unsigned int slot, unsigned int type)
{
    int *value;

    if (func_0A7AB8(slot) == 0)
        return 0;
    value = *(int **)(D_00200060 + type * 4 + slot * 12);
    if (value == 0)
        return;
    if (index < 3) {
        if (index >= 0)
            return value[1] + index;
    }
    return 0;
}
