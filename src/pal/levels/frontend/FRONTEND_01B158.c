/* RAC5 role
 * Symbol: func_01B158
 * Name: DrawPanelPair
 * Kind: descriptive
 * Subsystem: Frontend
 * Confidence: medium
 * Behavior: Clears the screen and draws two adjacent panels unless mode seven
 *   is active.
 * Evidence: The two calls to func_00EA70 share the boundary at x = 246. The
 *   images are unidentified.
 * Scope: SCES_550.19, FRONTEND.REL + 0x01C2A8
 */

extern int D_0002FDF8;
extern int D_0002FDFC;

extern void func_00BAD0(int a, int b);
extern int func_001B20(int mode);
extern void func_00E4A8(int x, int y, int w, int h, unsigned int color);
extern void func_00EA70(int tex, int a, int b, int c, int d, int e, int f, int g, int h, unsigned int color);
extern void func_00A9D8(int a);

void func_01B158(void)
{
    func_00BAD0(0, 0);
    if (func_001B20(7) != 0) {
        func_00E4A8(0, 0, 0x1E0, 0x110, 0xFF000000);
    } else {
        func_00E4A8(0, 0, 0x1E0, 0x110, 0xFF000000);
        func_00EA70(D_0002FDF8, -26, -113, 246, 385, 0, 0, 0x100, 0x1E0, 0xFFFFFFFF);
        func_00EA70(D_0002FDFC, 246, -113, 518, 385, 0, 0, 0x100, 0x1E0, 0xFFFFFFFF);
    }
    func_00A9D8(0);
}
