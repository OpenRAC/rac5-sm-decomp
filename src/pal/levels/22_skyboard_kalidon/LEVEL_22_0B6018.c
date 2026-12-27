/* RAC5 role
 * Symbol: func_0B6018
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_0015FF90 enables the
 *   presence check in func_0B56D8.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6D30
 */
struct Obj;
struct S;

extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern unsigned char D_0015FF90;

extern void func_10CB48(struct Obj *p);
extern int func_109980(int a0);
extern void func_10CB98(struct S *p, int v);

void func_0B6018(struct Obj *o)
{
    func_10CB48(o);
    D_0015FF80 = func_109980(0x1AA3);
    D_0015FF84 = func_109980(0x173B);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 1;
    func_10CB98((struct S *)o, 0x18);
}
