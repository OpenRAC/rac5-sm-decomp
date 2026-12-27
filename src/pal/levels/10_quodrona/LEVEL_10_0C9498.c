/* RAC5 role
 * Symbol: func_0C9498
 * Name: ConfirmSaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to create a save file on the card in slot 1.
 * Evidence: Text 0x1A9E uses OK and Cancel (0x173C and 0x1649). Setting D_00209C10 makes
 *   func_0C8668 check the card before showing the question.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA220
 */
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern unsigned char D_00209C10;
typedef struct Obj Obj;
extern void func_1334F8(Obj *o);
extern int func_130310(int value);
extern void func_133548(Obj *o, int value);

void func_0C9498(Obj *o)
{
    func_1334F8(o);
    D_00209C00 = func_130310(0x1A9E);
    D_00209C04 = func_130310(0x173C);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 1;
    func_133548(o, 0x18);
}
