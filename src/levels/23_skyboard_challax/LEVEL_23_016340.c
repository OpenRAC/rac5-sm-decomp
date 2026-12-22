/* RAC5 role
 * Symbol: func_016340
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x016340; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x016340 */
extern char *D_001C73AC;
extern int func_022FB8(int index, int apply);
extern int func_022E88(int owner, int item, int value, int kind);
extern int func_025FC0(void);

void func_016340(void)
{
    switch (*(int *)(D_001C73AC + 0x1C6C)) {
    case 1:
        func_022FB8(3, 1);
        if (func_025FC0()) {
            func_022FB8(15, 1);
        }
        break;
    case 2:
        func_022FB8(5, 1);
        break;
    case 3:
        func_022FB8(10, 1);
        func_022E88(2, 2, 1, -1);
        func_022E88(3, 4, 1, -1);
        if (func_025FC0()) {
            func_022E88(12, 31, 1, -1);
            func_022E88(5, 10, 1, -1);
            func_022E88(7, 16, 1, -1);
            func_022E88(10, 25, 1, -1);
            func_022E88(6, 14, 1, -1);
        }
        break;
    case 5:
        func_022FB8(12, 1);
        break;
    case 6:
        func_022FB8(6, 1);
        func_022FB8(21, 1);
        func_022FB8(24, 1);
        break;
    case 7:
        func_022FB8(9, 1);
        func_022FB8(19, 1);
        func_022E88(3, 6, 1, -1);
        func_022E88(3, 5, 1, -1);
        func_022E88(4, 8, 1, -1);
        func_022E88(4, 7, 1, -1);
        func_022E88(2, 1, 1, -1);
        func_022E88(6, 13, 1, -1);
        if (func_025FC0()) {
            func_022E88(8, 20, 1, -1);
            func_022E88(9, 23, 1, -1);
            func_022E88(11, 28, 1, -1);
        }
        break;
    case 8:
        func_022FB8(8, 1);
        func_022FB8(23, 1);
        break;
    case 9:
        func_022FB8(7, 1);
        break;
    case 10:
        func_022FB8(11, 1);
        func_022E88(8, 21, 1, -1);
        func_022E88(10, 26, 1, -1);
        func_022E88(5, 11, 1, -1);
        func_022E88(9, 22, 1, -1);
        func_022E88(8, 19, 1, -1);
        if (func_025FC0()) {
            func_022E88(7, 17, 1, -1);
            func_022E88(11, 29, 1, -1);
        }
        break;
    }
}
