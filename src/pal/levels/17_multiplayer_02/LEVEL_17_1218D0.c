/* RAC5 role
 * Symbol: func_1218D0
 * Name: DrawMatchSettingsMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the backdrop and title 0x192E with icons, then refreshes and draws the
 *   match settings list.
 * Evidence: func_1218A8 calls func_1215B8 to format the settings before passing
 *   D_001AFAD0 to RenderPauseMenu.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x122B10
 */
extern char D_001AC890[];

extern void func_09A128(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int arg8, unsigned int arg9,
                        unsigned int arg10, unsigned int arg11);
extern int func_10E8A8(int id);
extern void func_11D6B8(int handle, char *name, int a, int b);
extern void func_1218A8(void);

void func_1218D0(void)
{
    int handle;

    func_09A128(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    handle = func_10E8A8(0x192E);
    func_11D6B8(handle, D_001AC890, 1, 0);
    func_1218A8();
}
