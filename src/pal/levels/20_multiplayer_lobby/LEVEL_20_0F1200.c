/* RAC5 role
 * Symbol: func_0F1200
 * Name: DrawAlternateSelectionMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Draws the gradient and heading 0x1A43, then temporarily switches drawing mode
 *   for the alternate list.
 * Evidence: Unlike the list in func_0F0B20, D_0011E170 is drawn between calls to
 *   func_081A68 with zero and one. The mode's effect is unclear.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0F23E0
 */
extern void func_085328(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int arg8, unsigned int arg9,
                        unsigned int arg10, unsigned int arg11);
extern int func_0E2118(int id);
extern void func_0EFD90(int asset, void *table, int a, int b);
extern void func_081A68(unsigned char value);
extern void func_0939E0(void *list);
extern char D_0011B8D8[];
extern char D_0011E170[];

void func_0F1200(void)
{
    func_085328(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    func_0EFD90(func_0E2118(0x1A43), D_0011B8D8, 1, 0);
    func_081A68(0);
    func_0939E0(D_0011E170);
    func_081A68(1);
}
