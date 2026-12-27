/* RAC5 role
 * Symbol: func_11D858
 * Name: DrawSaveScreen
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Draws a full-screen gradient, the heading 0x1915 and its icons, then the save
 *   menu.
 * Evidence: func_11CD48 pairs the heading with D_001BA6B8. RenderPauseMenu draws
 *   D_001BBD60, the list used by UpdateSaveScreen.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11EA98
 */
extern char D_001BA6B8[];
extern char D_001BBD60[];
extern void func_099C40(float scale_x, float scale_y, float scale_z, short left, short top, short right, short bottom, unsigned int arg8, unsigned int arg9, unsigned int arg10, unsigned int arg11);
extern int func_10DFE0(int id);
extern void func_11CD48(int label, char *data, int a, int b);
extern void func_0A8488(char *data);

void func_11D858(void)
{
    func_099C40(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000u, 0xFF000000u, 0xFF4D422Eu, 0xFF4D422Eu);
    func_11CD48(func_10DFE0(0x1915), D_001BA6B8, 1, 0);
    func_0A8488(D_001BBD60);
}
