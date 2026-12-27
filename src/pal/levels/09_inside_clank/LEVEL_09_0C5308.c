/* RAC5 role
 * Symbol: func_0C5308
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001EAA10 makes
 *   func_0C44D8 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6090
 */
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern unsigned char D_001EAA10;
typedef struct Obj Obj;
extern void func_12E610(Obj *o);
extern int func_12B448(int value);
extern void func_12E660(Obj *o, int value);

void func_0C5308(Obj *o)
{
    func_12E610(o);
    D_001EAA00 = func_12B448(0x1A9E);
    D_001EAA04 = func_12B448(0x173C);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 1;
    func_12E660(o, 0x18);
}
