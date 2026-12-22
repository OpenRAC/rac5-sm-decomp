/* RAC5 role
 * Symbol: func_0BA070
 * Name: Menu_EndRow
 * Kind: descriptive
 * Subsystem: User interface / Menu rows
 * Confidence: high
 * Behavior: Closes the menu row that is being collected. It clears the cells
 *   of the row that were not filled, counts the row and moves the row cursor
 *   by one record of 0xE4 bytes. It returns 0 when no row is open or when the
 *   cursor passes the limit, in which case the cursor is set back to the
 *   limit, and 1 otherwise.
 * Evidence: LEVEL_01:0x0BA008 opens a row and LEVEL_01:0x0BA120 fills up to
 *   four cells of 0x30 bytes at the same cursor; the menu builder
 *   LEVEL_01:0BF180 calls this body after each group of cells. The two cell
 *   fields set to 0xFFFFFFFF take layout element numbers there.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0BA070, LEVEL_02.REL + 0x0C0980,
 *   LEVEL_03.REL + 0x0B9E58 and 17 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0BA070 */
typedef struct {
    unsigned int item;
    unsigned int group;
    unsigned int element_08;
    unsigned char flag;
    char pad_0D[3];
    unsigned int text;
    unsigned int element_14;
    char pad_18[0x18];
} Cell;

typedef struct {
    Cell cells[4];
    char pad_C0[0x24];
} Row;

typedef struct {
    char pad_00[0x28];
    Row *limit;
    Row *cursor;
    int state;
    int count;
    unsigned int used;
} Menu;

int func_0BA070(Menu *menu)
{
    unsigned int i;

    if (menu->state != 1)
        return 0;
    for (i = menu->used; i < 4; i++) {
        Row *row = menu->cursor;

        row->cells[i].element_08 = 0xFFFFFFFF;
        row->cells[i].element_14 = 0xFFFFFFFF;
        row->cells[i].text = 0;
        row->cells[i].flag = 0;
        row->cells[i].item = 0;
        row->cells[i].group = 0xFFFFFFFF;
    }
    menu->count++;
    menu->cursor++;
    if (menu->cursor > menu->limit) {
        menu->cursor = menu->limit;
        return 0;
    }
    menu->state = 0;
    return 1;
}
