/* RAC5 role
 * Symbol: func_120F60
 * Name: DrawMatchSettingsMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the backdrop and title 0x192E with icons, then refreshes and draws the
 *   match settings list.
 * Evidence: func_120F38 calls func_120C48 to format the settings before passing
 *   D_001BD958 to RenderPauseMenu.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x1221A0
 */
extern char D_001BA718[];

extern void func_099C40(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int arg8, unsigned int arg9,
                        unsigned int arg10, unsigned int arg11);
extern int func_10DFE0(int id);
extern void func_11CD48(int handle, char *name, int a, int b);
extern void func_120F38(void);

void func_120F60(void)
{
    int handle;

    func_099C40(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    handle = func_10DFE0(0x192E);
    func_11CD48(handle, D_001BA718, 1, 0);
    func_120F38();
}
