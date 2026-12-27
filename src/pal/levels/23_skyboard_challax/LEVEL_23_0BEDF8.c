/* RAC5 role
 * Symbol: func_0BEDF8
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001D4010 makes
 *   func_0BDFC8 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BFB10
 */
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern unsigned char D_001D4010;
typedef struct Obj Obj;
extern void func_126DF0(Obj *o);
extern int func_123C28(int value);
extern void func_126E40(Obj *o, int value);

void func_0BEDF8(Obj *o)
{
    func_126DF0(o);
    D_001D4000 = func_123C28(0x1A9E);
    D_001D4004 = func_123C28(0x173C);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 1;
    func_126E40(o, 0x18);
}
