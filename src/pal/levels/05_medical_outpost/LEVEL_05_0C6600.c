/* RAC5 role
 * Symbol: func_0C6600
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001EFF90 makes
 *   func_0C57D0 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7378
 */
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern unsigned char D_001EFF90;
typedef struct Obj Obj;
extern void func_130FF0(Obj *o);
extern int func_12DE28(int value);
extern void func_131040(Obj *o, int value);

void func_0C6600(Obj *o)
{
    func_130FF0(o);
    D_001EFF80 = func_12DE28(0x1A9E);
    D_001EFF84 = func_12DE28(0x173C);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 1;
    func_131040(o, 0x18);
}
