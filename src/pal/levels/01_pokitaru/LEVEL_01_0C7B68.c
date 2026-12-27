/* RAC5 role
 * Symbol: func_0C7B68
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00200C10 enables the
 *   presence check in func_0C7228.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C88F0
 */
struct Obj;
struct S;

extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern unsigned char D_00200C10;

extern void func_135678(struct Obj *p);
extern int func_1324B0(int a0);
extern void func_1356C8(struct S *p, int v);

void func_0C7B68(struct Obj *o)
{
    func_135678(o);
    D_00200C00 = func_1324B0(0x1AA3);
    D_00200C04 = func_1324B0(0x173B);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 1;
    func_1356C8((struct S *)o, 0x18);
}
