/* RAC5 role
 * Symbol: func_140540
 * Name: GetSlotIconId
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Returns the slot icon ID for levels 3 and 22 or 6 and 23, or zero for an
 *   unsupported pair. The first group uses 0x16C5 through 0x16C8 and the second uses
 *   odd IDs from 0x16CD through 0x16D3.
 * Evidence: func_0E0118 stores the result in each row's icon field after func_140148
 *   resolves the slot and level.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x141818
 */
extern int func_140148(int *a, int *b);

int func_140540(int a, int b)
{
    if (!func_140148(&a, &b)) {
        return 0;
    }
    if (b == 3 || b == 0x16) {
        switch (a) {
        case 0:
            return 0x16C5;
        case 1:
            return 0x16C6;
        case 2:
            return 0x16C7;
        case 3:
            return 0x16C8;
        default:
            return 0;
        }
    }
    if (b == 6 || b == 0x17) {
        switch (a) {
        case 0:
            return 0x16CD;
        case 1:
            return 0x16CF;
        case 2:
            return 0x16D1;
        case 3:
            return 0x16D3;
        default:
            return 0;
        }
    }
    return 0;
}
