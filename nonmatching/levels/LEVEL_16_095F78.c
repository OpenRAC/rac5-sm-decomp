/* LEVEL_16.REL USA 0x095F78.
 * Isolated pinned route, GNU EE assembler. 272/224 linked bytes, 65 unequal words, first +0x0.
 * Trace the dispatch through its jump table and corroborate an independent owner before extending any interval or revisiting the empty loops.
 */
extern int func_095930(void);

void func_095F78(unsigned short x, unsigned short y)
{
    int first_x = -8;
    int first_y = -8;
    int last_x = 8;
    int last_y = 8;
    short row, column;

    if (func_095930() == 0 || x > 512 || y > 512)
        return;

    if (y < 8)
        first_y = 0;
    else if (y >= 505)
        last_y = 504;

    if (x < 8)
        first_x = 0;
    else if (x >= 505)
        last_x = 504;

    /* The retail loops advance the bounded coordinates without touching the map. */
    for (row = first_y; row <= last_y; row++) {
        for (column = first_x; column <= last_x; column++) {
        }
    }
}
