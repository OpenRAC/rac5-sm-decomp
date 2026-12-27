/* RAC5 role
 * Symbol: func_0B6508
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_0015FF90 makes
 *   func_0B56D8 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7220
 */
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern unsigned char D_0015FF90;
typedef struct Obj Obj;
extern void func_10CB48(Obj *o);
extern int func_109980(int value);
extern void func_10CB98(Obj *o, int value);

void func_0B6508(Obj *o)
{
    func_10CB48(o);
    D_0015FF80 = func_109980(0x1A9E);
    D_0015FF84 = func_109980(0x173C);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 1;
    func_10CB98(o, 0x18);
}
