/* RAC5 role
 * Symbol: func_095268
 * Name: GetTableRangeIndex
 * Kind: descriptive
 * Subsystem: Table lookup
 * Confidence: high
 * Behavior: Returns the base index of the entry chosen by slot and type plus
 *   an index from 0 to 2. Returns 0 when the slot is 11 or more or the index
 *   is outside that range.
 * Evidence: func_094FB0 tests the slot against 11. Entries are pointers in
 *   rows of 12 bytes and the base is their second word. A null entry leaves
 *   the function without setting a return value, as in the original code.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x095268; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x095268 */
extern int func_094FB0(unsigned int value);
extern char D_001563E0[];

int func_095268(int index, unsigned int slot, unsigned int type)
{
    int *value;

    if (func_094FB0(slot) == 0)
        return 0;
    value = *(int **)(D_001563E0 + type * 4 + slot * 12);
    if (value == 0)
        return;
    if (index < 3) {
        if (index >= 0)
            return value[1] + index;
    }
    return 0;
}
