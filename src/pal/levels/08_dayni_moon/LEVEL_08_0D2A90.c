/* RAC5 role
 * Symbol: func_0D2A90
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00249AD0 enables the
 *   presence check in func_0D2150.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D3818
 */
struct Obj;
struct S;

extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern unsigned char D_00249AD0;

extern void func_146BB0(struct Obj *p);
extern int func_1439E8(int a0);
extern void func_146C00(struct S *p, int v);

void func_0D2A90(struct Obj *o)
{
    func_146BB0(o);
    D_00249AC0 = func_1439E8(0x1AA3);
    D_00249AC4 = func_1439E8(0x173B);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 1;
    func_146C00((struct S *)o, 0x18);
}
