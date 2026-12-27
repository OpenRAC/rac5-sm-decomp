/* RAC5 role
 * Symbol: func_11FFC0
 * Name: GetSlotIconId
 * Kind: descriptive
 * Subsystem: Menus
 * Confidence: high
 * Behavior: Returns the slot icon ID for levels 3 and 22 or 6 and 23, or zero for an
 *   unsupported pair. The first group uses 0x16C5 through 0x16C8 and the second uses
 *   odd IDs from 0x16CD through 0x16D3.
 * Evidence: func_0CBF90 stores the result in each row's icon field after func_11FA88
 *   resolves the slot and level.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x121230
 */
extern int func_11FA88(int *a, int *b);

int func_11FFC0(int a, int b)
{
    if (!func_11FA88(&a, &b)) {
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
