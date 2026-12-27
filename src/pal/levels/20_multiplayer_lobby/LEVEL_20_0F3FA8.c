/* RAC5 role
 * Symbol: func_0F3FA8
 * Name: DrawMatchSettingsMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the backdrop and title 0x192E with icons, then refreshes and draws the
 *   match settings list.
 * Evidence: func_0F3F80 calls func_0F3C90 to format the settings before passing
 *   D_0011EB78 to RenderPauseMenu.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F5188
 */
extern char D_0011B938[];

extern void func_085328(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int arg8, unsigned int arg9,
                        unsigned int arg10, unsigned int arg11);
extern int func_0E2118(int id);
extern void func_0EFD90(int handle, char *name, int a, int b);
extern void func_0F3F80(void);

void func_0F3FA8(void)
{
    int handle;

    func_085328(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    handle = func_0E2118(0x192E);
    func_0EFD90(handle, D_0011B938, 1, 0);
    func_0F3F80();
}
