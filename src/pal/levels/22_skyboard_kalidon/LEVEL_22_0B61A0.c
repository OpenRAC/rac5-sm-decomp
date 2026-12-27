/* RAC5 role
 * Symbol: func_0B61A0
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_0015FF90 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6EB8
 */
struct Obj;
struct S;
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern char D_0015FF90;
extern void func_10CB48(struct Obj *p);
extern int func_109980(int id);
extern void func_10CB98(struct S *p, int v);

void func_0B61A0(struct Obj *obj)
{
    func_10CB48(obj);
    D_0015FF80 = func_109980(0x1A9F);
    D_0015FF84 = func_109980(0x173C);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 1;
    func_10CB98((struct S *)obj, 0x18);
}
