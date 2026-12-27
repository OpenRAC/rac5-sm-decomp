/* RAC5 role
 * Symbol: func_10BE48
 * Name: GetSlotIconId
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Returns the slot icon ID for levels 3 and 22 or 6 and 23, or zero for an
 *   unsupported pair. The first group uses 0x16C5 through 0x16C8 and the second uses
 *   odd IDs from 0x16CD through 0x16D3.
 * Evidence: func_0C4858 stores the result in each row's icon field after func_10BA50
 *   resolves the slot and level.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x10D098
 */
extern int func_10BA50(int *a, int *b);

int func_10BE48(int a, int b)
{
    if (!func_10BA50(&a, &b)) {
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
