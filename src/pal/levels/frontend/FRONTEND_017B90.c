/* RAC5 role
 * Symbol: func_017B90
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00030490 enables the
 *   presence check in func_017228.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018D08
 */
struct Obj;
struct S;

extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern unsigned char D_00030490;

extern void func_022938(struct Obj *p);
extern int func_01F778(int a0);
extern void func_022988(struct S *p, int v);

void func_017B90(struct Obj *o)
{
    func_022938(o);
    D_00030480 = func_01F778(0x1AA3);
    D_00030484 = func_01F778(0x173B);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 1;
    func_022988((struct S *)o, 0x18);
}
