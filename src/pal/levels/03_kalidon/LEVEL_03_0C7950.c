/* RAC5 role
 * Symbol: func_0C7950
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00219290 enables the
 *   presence check in func_0C7010.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C86D8
 */
struct Obj;
struct S;

extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern unsigned char D_00219290;

extern void func_133A40(struct Obj *p);
extern int func_130878(int a0);
extern void func_133A90(struct S *p, int v);

void func_0C7950(struct Obj *o)
{
    func_133A40(o);
    D_00219280 = func_130878(0x1AA3);
    D_00219284 = func_130878(0x173B);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 1;
    func_133A90((struct S *)o, 0x18);
}
