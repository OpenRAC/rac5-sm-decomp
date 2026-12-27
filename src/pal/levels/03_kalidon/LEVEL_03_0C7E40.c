/* RAC5 role
 * Symbol: func_0C7E40
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00219290 makes
 *   func_0C7010 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8BC8
 */
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern unsigned char D_00219290;
typedef struct Obj Obj;
extern void func_133A40(Obj *o);
extern int func_130878(int value);
extern void func_133A90(Obj *o, int value);

void func_0C7E40(Obj *o)
{
    func_133A40(o);
    D_00219280 = func_130878(0x1A9E);
    D_00219284 = func_130878(0x173C);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 1;
    func_133A90(o, 0x18);
}
