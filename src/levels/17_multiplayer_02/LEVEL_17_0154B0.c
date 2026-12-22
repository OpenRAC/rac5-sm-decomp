/* RAC5 role
 * Symbol: func_0154B0
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0154B0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0154B0 */
extern char *D_001950B4;
extern int func_022260(int index, int apply);
extern int func_022130(int owner, int item, int value, int kind);
extern int func_0257E0(void);

void func_0154B0(void)
{
    switch (*(int *)(D_001950B4 + 0x1C6C)) {
    case 1:
        func_022260(3, 1);
        if (func_0257E0()) {
            func_022260(15, 1);
        }
        break;
    case 2:
        func_022260(5, 1);
        break;
    case 3:
        func_022260(10, 1);
        func_022130(2, 2, 1, -1);
        func_022130(3, 4, 1, -1);
        if (func_0257E0()) {
            func_022130(12, 31, 1, -1);
            func_022130(5, 10, 1, -1);
            func_022130(7, 16, 1, -1);
            func_022130(10, 25, 1, -1);
            func_022130(6, 14, 1, -1);
        }
        break;
    case 5:
        func_022260(12, 1);
        break;
    case 6:
        func_022260(6, 1);
        func_022260(21, 1);
        func_022260(24, 1);
        break;
    case 7:
        func_022260(9, 1);
        func_022260(19, 1);
        func_022130(3, 6, 1, -1);
        func_022130(3, 5, 1, -1);
        func_022130(4, 8, 1, -1);
        func_022130(4, 7, 1, -1);
        func_022130(2, 1, 1, -1);
        func_022130(6, 13, 1, -1);
        if (func_0257E0()) {
            func_022130(8, 20, 1, -1);
            func_022130(9, 23, 1, -1);
            func_022130(11, 28, 1, -1);
        }
        break;
    case 8:
        func_022260(8, 1);
        func_022260(23, 1);
        break;
    case 9:
        func_022260(7, 1);
        break;
    case 10:
        func_022260(11, 1);
        func_022130(8, 21, 1, -1);
        func_022130(10, 26, 1, -1);
        func_022130(5, 11, 1, -1);
        func_022130(9, 22, 1, -1);
        func_022130(8, 19, 1, -1);
        if (func_0257E0()) {
            func_022130(7, 17, 1, -1);
            func_022130(11, 29, 1, -1);
        }
        break;
    }
}
