/* RAC5 role
 * Symbol: func_018090
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00030490 makes
 *   func_017228 check the card before showing the question.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019208
 */
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern unsigned char D_00030490;
typedef struct Obj Obj;
extern void func_022938(Obj *o);
extern int func_01F778(int value);
extern void func_022988(Obj *o, int value);

void func_018090(Obj *o)
{
    func_022938(o);
    D_00030480 = func_01F778(0x1A9E);
    D_00030484 = func_01F778(0x173C);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 1;
    func_022988(o, 0x18);
}
