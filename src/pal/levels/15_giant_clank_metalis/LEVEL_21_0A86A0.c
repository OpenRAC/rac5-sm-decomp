/* RAC5 role
 * Symbol: func_0A86A0
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00155890 makes
 *   func_0A7870 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A9378
 */
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern unsigned char D_00155890;
typedef struct Obj Obj;
extern void func_0F4540(Obj *o);
extern int func_0F1378(int value);
extern void func_0F4590(Obj *o, int value);

void func_0A86A0(Obj *o)
{
    func_0F4540(o);
    D_00155880 = func_0F1378(0x1A9E);
    D_00155884 = func_0F1378(0x173C);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 1;
    func_0F4590(o, 0x18);
}
