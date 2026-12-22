/* RAC5 role
 * Symbol: func_016918
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x016918; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x016918 */
extern char *D_001DDDAC;
extern int func_024210(int index, int apply);
extern int func_0240E0(int owner, int item, int value, int kind);
extern int func_027298(void);

void func_016918(void)
{
    switch (*(int *)(D_001DDDAC + 0x1C6C)) {
    case 1:
        func_024210(3, 1);
        if (func_027298()) {
            func_024210(15, 1);
        }
        break;
    case 2:
        func_024210(5, 1);
        break;
    case 3:
        func_024210(10, 1);
        func_0240E0(2, 2, 1, -1);
        func_0240E0(3, 4, 1, -1);
        if (func_027298()) {
            func_0240E0(12, 31, 1, -1);
            func_0240E0(5, 10, 1, -1);
            func_0240E0(7, 16, 1, -1);
            func_0240E0(10, 25, 1, -1);
            func_0240E0(6, 14, 1, -1);
        }
        break;
    case 5:
        func_024210(12, 1);
        break;
    case 6:
        func_024210(6, 1);
        func_024210(21, 1);
        func_024210(24, 1);
        break;
    case 7:
        func_024210(9, 1);
        func_024210(19, 1);
        func_0240E0(3, 6, 1, -1);
        func_0240E0(3, 5, 1, -1);
        func_0240E0(4, 8, 1, -1);
        func_0240E0(4, 7, 1, -1);
        func_0240E0(2, 1, 1, -1);
        func_0240E0(6, 13, 1, -1);
        if (func_027298()) {
            func_0240E0(8, 20, 1, -1);
            func_0240E0(9, 23, 1, -1);
            func_0240E0(11, 28, 1, -1);
        }
        break;
    case 8:
        func_024210(8, 1);
        func_024210(23, 1);
        break;
    case 9:
        func_024210(7, 1);
        break;
    case 10:
        func_024210(11, 1);
        func_0240E0(8, 21, 1, -1);
        func_0240E0(10, 26, 1, -1);
        func_0240E0(5, 11, 1, -1);
        func_0240E0(9, 22, 1, -1);
        func_0240E0(8, 19, 1, -1);
        if (func_027298()) {
            func_0240E0(7, 17, 1, -1);
            func_0240E0(11, 29, 1, -1);
        }
        break;
    }
}
