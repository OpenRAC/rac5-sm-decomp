/* RAC5 role
 * Symbol: func_0C15B8
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001D1890 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C22E0
 */
struct Obj;
struct S;
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern char D_001D1890;
extern void func_12B178(struct Obj *p);
extern int func_127FB0(int id);
extern void func_12B1C8(struct S *p, int v);

void func_0C15B8(struct Obj *obj)
{
    func_12B178(obj);
    D_001D1880 = func_127FB0(0x1A9F);
    D_001D1884 = func_127FB0(0x173C);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 1;
    func_12B1C8((struct S *)obj, 0x18);
}
