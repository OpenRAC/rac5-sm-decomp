/* RAC5 role
 * Symbol: func_11FA68
 * Name: DrawAlternateSelectionMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Draws the gradient and heading 0x1A43, then temporarily switches drawing mode
 *   for the alternate list.
 * Evidence: Unlike the list in func_11F388, D_001BCC48 is drawn between calls to
 *   func_096C00 with zero and one. The mode's effect is unclear.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x120CA8
 */
extern void func_09A4C0(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int arg8, unsigned int arg9,
                        unsigned int arg10, unsigned int arg11);
extern int func_10F9D0(int id);
extern void func_11E5F8(int asset, void *table, int a, int b);
extern void func_096C00(unsigned char value);
extern void func_0A8D88(void *list);
extern char D_001BA3B0[];
extern char D_001BCC48[];

void func_11FA68(void)
{
    func_09A4C0(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    func_11E5F8(func_10F9D0(0x1A43), D_001BA3B0, 1, 0);
    func_096C00(0);
    func_0A8D88(D_001BCC48);
    func_096C00(1);
}
