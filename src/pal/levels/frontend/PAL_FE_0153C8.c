/* RAC5 role
 * Symbol: func_PAL_FE_0153C8
 * Name: UpdateLanguageMenu
 * Kind: descriptive
 * Subsystem: Frontend / Language selection
 * Confidence: high
 * Behavior: Moves the cursor past empty cells, previews a language after a delay and confirms the selection.
 * Evidence: The pad masks choose one direction. A move plays sound 8 and starts a 20-tick countdown.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0153C8
 */

extern int D_PAL_FE_000313F8;
extern int D_PAL_FE_000313FC;
extern int D_PAL_FE_00031400;
extern int D_00030574, D_00030578, D_0003057C, D_00030580;
extern unsigned char MCP_BypassBootMoviesOnComingBack;
extern unsigned int func_0056E8(int);
extern void func_PAL_FE_015388(void);
extern int func_PAL_FE_0152F8(int column, int row);
extern int func_0145C8(int);

void func_PAL_FE_0153C8(void)
{
    unsigned int buttons = func_0056E8(1);
    int dx, dy;

    if (buttons & 0x4000) {
        D_PAL_FE_00031400 = 0;
        func_PAL_FE_015388();
        if (MCP_BypassBootMoviesOnComingBack) {
            MCP_BypassBootMoviesOnComingBack = 0;
            D_00030574 = 5;
            D_00030578 = 12;
            D_0003057C = 12;
            D_00030580 = 4;
        } else {
            D_00030574 = 53;
            D_00030578 = 0;
            D_0003057C = 0;
            D_00030580 = 4;
        }
        return;
    }

    dx = 0;
    dy = 0;
    if (buttons & 0x10)
        dy = -1;
    else if (buttons & 0x40)
        dy = 1;
    else if (buttons & 0x80)
        dx = -1;
    else if (buttons & 0x20)
        dx = 1;

    D_PAL_FE_000313FC += dy;
    D_PAL_FE_000313F8 += dx;
    if (D_PAL_FE_000313FC >= 4)
        D_PAL_FE_000313FC = 0;
    if (D_PAL_FE_000313FC < 0)
        D_PAL_FE_000313FC = 3;
    while (dy && !func_PAL_FE_0152F8(D_PAL_FE_000313F8, D_PAL_FE_000313FC))
        D_PAL_FE_000313FC += dy;
    if (D_PAL_FE_000313F8 >= 4)
        D_PAL_FE_000313F8 = 0;
    if (D_PAL_FE_000313F8 < 0)
        D_PAL_FE_000313F8 = 3;
    while (dx && !func_PAL_FE_0152F8(D_PAL_FE_000313F8, D_PAL_FE_000313FC))
        D_PAL_FE_000313F8 += dx;
    if (D_PAL_FE_000313FC >= 4)
        D_PAL_FE_000313FC = 0;
    if (D_PAL_FE_000313FC < 0)
        D_PAL_FE_000313FC = 3;
    if (D_PAL_FE_000313F8 >= 4)
        D_PAL_FE_000313F8 = 0;
    if (D_PAL_FE_000313F8 < 0)
        D_PAL_FE_000313F8 = 3;
    if (dx || dy) {
        D_PAL_FE_00031400 = 20;
        func_0145C8(8);
    }
    if (D_PAL_FE_00031400 && --D_PAL_FE_00031400 == 0)
        func_PAL_FE_015388();
}
