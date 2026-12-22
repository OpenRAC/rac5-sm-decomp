/* RAC5 role
 * Symbol: func_095470
 * Name: WalkMapWindow
 * Kind: inferred
 * Subsystem: Map / Visited cells
 * Confidence: medium
 * Behavior: Does nothing when func_094E28 returns 0 or when a coordinate is
 *   above 0x200. Otherwise it builds a window of 8 cells on each side of the
 *   given cell, clamped at the low and high end of the map, and visits every
 *   cell of the window without any action. It returns nothing.
 * Evidence: The caller converts a world position to map coordinates and
 *   passes the two values. The map test at 0x0961C8 makes the same three
 *   checks before it reads a bit of the packed map. The visit has no effect in
 *   this build, so its purpose is only inferred from the neighbours.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x095470; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x095470 */
extern long func_094E28(void);

void func_095470(unsigned short x, unsigned short y)
{
    short first_x;
    short first_y;
    short last_x;
    short last_y;
    short row;
    short column;

    if (!func_094E28() || x > 0x200 || y > 0x200)
        return;
    first_x = -8;
    first_y = -8;
    last_x = 8;
    last_y = 8;
    if (y < 8)
        first_y = 0;
    else if (y > 0x1F8)
        last_y = 0x1F8;
    if (x < 8)
        first_x = 0;
    else if (x > 0x1F8)
        last_x = 0x1F8;
    /* The original visits every cell of the window, but nothing is left in the body. */
    for (row = first_y; row <= last_y; row++) {
        for (column = first_x; column <= last_x; column++) {
        }
    }
}
