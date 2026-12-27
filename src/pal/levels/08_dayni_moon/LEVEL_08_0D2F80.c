/* RAC5 role
 * Symbol: func_0D2F80
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00249AD0 makes
 *   func_0D2150 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3D08
 */
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern unsigned char D_00249AD0;
typedef struct Obj Obj;
extern void func_146BB0(Obj *o);
extern int func_1439E8(int value);
extern void func_146C00(Obj *o, int value);

void func_0D2F80(Obj *o)
{
    func_146BB0(o);
    D_00249AC0 = func_1439E8(0x1A9E);
    D_00249AC4 = func_1439E8(0x173C);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 1;
    func_146C00(o, 0x18);
}
