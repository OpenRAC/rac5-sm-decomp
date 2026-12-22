/* RAC5 role
 * Symbol: func_015D58
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x015D58; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x015D58 */
extern char *D_001E2EAC;
extern int func_023620(int index, int apply);
extern int func_0234F0(int owner, int item, int value, int kind);
extern int func_026840(void);

void func_015D58(void)
{
    switch (*(int *)(D_001E2EAC + 0x1C6C)) {
    case 1:
        func_023620(3, 1);
        if (func_026840()) {
            func_023620(15, 1);
        }
        break;
    case 2:
        func_023620(5, 1);
        break;
    case 3:
        func_023620(10, 1);
        func_0234F0(2, 2, 1, -1);
        func_0234F0(3, 4, 1, -1);
        if (func_026840()) {
            func_0234F0(12, 31, 1, -1);
            func_0234F0(5, 10, 1, -1);
            func_0234F0(7, 16, 1, -1);
            func_0234F0(10, 25, 1, -1);
            func_0234F0(6, 14, 1, -1);
        }
        break;
    case 5:
        func_023620(12, 1);
        break;
    case 6:
        func_023620(6, 1);
        func_023620(21, 1);
        func_023620(24, 1);
        break;
    case 7:
        func_023620(9, 1);
        func_023620(19, 1);
        func_0234F0(3, 6, 1, -1);
        func_0234F0(3, 5, 1, -1);
        func_0234F0(4, 8, 1, -1);
        func_0234F0(4, 7, 1, -1);
        func_0234F0(2, 1, 1, -1);
        func_0234F0(6, 13, 1, -1);
        if (func_026840()) {
            func_0234F0(8, 20, 1, -1);
            func_0234F0(9, 23, 1, -1);
            func_0234F0(11, 28, 1, -1);
        }
        break;
    case 8:
        func_023620(8, 1);
        func_023620(23, 1);
        break;
    case 9:
        func_023620(7, 1);
        break;
    case 10:
        func_023620(11, 1);
        func_0234F0(8, 21, 1, -1);
        func_0234F0(10, 26, 1, -1);
        func_0234F0(5, 11, 1, -1);
        func_0234F0(9, 22, 1, -1);
        func_0234F0(8, 19, 1, -1);
        if (func_026840()) {
            func_0234F0(7, 17, 1, -1);
            func_0234F0(11, 29, 1, -1);
        }
        break;
    }
}
