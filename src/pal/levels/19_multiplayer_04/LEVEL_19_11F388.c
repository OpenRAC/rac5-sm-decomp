/* RAC5 role
 * Symbol: func_11F388
 * Name: DrawMultiplayerSelectionMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the full-screen backdrop and heading 0x1A43 above the multiplayer
 *   selection list.
 * Evidence: RenderPauseMenu receives D_001BBDC8, the same list that func_11F210 uses to
 *   choose the next screen.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x1205C8
 */
extern char D_001BA3B0[];
extern char D_001BBDC8[];

extern void func_09A4C0(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom, unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
extern int func_10F9D0(int id);
extern void func_11E5F8(int resource, char *data, int a, int b);
extern void func_0A8D88(char *data);

void func_11F388(void)
{
    func_09A4C0(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_11E5F8(func_10F9D0(0x1A43), D_001BA3B0, 1, 0);
    func_0A8D88(D_001BBDC8);
}
