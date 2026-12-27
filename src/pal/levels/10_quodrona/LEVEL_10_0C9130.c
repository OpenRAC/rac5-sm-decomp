/* RAC5 role
 * Symbol: func_0C9130
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00209C10 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9EB8
 */
struct Obj;
struct S;
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern char D_00209C10;
extern void func_1334F8(struct Obj *p);
extern int func_130310(int id);
extern void func_133548(struct S *p, int v);

void func_0C9130(struct Obj *obj)
{
    func_1334F8(obj);
    D_00209C00 = func_130310(0x1A9F);
    D_00209C04 = func_130310(0x173C);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 1;
    func_133548((struct S *)obj, 0x18);
}
