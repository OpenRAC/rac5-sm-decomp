/* RAC5 role
 * Symbol: func_0141F8
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0141F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0141F8 */
extern char *D_0015332C;
extern int func_01FD50(int index, int apply);
extern int func_01FC20(int owner, int item, int value, int kind);
extern int func_022B28(void);

void func_0141F8(void)
{
    switch (*(int *)(D_0015332C + 0x1C6C)) {
    case 1:
        func_01FD50(3, 1);
        if (func_022B28()) {
            func_01FD50(15, 1);
        }
        break;
    case 2:
        func_01FD50(5, 1);
        break;
    case 3:
        func_01FD50(10, 1);
        func_01FC20(2, 2, 1, -1);
        func_01FC20(3, 4, 1, -1);
        if (func_022B28()) {
            func_01FC20(12, 31, 1, -1);
            func_01FC20(5, 10, 1, -1);
            func_01FC20(7, 16, 1, -1);
            func_01FC20(10, 25, 1, -1);
            func_01FC20(6, 14, 1, -1);
        }
        break;
    case 5:
        func_01FD50(12, 1);
        break;
    case 6:
        func_01FD50(6, 1);
        func_01FD50(21, 1);
        func_01FD50(24, 1);
        break;
    case 7:
        func_01FD50(9, 1);
        func_01FD50(19, 1);
        func_01FC20(3, 6, 1, -1);
        func_01FC20(3, 5, 1, -1);
        func_01FC20(4, 8, 1, -1);
        func_01FC20(4, 7, 1, -1);
        func_01FC20(2, 1, 1, -1);
        func_01FC20(6, 13, 1, -1);
        if (func_022B28()) {
            func_01FC20(8, 20, 1, -1);
            func_01FC20(9, 23, 1, -1);
            func_01FC20(11, 28, 1, -1);
        }
        break;
    case 8:
        func_01FD50(8, 1);
        func_01FD50(23, 1);
        break;
    case 9:
        func_01FD50(7, 1);
        break;
    case 10:
        func_01FD50(11, 1);
        func_01FC20(8, 21, 1, -1);
        func_01FC20(10, 26, 1, -1);
        func_01FC20(5, 11, 1, -1);
        func_01FC20(9, 22, 1, -1);
        func_01FC20(8, 19, 1, -1);
        if (func_022B28()) {
            func_01FC20(7, 17, 1, -1);
            func_01FC20(11, 29, 1, -1);
        }
        break;
    }
}
