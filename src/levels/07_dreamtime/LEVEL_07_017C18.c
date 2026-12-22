/* RAC5 role
 * Symbol: func_017C18
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x017C18; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x017C18 */
extern char *D_002082AC;
extern int func_0254E0(int index, int apply);
extern int func_0253B0(int owner, int item, int value, int kind);
extern int func_0285F0(void);

void func_017C18(void)
{
    switch (*(int *)(D_002082AC + 0x1C6C)) {
    case 1:
        func_0254E0(3, 1);
        if (func_0285F0()) {
            func_0254E0(15, 1);
        }
        break;
    case 2:
        func_0254E0(5, 1);
        break;
    case 3:
        func_0254E0(10, 1);
        func_0253B0(2, 2, 1, -1);
        func_0253B0(3, 4, 1, -1);
        if (func_0285F0()) {
            func_0253B0(12, 31, 1, -1);
            func_0253B0(5, 10, 1, -1);
            func_0253B0(7, 16, 1, -1);
            func_0253B0(10, 25, 1, -1);
            func_0253B0(6, 14, 1, -1);
        }
        break;
    case 5:
        func_0254E0(12, 1);
        break;
    case 6:
        func_0254E0(6, 1);
        func_0254E0(21, 1);
        func_0254E0(24, 1);
        break;
    case 7:
        func_0254E0(9, 1);
        func_0254E0(19, 1);
        func_0253B0(3, 6, 1, -1);
        func_0253B0(3, 5, 1, -1);
        func_0253B0(4, 8, 1, -1);
        func_0253B0(4, 7, 1, -1);
        func_0253B0(2, 1, 1, -1);
        func_0253B0(6, 13, 1, -1);
        if (func_0285F0()) {
            func_0253B0(8, 20, 1, -1);
            func_0253B0(9, 23, 1, -1);
            func_0253B0(11, 28, 1, -1);
        }
        break;
    case 8:
        func_0254E0(8, 1);
        func_0254E0(23, 1);
        break;
    case 9:
        func_0254E0(7, 1);
        break;
    case 10:
        func_0254E0(11, 1);
        func_0253B0(8, 21, 1, -1);
        func_0253B0(10, 26, 1, -1);
        func_0253B0(5, 11, 1, -1);
        func_0253B0(9, 22, 1, -1);
        func_0253B0(8, 19, 1, -1);
        if (func_0285F0()) {
            func_0253B0(7, 17, 1, -1);
            func_0253B0(11, 29, 1, -1);
        }
        break;
    }
}
