/* RAC5 role
 * Symbol: func_0C7AD8
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00219290 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8860
 */
struct Obj;
struct S;
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern char D_00219290;
extern void func_133A40(struct Obj *p);
extern int func_130878(int id);
extern void func_133A90(struct S *p, int v);

void func_0C7AD8(struct Obj *obj)
{
    func_133A40(obj);
    D_00219280 = func_130878(0x1A9F);
    D_00219284 = func_130878(0x173C);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 1;
    func_133A90((struct S *)obj, 0x18);
}
