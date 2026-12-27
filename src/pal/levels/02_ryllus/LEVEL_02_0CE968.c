/* RAC5 role
 * Symbol: func_0CE968
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00215BD0 makes
 *   func_0CDB38 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF6F0
 */
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern unsigned char D_00215BD0;
typedef struct Obj Obj;
extern void func_13BA28(Obj *o);
extern int func_138860(int value);
extern void func_13BA78(Obj *o, int value);

void func_0CE968(Obj *o)
{
    func_13BA28(o);
    D_00215BC0 = func_138860(0x1A9E);
    D_00215BC4 = func_138860(0x173C);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 1;
    func_13BA78(o, 0x18);
}
