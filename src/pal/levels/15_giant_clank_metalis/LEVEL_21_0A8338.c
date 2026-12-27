/* RAC5 role
 * Symbol: func_0A8338
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00155890 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A9010
 */
struct Obj;
struct S;
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern char D_00155890;
extern void func_0F4540(struct Obj *p);
extern int func_0F1378(int id);
extern void func_0F4590(struct S *p, int v);

void func_0A8338(struct Obj *obj)
{
    func_0F4540(obj);
    D_00155880 = func_0F1378(0x1A9F);
    D_00155884 = func_0F1378(0x173C);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 1;
    func_0F4590((struct S *)obj, 0x18);
}
