/* RAC5 role
 * Symbol: func_11E1B8
 * Name: DrawAlternateSelectionMenu
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Draws the gradient and heading 0x1A43, then temporarily switches drawing mode
 *   for the alternate list.
 * Evidence: Unlike the list in func_11DAD8, D_001BCF50 is drawn between calls to
 *   func_096380 with zero and one. The mode's effect is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11F3F8
 */
extern void func_099C40(float scale_x, float scale_y, float scale_z,
                        short left, short top, short right, short bottom,
                        unsigned int arg8, unsigned int arg9,
                        unsigned int arg10, unsigned int arg11);
extern int func_10DFE0(int id);
extern void func_11CD48(int asset, void *table, int a, int b);
extern void func_096380(unsigned char value);
extern void func_0A8488(void *list);
extern char D_001BA6B8[];
extern char D_001BCF50[];

void func_11E1B8(void)
{
    func_099C40(1.0f, 1.0f, 0.0f, 0, 0, 0x1E0, 0x110, 0xFF000000, 0xFF000000, 0xFF4D422E, 0xFF4D422E);
    func_11CD48(func_10DFE0(0x1A43), D_001BA6B8, 1, 0);
    func_096380(0);
    func_0A8488(D_001BCF50);
    func_096380(1);
}
