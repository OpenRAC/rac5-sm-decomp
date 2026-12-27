/* RAC5 role
 * Symbol: func_01FF00
 * Name: GetLevelLabel
 * Kind: descriptive
 * Subsystem: Front end
 * Confidence: high
 * Behavior: Map ID 24 to 11 and select one of two level text tables. In alternate mode
 *   remap IDs 15, 21 and 22 and use a special label for 23.
 * Evidence: Text 0x1A4 names Destroyed Outpost Omega. The initial remap makes the later
 *   case for 24 unreachable. Zero and unsupported IDs return null.
 * Scope: SCES_550.19, FRONTEND.REL + 0x021030
 */
extern int D_000327B0[];
extern int D_000327E0[];
extern char *func_01F778(int a);

char *func_01FF00(unsigned int c, int f)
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
        arg = D_000327B0[c];
    else
        arg = D_000327E0[c];
call:
    return func_01F778(arg);
}
