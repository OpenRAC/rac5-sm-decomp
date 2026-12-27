/* RAC5 role
 * Symbol: func_0A11F8
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00111368 makes
 *   func_0A03C8 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1E80
 */
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern unsigned char D_00111368;
typedef struct Obj Obj;
extern void func_0E4B30(Obj *o);
extern int func_0E2118(int value);
extern void func_0E4B80(Obj *o, int value);

void func_0A11F8(Obj *o)
{
    func_0E4B30(o);
    D_00111358 = func_0E2118(0x1A9E);
    D_0011135C = func_0E2118(0x173C);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 1;
    func_0E4B80(o, 0x18);
}
