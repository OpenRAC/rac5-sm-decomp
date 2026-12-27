/* RAC5 role
 * Symbol: func_0CA0B8
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00214F10 makes
 *   func_0C9288 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CAE40
 */
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern unsigned char D_00214F10;
typedef struct Obj Obj;
extern void func_138678(Obj *o);
extern int func_1354B0(int value);
extern void func_1386C8(Obj *o, int value);

void func_0CA0B8(Obj *o)
{
    func_138678(o);
    D_00214F00 = func_1354B0(0x1A9E);
    D_00214F04 = func_1354B0(0x173C);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 1;
    func_1386C8(o, 0x18);
}
