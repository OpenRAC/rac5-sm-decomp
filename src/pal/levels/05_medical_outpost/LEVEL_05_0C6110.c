/* RAC5 role
 * Symbol: func_0C6110
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001EFF90 enables the
 *   presence check in func_0C57D0.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6E88
 */
struct Obj;
struct S;

extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern unsigned char D_001EFF90;

extern void func_130FF0(struct Obj *p);
extern int func_12DE28(int a0);
extern void func_131040(struct S *p, int v);

void func_0C6110(struct Obj *o)
{
    func_130FF0(o);
    D_001EFF80 = func_12DE28(0x1AA3);
    D_001EFF84 = func_12DE28(0x173B);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 1;
    func_131040((struct S *)o, 0x18);
}
