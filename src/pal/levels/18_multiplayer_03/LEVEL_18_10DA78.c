/* RAC5 role
 * Symbol: func_10DA78
 * Name: GetLevelLabel
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: high
 * Behavior: Map ID 24 to 11 and select one of two level text tables. In alternate mode
 *   remap IDs 15, 21 and 22 and use a special label for 23.
 * Evidence: Text 0x1A4 names Destroyed Outpost Omega. The initial remap makes the later
 *   case for 24 unreachable. Zero and unsupported IDs return null.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x10ECB0
 */
extern int D_001B5F18[];
extern int D_001B5F48[];
extern char *func_10DFE0(int a);

char *func_10DA78(unsigned int c, int f)
{
    int arg;
    if (c == 0)
        return 0;
    if (c == 0x18)
        c = 0xB;
    if (f) {
        switch (c) {
        case 15: c = 4; break;
        case 21: c = 7; break;
        case 22: c = 3; break;
        case 23: arg = 0x1A4; goto call;
        case 24: arg = 0x1A9; goto call;
        }
    }
    if (c >= 12)
        return 0;
    if (f == 0)
        arg = D_001B5F18[c];
    else
        arg = D_001B5F48[c];
call:
    return func_10DFE0(arg);
}
