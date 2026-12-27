/* RAC5 role
 * Symbol: func_11DAD8
 * Name: DrawMultiplayerSelectionMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws the full-screen backdrop and heading 0x1A43 above the multiplayer
 *   selection list.
 * Evidence: RenderPauseMenu receives D_001BC0D0, the same list that func_11D960 uses to
 *   choose the next screen.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11ED18
 */
extern char D_001BA6B8[];
extern char D_001BC0D0[];

extern void func_099C40(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom, unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
extern int func_10DFE0(int id);
extern void func_11CD48(int resource, char *data, int a, int b);
extern void func_0A8488(char *data);

void func_11DAD8(void)
{
    func_099C40(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_11CD48(func_10DFE0(0x1A43), D_001BA6B8, 1, 0);
    func_0A8488(D_001BC0D0);
}
