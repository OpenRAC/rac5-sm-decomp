/* RAC5 role
 * Symbol: func_0C8FA8
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00209C10 enables the
 *   presence check in func_0C8668.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9D30
 */
struct Obj;
struct S;

extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern unsigned char D_00209C10;

extern void func_1334F8(struct Obj *p);
extern int func_130310(int a0);
extern void func_133548(struct S *p, int v);

void func_0C8FA8(struct Obj *o)
{
    func_1334F8(o);
    D_00209C00 = func_130310(0x1AA3);
    D_00209C04 = func_130310(0x173B);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 1;
    func_133548((struct S *)o, 0x18);
}
