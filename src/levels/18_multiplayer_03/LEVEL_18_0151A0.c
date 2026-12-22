/* RAC5 role
 * Symbol: func_0151A0
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0151A0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0151A0 */
extern char *D_001A2F34;
extern int func_021F28(int index, int apply);
extern int func_021DF8(int owner, int item, int value, int kind);
extern int func_025410(void);

void func_0151A0(void)
{
    switch (*(int *)(D_001A2F34 + 0x1C6C)) {
    case 1:
        func_021F28(3, 1);
        if (func_025410()) {
            func_021F28(15, 1);
        }
        break;
    case 2:
        func_021F28(5, 1);
        break;
    case 3:
        func_021F28(10, 1);
        func_021DF8(2, 2, 1, -1);
        func_021DF8(3, 4, 1, -1);
        if (func_025410()) {
            func_021DF8(12, 31, 1, -1);
            func_021DF8(5, 10, 1, -1);
            func_021DF8(7, 16, 1, -1);
            func_021DF8(10, 25, 1, -1);
            func_021DF8(6, 14, 1, -1);
        }
        break;
    case 5:
        func_021F28(12, 1);
        break;
    case 6:
        func_021F28(6, 1);
        func_021F28(21, 1);
        func_021F28(24, 1);
        break;
    case 7:
        func_021F28(9, 1);
        func_021F28(19, 1);
        func_021DF8(3, 6, 1, -1);
        func_021DF8(3, 5, 1, -1);
        func_021DF8(4, 8, 1, -1);
        func_021DF8(4, 7, 1, -1);
        func_021DF8(2, 1, 1, -1);
        func_021DF8(6, 13, 1, -1);
        if (func_025410()) {
            func_021DF8(8, 20, 1, -1);
            func_021DF8(9, 23, 1, -1);
            func_021DF8(11, 28, 1, -1);
        }
        break;
    case 8:
        func_021F28(8, 1);
        func_021F28(23, 1);
        break;
    case 9:
        func_021F28(7, 1);
        break;
    case 10:
        func_021F28(11, 1);
        func_021DF8(8, 21, 1, -1);
        func_021DF8(10, 26, 1, -1);
        func_021DF8(5, 11, 1, -1);
        func_021DF8(9, 22, 1, -1);
        func_021DF8(8, 19, 1, -1);
        if (func_025410()) {
            func_021DF8(7, 17, 1, -1);
            func_021DF8(11, 29, 1, -1);
        }
        break;
    }
}
