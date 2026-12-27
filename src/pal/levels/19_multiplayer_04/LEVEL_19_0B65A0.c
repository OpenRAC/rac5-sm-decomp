/* RAC5 role
 * Symbol: func_0B65A0
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_001AFE08 makes
 *   func_0B5770 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7298
 */
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern unsigned char D_001AFE08;
typedef struct Obj Obj;
extern void func_1123E8(Obj *o);
extern int func_10F9D0(int value);
extern void func_112438(Obj *o, int value);

void func_0B65A0(Obj *o)
{
    func_1123E8(o);
    D_001AFDF8 = func_10F9D0(0x1A9E);
    D_001AFDFC = func_10F9D0(0x173C);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 1;
    func_112438(o, 0x18);
}
