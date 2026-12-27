/* RAC5 role
 * Symbol: func_0C1920
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001D1890 makes
 *   func_0C0AF0 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2648
 */
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern unsigned char D_001D1890;
typedef struct Obj Obj;
extern void func_12B178(Obj *o);
extern int func_127FB0(int value);
extern void func_12B1C8(Obj *o, int value);

void func_0C1920(Obj *o)
{
    func_12B178(o);
    D_001D1880 = func_127FB0(0x1A9E);
    D_001D1884 = func_127FB0(0x173C);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 1;
    func_12B1C8(o, 0x18);
}
