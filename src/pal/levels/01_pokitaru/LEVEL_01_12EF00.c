/* RAC5 role
 * Symbol: func_12EF00
 * Name: GetSlotColumnText
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Returns text 0x16C9 through 0x16CC for slots zero to three in levels 3 and
 *   22. Levels 6 and 23 use even IDs from 0x16CE through 0x16D4. Returns zero for other
 *   combinations.
 * Evidence: func_12EC10 resolves the pair and func_0D5160 puts the result in column one
 *   of the slot menu.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1301D0
 */
extern int func_12EC10(int *a, int *b);

int func_12EF00(int a, int b)
{
    int x = a;
    int y = b;

    if (func_12EC10(&x, &y) == 0)
        return 0;
    if (y == 3 || y == 0x16) {
        switch (x) {
        case 0:
            return 0x16C9;
        case 1:
            return 0x16CA;
        case 2:
            return 0x16CB;
        case 3:
            return 0x16CC;
        default:
            return 0;
        }
    }
    if (y == 6 || y == 0x17) {
        switch (x) {
        case 0:
            return 0x16CE;
        case 1:
            return 0x16D0;
        case 2:
            return 0x16D2;
        case 3:
            return 0x16D4;
        default:
            return 0;
        }
    }
    return 0;
}
