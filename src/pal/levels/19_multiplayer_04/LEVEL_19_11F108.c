/* RAC5 role
 * Symbol: func_11F108
 * Name: DrawSaveScreen
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws a full-screen gradient, the heading 0x1915 and its icons, then the save
 *   menu.
 * Evidence: func_11E5F8 pairs the heading with D_001BA3B0. RenderPauseMenu draws
 *   D_001BBA58, the list used by UpdateSaveScreen.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x120348
 */
extern char D_001BA3B0[];
extern char D_001BBA58[];
extern void func_09A4C0(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom, unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
extern int func_10F9D0(int id);
extern void func_11E5F8(int label, char *data, int a, int b);
extern void func_0A8D88(char *data);

void func_11F108(void)
{
    func_09A4C0(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_11E5F8(func_10F9D0(0x1915), D_001BA3B0, 1, 0);
    func_0A8D88(D_001BBA58);
}
