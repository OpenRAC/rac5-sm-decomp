/* RAC5 role
 * Symbol: func_121EA8
 * Name: DrawMatchSettingsMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the backdrop and title 0x192E with icons, then refreshes and draws the
 *   match settings list.
 * Evidence: func_121E80 calls func_121B90 to format the settings before passing
 *   D_001BC4D8 to RenderPauseMenu.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x1230E8
 */
extern char D_001B9298[];

extern void func_09AC30(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int arg8, unsigned int arg9,
                        unsigned int arg10, unsigned int arg11);
extern int func_10F330(int id);
extern void func_11DC90(int handle, char *name, int a, int b);
extern void func_121E80(void);

void func_121EA8(void)
{
    int handle;

    func_09AC30(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    handle = func_10F330(0x192E);
    func_11DC90(handle, D_001B9298, 1, 0);
    func_121E80();
}
