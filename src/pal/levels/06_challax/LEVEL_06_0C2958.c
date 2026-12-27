/* RAC5 role
 * Symbol: func_0C2958
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001EFB10 makes
 *   func_0C1B28 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C36D0
 */
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern unsigned char D_001EFB10;
typedef struct Obj Obj;
extern void func_12BD48(Obj *o);
extern int func_128B80(int value);
extern void func_12BD98(Obj *o, int value);

void func_0C2958(Obj *o)
{
    func_12BD48(o);
    D_001EFB00 = func_128B80(0x1A9E);
    D_001EFB04 = func_128B80(0x173C);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 1;
    func_12BD98(o, 0x18);
}
