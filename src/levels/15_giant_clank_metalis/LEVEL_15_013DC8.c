/* RAC5 role
 * Symbol: func_013DC8
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x013DC8, LEVEL_21.REL + 0x013DC8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x013DC8 */
extern char *D_00148C2C;
extern int func_01F280(int index, int apply);
extern int func_01F150(int owner, int item, int value, int kind);
extern int func_022148(void);

void func_013DC8(void)
{
    switch (*(int *)(D_00148C2C + 0x1C6C)) {
    case 1:
        func_01F280(3, 1);
        if (func_022148()) {
            func_01F280(15, 1);
        }
        break;
    case 2:
        func_01F280(5, 1);
        break;
    case 3:
        func_01F280(10, 1);
        func_01F150(2, 2, 1, -1);
        func_01F150(3, 4, 1, -1);
        if (func_022148()) {
            func_01F150(12, 31, 1, -1);
            func_01F150(5, 10, 1, -1);
            func_01F150(7, 16, 1, -1);
            func_01F150(10, 25, 1, -1);
            func_01F150(6, 14, 1, -1);
        }
        break;
    case 5:
        func_01F280(12, 1);
        break;
    case 6:
        func_01F280(6, 1);
        func_01F280(21, 1);
        func_01F280(24, 1);
        break;
    case 7:
        func_01F280(9, 1);
        func_01F280(19, 1);
        func_01F150(3, 6, 1, -1);
        func_01F150(3, 5, 1, -1);
        func_01F150(4, 8, 1, -1);
        func_01F150(4, 7, 1, -1);
        func_01F150(2, 1, 1, -1);
        func_01F150(6, 13, 1, -1);
        if (func_022148()) {
            func_01F150(8, 20, 1, -1);
            func_01F150(9, 23, 1, -1);
            func_01F150(11, 28, 1, -1);
        }
        break;
    case 8:
        func_01F280(8, 1);
        func_01F280(23, 1);
        break;
    case 9:
        func_01F280(7, 1);
        break;
    case 10:
        func_01F280(11, 1);
        func_01F150(8, 21, 1, -1);
        func_01F150(10, 26, 1, -1);
        func_01F150(5, 11, 1, -1);
        func_01F150(9, 22, 1, -1);
        func_01F150(8, 19, 1, -1);
        if (func_022148()) {
            func_01F150(7, 17, 1, -1);
            func_01F150(11, 29, 1, -1);
        }
        break;
    }
}
