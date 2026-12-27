/* RAC5 role
 * Symbol: func_0B5D18
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001A2288 enables the
 *   presence check in func_0B53D8.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6A10
 */
struct Obj;
struct S;

extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern unsigned char D_001A2288;

extern void func_1112C0(struct Obj *p);
extern int func_10E8A8(int a0);
extern void func_111310(struct S *p, int v);

void func_0B5D18(struct Obj *o)
{
    func_1112C0(o);
    D_001A2278 = func_10E8A8(0x1AA3);
    D_001A227C = func_10E8A8(0x173B);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 1;
    func_111310((struct S *)o, 0x18);
}
