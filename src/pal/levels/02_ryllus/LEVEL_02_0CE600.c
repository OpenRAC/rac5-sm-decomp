/* RAC5 role
 * Symbol: func_0CE600
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00215BD0 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF388
 */
struct Obj;
struct S;
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern char D_00215BD0;
extern void func_13BA28(struct Obj *p);
extern int func_138860(int id);
extern void func_13BA78(struct S *p, int v);

void func_0CE600(struct Obj *obj)
{
    func_13BA28(obj);
    D_00215BC0 = func_138860(0x1A9F);
    D_00215BC4 = func_138860(0x173C);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 1;
    func_13BA78((struct S *)obj, 0x18);
}
