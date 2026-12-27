/* RAC5 role
 * Symbol: func_0C9D50
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00214F10 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CAAD8
 */
struct Obj;
struct S;
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern char D_00214F10;
extern void func_138678(struct Obj *p);
extern int func_1354B0(int id);
extern void func_1386C8(struct S *p, int v);

void func_0C9D50(struct Obj *obj)
{
    func_138678(obj);
    D_00214F00 = func_1354B0(0x1A9F);
    D_00214F04 = func_1354B0(0x173C);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 1;
    func_1386C8((struct S *)obj, 0x18);
}
