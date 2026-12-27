/* RAC5 role
 * Symbol: func_0A81B0
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00155890 enables the
 *   presence check in func_0A7870.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A8E88
 */
struct Obj;
struct S;

extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern unsigned char D_00155890;

extern void func_0F4540(struct Obj *p);
extern int func_0F1378(int a0);
extern void func_0F4590(struct S *p, int v);

void func_0A81B0(struct Obj *o)
{
    func_0F4540(o);
    D_00155880 = func_0F1378(0x1AA3);
    D_00155884 = func_0F1378(0x173B);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 1;
    func_0F4590((struct S *)o, 0x18);
}
