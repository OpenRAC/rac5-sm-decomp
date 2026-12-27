/* RAC5 role
 * Symbol: func_0C1430
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001D1890 enables the
 *   presence check in func_0C0AF0.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2158
 */
struct Obj;
struct S;

extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern unsigned char D_001D1890;

extern void func_12B178(struct Obj *p);
extern int func_127FB0(int a0);
extern void func_12B1C8(struct S *p, int v);

void func_0C1430(struct Obj *o)
{
    func_12B178(o);
    D_001D1880 = func_127FB0(0x1AA3);
    D_001D1884 = func_127FB0(0x173B);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 1;
    func_12B1C8((struct S *)o, 0x18);
}
