/* RAC5 role
 * Symbol: func_0F0B20
 * Name: DrawMultiplayerSelectionMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the full-screen backdrop and heading 0x1A43 above the multiplayer
 *   selection list.
 * Evidence: RenderPauseMenu receives D_0011D2F0, the same list that func_0F09A8 uses to
 *   choose the next screen.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F1D00
 */
extern char D_0011B8D8[];
extern char D_0011D2F0[];

extern void func_085328(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom, unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
extern int func_0E2118(int id);
extern void func_0EFD90(int resource, char *data, int a, int b);
extern void func_0939E0(char *data);

void func_0F0B20(void)
{
    func_085328(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_0EFD90(func_0E2118(0x1A43), D_0011B8D8, 1, 0);
    func_0939E0(D_0011D2F0);
}
