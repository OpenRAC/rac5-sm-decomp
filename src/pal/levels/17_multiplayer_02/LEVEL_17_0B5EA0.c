/* RAC5 role
 * Symbol: func_0B5EA0
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001A2288 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6B98
 */
struct Obj;
struct S;
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern char D_001A2288;
extern void func_1112C0(struct Obj *p);
extern int func_10E8A8(int id);
extern void func_111310(struct S *p, int v);

void func_0B5EA0(struct Obj *obj)
{
    func_1112C0(obj);
    D_001A2278 = func_10E8A8(0x1A9F);
    D_001A227C = func_10E8A8(0x173C);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 1;
    func_111310((struct S *)obj, 0x18);
}
