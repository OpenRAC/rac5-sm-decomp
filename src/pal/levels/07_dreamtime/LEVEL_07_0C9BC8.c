/* RAC5 role
 * Symbol: func_0C9BC8
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_00214F10 enables the
 *   presence check in func_0C9288.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CA950
 */
struct Obj;
struct S;

extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern unsigned char D_00214F10;

extern void func_138678(struct Obj *p);
extern int func_1354B0(int a0);
extern void func_1386C8(struct S *p, int v);

void func_0C9BC8(struct Obj *o)
{
    func_138678(o);
    D_00214F00 = func_1354B0(0x1AA3);
    D_00214F04 = func_1354B0(0x173B);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 1;
    func_1386C8((struct S *)o, 0x18);
}
