/* RAC5 role
 * Symbol: func_016B70
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x016B70; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x016B70 */
extern char *D_001FCFAC;
extern int func_024880(int index, int apply);
extern int func_024750(int owner, int item, int value, int kind);
extern int func_027B98(void);

void func_016B70(void)
{
    switch (*(int *)(D_001FCFAC + 0x1C6C)) {
    case 1:
        func_024880(3, 1);
        if (func_027B98()) {
            func_024880(15, 1);
        }
        break;
    case 2:
        func_024880(5, 1);
        break;
    case 3:
        func_024880(10, 1);
        func_024750(2, 2, 1, -1);
        func_024750(3, 4, 1, -1);
        if (func_027B98()) {
            func_024750(12, 31, 1, -1);
            func_024750(5, 10, 1, -1);
            func_024750(7, 16, 1, -1);
            func_024750(10, 25, 1, -1);
            func_024750(6, 14, 1, -1);
        }
        break;
    case 5:
        func_024880(12, 1);
        break;
    case 6:
        func_024880(6, 1);
        func_024880(21, 1);
        func_024880(24, 1);
        break;
    case 7:
        func_024880(9, 1);
        func_024880(19, 1);
        func_024750(3, 6, 1, -1);
        func_024750(3, 5, 1, -1);
        func_024750(4, 8, 1, -1);
        func_024750(4, 7, 1, -1);
        func_024750(2, 1, 1, -1);
        func_024750(6, 13, 1, -1);
        if (func_027B98()) {
            func_024750(8, 20, 1, -1);
            func_024750(9, 23, 1, -1);
            func_024750(11, 28, 1, -1);
        }
        break;
    case 8:
        func_024880(8, 1);
        func_024880(23, 1);
        break;
    case 9:
        func_024880(7, 1);
        break;
    case 10:
        func_024880(11, 1);
        func_024750(8, 21, 1, -1);
        func_024750(10, 26, 1, -1);
        func_024750(5, 11, 1, -1);
        func_024750(9, 22, 1, -1);
        func_024750(8, 19, 1, -1);
        if (func_027B98()) {
            func_024750(7, 17, 1, -1);
            func_024750(11, 29, 1, -1);
        }
        break;
    }
}
