/* RAC5 role
 * Symbol: func_0C7CF0
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00200C10 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8A78
 */
struct Obj;
struct S;
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern char D_00200C10;
extern void func_135678(struct Obj *p);
extern int func_1324B0(int id);
extern void func_1356C8(struct S *p, int v);

void func_0C7CF0(struct Obj *obj)
{
    func_135678(obj);
    D_00200C00 = func_1324B0(0x1A9F);
    D_00200C04 = func_1324B0(0x173C);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 1;
    func_1356C8((struct S *)obj, 0x18);
}
