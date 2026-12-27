/* RAC5 role
 * Symbol: func_0A0D08
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00111368 enables the
 *   presence check in func_0A03C8.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1990
 */
struct Obj;
struct S;

extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern unsigned char D_00111368;

extern void func_0E4B30(struct Obj *p);
extern int func_0E2118(int a0);
extern void func_0E4B80(struct S *p, int v);

void func_0A0D08(struct Obj *o)
{
    func_0E4B30(o);
    D_00111358 = func_0E2118(0x1AA3);
    D_0011135C = func_0E2118(0x173B);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 1;
    func_0E4B80((struct S *)o, 0x18);
}
