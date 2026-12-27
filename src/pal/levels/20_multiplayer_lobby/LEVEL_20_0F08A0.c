/* RAC5 role
 * Symbol: func_0F08A0
 * Name: DrawSaveScreen
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws a full-screen gradient, the heading 0x1915 and its icons, then the save
 *   menu.
 * Evidence: func_0EFD90 pairs the heading with D_0011B8D8. RenderPauseMenu draws
 *   D_0011CF80, the list used by UpdateSaveScreen.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F1A80
 */
extern char D_0011B8D8[];
extern char D_0011CF80[];
extern void func_085328(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom, unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
extern int func_0E2118(int id);
extern void func_0EFD90(int label, char *data, int a, int b);
extern void func_0939E0(char *data);

void func_0F08A0(void)
{
    func_085328(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_0EFD90(func_0E2118(0x1915), D_0011B8D8, 1, 0);
    func_0939E0(D_0011CF80);
}
