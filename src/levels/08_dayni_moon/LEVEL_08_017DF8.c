/* RAC5 role
 * Symbol: func_017DF8
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x017DF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x017DF8 */
extern char *D_0023CB2C;
extern int func_025798(int index, int apply);
extern int func_025668(int owner, int item, int value, int kind);
extern int func_0288B8(void);

void func_017DF8(void)
{
    switch (*(int *)(D_0023CB2C + 0x1C6C)) {
    case 1:
        func_025798(3, 1);
        if (func_0288B8()) {
            func_025798(15, 1);
        }
        break;
    case 2:
        func_025798(5, 1);
        break;
    case 3:
        func_025798(10, 1);
        func_025668(2, 2, 1, -1);
        func_025668(3, 4, 1, -1);
        if (func_0288B8()) {
            func_025668(12, 31, 1, -1);
            func_025668(5, 10, 1, -1);
            func_025668(7, 16, 1, -1);
            func_025668(10, 25, 1, -1);
            func_025668(6, 14, 1, -1);
        }
        break;
    case 5:
        func_025798(12, 1);
        break;
    case 6:
        func_025798(6, 1);
        func_025798(21, 1);
        func_025798(24, 1);
        break;
    case 7:
        func_025798(9, 1);
        func_025798(19, 1);
        func_025668(3, 6, 1, -1);
        func_025668(3, 5, 1, -1);
        func_025668(4, 8, 1, -1);
        func_025668(4, 7, 1, -1);
        func_025668(2, 1, 1, -1);
        func_025668(6, 13, 1, -1);
        if (func_0288B8()) {
            func_025668(8, 20, 1, -1);
            func_025668(9, 23, 1, -1);
            func_025668(11, 28, 1, -1);
        }
        break;
    case 8:
        func_025798(8, 1);
        func_025798(23, 1);
        break;
    case 9:
        func_025798(7, 1);
        break;
    case 10:
        func_025798(11, 1);
        func_025668(8, 21, 1, -1);
        func_025668(10, 26, 1, -1);
        func_025668(5, 11, 1, -1);
        func_025668(9, 22, 1, -1);
        func_025668(8, 19, 1, -1);
        if (func_0288B8()) {
            func_025668(7, 17, 1, -1);
            func_025668(11, 29, 1, -1);
        }
        break;
    }
}
