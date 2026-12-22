/* RAC5 role
 * Symbol: func_017E98
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x017E98; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x017E98 */
extern char *D_00208C2C;
extern int func_025878(int index, int apply);
extern int func_025748(int owner, int item, int value, int kind);
extern int func_028A78(void);

void func_017E98(void)
{
    switch (*(int *)(D_00208C2C + 0x1C6C)) {
    case 1:
        func_025878(3, 1);
        if (func_028A78()) {
            func_025878(15, 1);
        }
        break;
    case 2:
        func_025878(5, 1);
        break;
    case 3:
        func_025878(10, 1);
        func_025748(2, 2, 1, -1);
        func_025748(3, 4, 1, -1);
        if (func_028A78()) {
            func_025748(12, 31, 1, -1);
            func_025748(5, 10, 1, -1);
            func_025748(7, 16, 1, -1);
            func_025748(10, 25, 1, -1);
            func_025748(6, 14, 1, -1);
        }
        break;
    case 5:
        func_025878(12, 1);
        break;
    case 6:
        func_025878(6, 1);
        func_025878(21, 1);
        func_025878(24, 1);
        break;
    case 7:
        func_025878(9, 1);
        func_025878(19, 1);
        func_025748(3, 6, 1, -1);
        func_025748(3, 5, 1, -1);
        func_025748(4, 8, 1, -1);
        func_025748(4, 7, 1, -1);
        func_025748(2, 1, 1, -1);
        func_025748(6, 13, 1, -1);
        if (func_028A78()) {
            func_025748(8, 20, 1, -1);
            func_025748(9, 23, 1, -1);
            func_025748(11, 28, 1, -1);
        }
        break;
    case 8:
        func_025878(8, 1);
        func_025878(23, 1);
        break;
    case 9:
        func_025878(7, 1);
        break;
    case 10:
        func_025878(11, 1);
        func_025748(8, 21, 1, -1);
        func_025748(10, 26, 1, -1);
        func_025748(5, 11, 1, -1);
        func_025748(9, 22, 1, -1);
        func_025748(8, 19, 1, -1);
        if (func_028A78()) {
            func_025748(7, 17, 1, -1);
            func_025748(11, 29, 1, -1);
        }
        break;
    }
}
