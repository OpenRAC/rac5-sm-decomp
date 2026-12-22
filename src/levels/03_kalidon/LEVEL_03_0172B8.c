/* RAC5 role
 * Symbol: func_0172B8
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0172B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0172B8 */
extern char *D_0020C62C;
extern int func_024DE8(int index, int apply);
extern int func_024CB8(int owner, int item, int value, int kind);
extern int func_028170(void);

void func_0172B8(void)
{
    switch (*(int *)(D_0020C62C + 0x1C6C)) {
    case 1:
        func_024DE8(3, 1);
        if (func_028170()) {
            func_024DE8(15, 1);
        }
        break;
    case 2:
        func_024DE8(5, 1);
        break;
    case 3:
        func_024DE8(10, 1);
        func_024CB8(2, 2, 1, -1);
        func_024CB8(3, 4, 1, -1);
        if (func_028170()) {
            func_024CB8(12, 31, 1, -1);
            func_024CB8(5, 10, 1, -1);
            func_024CB8(7, 16, 1, -1);
            func_024CB8(10, 25, 1, -1);
            func_024CB8(6, 14, 1, -1);
        }
        break;
    case 5:
        func_024DE8(12, 1);
        break;
    case 6:
        func_024DE8(6, 1);
        func_024DE8(21, 1);
        func_024DE8(24, 1);
        break;
    case 7:
        func_024DE8(9, 1);
        func_024DE8(19, 1);
        func_024CB8(3, 6, 1, -1);
        func_024CB8(3, 5, 1, -1);
        func_024CB8(4, 8, 1, -1);
        func_024CB8(4, 7, 1, -1);
        func_024CB8(2, 1, 1, -1);
        func_024CB8(6, 13, 1, -1);
        if (func_028170()) {
            func_024CB8(8, 20, 1, -1);
            func_024CB8(9, 23, 1, -1);
            func_024CB8(11, 28, 1, -1);
        }
        break;
    case 8:
        func_024DE8(8, 1);
        func_024DE8(23, 1);
        break;
    case 9:
        func_024DE8(7, 1);
        break;
    case 10:
        func_024DE8(11, 1);
        func_024CB8(8, 21, 1, -1);
        func_024CB8(10, 26, 1, -1);
        func_024CB8(5, 11, 1, -1);
        func_024CB8(9, 22, 1, -1);
        func_024CB8(8, 19, 1, -1);
        if (func_028170()) {
            func_024CB8(7, 17, 1, -1);
            func_024CB8(11, 29, 1, -1);
        }
        break;
    }
}
