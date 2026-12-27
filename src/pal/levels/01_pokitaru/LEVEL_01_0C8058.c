/* RAC5 role
 * Symbol: func_0C8058
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00200C10 makes
 *   func_0C7228 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8DE0
 */
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern unsigned char D_00200C10;
typedef struct Obj Obj;
extern void func_135678(Obj *o);
extern int func_1324B0(int value);
extern void func_1356C8(Obj *o, int value);

void func_0C8058(Obj *o)
{
    func_135678(o);
    D_00200C00 = func_1324B0(0x1A9E);
    D_00200C04 = func_1324B0(0x173C);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 1;
    func_1356C8(o, 0x18);
}
