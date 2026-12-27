/* RAC5 role
 * Symbol: func_0CE478
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00215BD0 enables the
 *   presence check in func_0CDB38.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF200
 */
struct Obj;
struct S;

extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern unsigned char D_00215BD0;

extern void func_13BA28(struct Obj *p);
extern int func_138860(int a0);
extern void func_13BA78(struct S *p, int v);

void func_0CE478(struct Obj *o)
{
    func_13BA28(o);
    D_00215BC0 = func_138860(0x1AA3);
    D_00215BC4 = func_138860(0x173B);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 1;
    func_13BA78((struct S *)o, 0x18);
}
