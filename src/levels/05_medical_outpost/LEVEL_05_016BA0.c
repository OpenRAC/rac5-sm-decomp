/* RAC5 role
 * Symbol: func_016BA0
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x016BA0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x016BA0 */
extern char *D_001E332C;
extern int func_023EB0(int index, int apply);
extern int func_023D80(int owner, int item, int value, int kind);
extern int func_0270A8(void);

void func_016BA0(void)
{
    switch (*(int *)(D_001E332C + 0x1C6C)) {
    case 1:
        func_023EB0(3, 1);
        if (func_0270A8()) {
            func_023EB0(15, 1);
        }
        break;
    case 2:
        func_023EB0(5, 1);
        break;
    case 3:
        func_023EB0(10, 1);
        func_023D80(2, 2, 1, -1);
        func_023D80(3, 4, 1, -1);
        if (func_0270A8()) {
            func_023D80(12, 31, 1, -1);
            func_023D80(5, 10, 1, -1);
            func_023D80(7, 16, 1, -1);
            func_023D80(10, 25, 1, -1);
            func_023D80(6, 14, 1, -1);
        }
        break;
    case 5:
        func_023EB0(12, 1);
        break;
    case 6:
        func_023EB0(6, 1);
        func_023EB0(21, 1);
        func_023EB0(24, 1);
        break;
    case 7:
        func_023EB0(9, 1);
        func_023EB0(19, 1);
        func_023D80(3, 6, 1, -1);
        func_023D80(3, 5, 1, -1);
        func_023D80(4, 8, 1, -1);
        func_023D80(4, 7, 1, -1);
        func_023D80(2, 1, 1, -1);
        func_023D80(6, 13, 1, -1);
        if (func_0270A8()) {
            func_023D80(8, 20, 1, -1);
            func_023D80(9, 23, 1, -1);
            func_023D80(11, 28, 1, -1);
        }
        break;
    case 8:
        func_023EB0(8, 1);
        func_023EB0(23, 1);
        break;
    case 9:
        func_023EB0(7, 1);
        break;
    case 10:
        func_023EB0(11, 1);
        func_023D80(8, 21, 1, -1);
        func_023D80(10, 26, 1, -1);
        func_023D80(5, 11, 1, -1);
        func_023D80(9, 22, 1, -1);
        func_023D80(8, 19, 1, -1);
        if (func_0270A8()) {
            func_023D80(7, 17, 1, -1);
            func_023D80(11, 29, 1, -1);
        }
        break;
    }
}
