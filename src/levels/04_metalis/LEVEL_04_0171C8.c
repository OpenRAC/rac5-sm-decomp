/* RAC5 role
 * Symbol: func_0171C8
 * Name: ApplyLevelUnlocks
 * Kind: inferred
 * Subsystem: Game progress
 * Confidence: medium
 * Behavior: Applies the level-specific unlocks of the active mode.
 * Evidence: Its case table has 10 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0171C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0171C8 */
extern char *D_0020D12C;
extern int func_024B98(int index, int apply);
extern int func_024A68(int owner, int item, int value, int kind);
extern int func_027EF8(void);

void func_0171C8(void)
{
    switch (*(int *)(D_0020D12C + 0x1C6C)) {
    case 1:
        func_024B98(3, 1);
        if (func_027EF8()) {
            func_024B98(15, 1);
        }
        break;
    case 2:
        func_024B98(5, 1);
        break;
    case 3:
        func_024B98(10, 1);
        func_024A68(2, 2, 1, -1);
        func_024A68(3, 4, 1, -1);
        if (func_027EF8()) {
            func_024A68(12, 31, 1, -1);
            func_024A68(5, 10, 1, -1);
            func_024A68(7, 16, 1, -1);
            func_024A68(10, 25, 1, -1);
            func_024A68(6, 14, 1, -1);
        }
        break;
    case 5:
        func_024B98(12, 1);
        break;
    case 6:
        func_024B98(6, 1);
        func_024B98(21, 1);
        func_024B98(24, 1);
        break;
    case 7:
        func_024B98(9, 1);
        func_024B98(19, 1);
        func_024A68(3, 6, 1, -1);
        func_024A68(3, 5, 1, -1);
        func_024A68(4, 8, 1, -1);
        func_024A68(4, 7, 1, -1);
        func_024A68(2, 1, 1, -1);
        func_024A68(6, 13, 1, -1);
        if (func_027EF8()) {
            func_024A68(8, 20, 1, -1);
            func_024A68(9, 23, 1, -1);
            func_024A68(11, 28, 1, -1);
        }
        break;
    case 8:
        func_024B98(8, 1);
        func_024B98(23, 1);
        break;
    case 9:
        func_024B98(7, 1);
        break;
    case 10:
        func_024B98(11, 1);
        func_024A68(8, 21, 1, -1);
        func_024A68(10, 26, 1, -1);
        func_024A68(5, 11, 1, -1);
        func_024A68(9, 22, 1, -1);
        func_024A68(8, 19, 1, -1);
        if (func_027EF8()) {
            func_024A68(7, 17, 1, -1);
            func_024A68(11, 29, 1, -1);
        }
        break;
    }
}
