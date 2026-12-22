/* RAC5 role
 * Symbol: func_099ee8
 * Name: SetGridCellColors
 * Kind: inferred
 * Subsystem: Menus / Grid list
 * Confidence: medium
 * Behavior: Stores three colors in one cell of a menu row, clears the byte
 *   at 0x24 of the cell and marks the cell with func_099E48. Returns 0 without
 *   a change when the row does not exist, else the result of func_099E48. The
 *   last argument is not read.
 * Evidence: Rows are reached through the pointer table of the menu, whose
 *   second word is the row count, and cells are 0x30 bytes apart. The item
 *   menu passes the same gray three times for unavailable rows. All callers
 *   pass 0 as the last argument.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x099EE8, LEVEL_21.REL + 0x099EE8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x099EE8 */
extern int func_099E48(int *set, unsigned int index, int slot, int value);

int func_099ee8(int *set, unsigned int index, int slot, int a, int b, int c, int unused)
{
    int stride;

    if (index >= (unsigned int)set[1])
        return 0;
    stride = slot * 0x30;
    *(int *)(*(int *)(index * 4 + set[0]) + stride + 0x18) = a;
    *(int *)(*(int *)(index * 4 + set[0]) + stride + 0x1c) = b;
    *(int *)(*(int *)(index * 4 + set[0]) + stride + 0x20) = c;
    *(char *)(*(int *)(index * 4 + set[0]) + stride + 0x24) = 0;
    return func_099E48(set, index, slot, 1);
}
