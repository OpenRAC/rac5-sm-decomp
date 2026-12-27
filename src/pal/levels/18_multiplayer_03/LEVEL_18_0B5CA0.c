/* RAC5 role
 * Symbol: func_0B5CA0
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001B0108 makes
 *   func_0B4E70 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6998
 */
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern unsigned char D_001B0108;
typedef struct Obj Obj;
extern void func_1109F8(Obj *o);
extern int func_10DFE0(int value);
extern void func_110A48(Obj *o, int value);

void func_0B5CA0(Obj *o)
{
    func_1109F8(o);
    D_001B00F8 = func_10DFE0(0x1A9E);
    D_001B00FC = func_10DFE0(0x173C);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 1;
    func_110A48(o, 0x18);
}
