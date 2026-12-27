/* RAC5 role
 * Symbol: func_017D10
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00030490 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, FRONTEND.REL + 0x018E88
 */
struct Obj;
struct S;
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern char D_00030490;
extern void func_022938(struct Obj *p);
extern int func_01F778(int id);
extern void func_022988(struct S *p, int v);

void func_017D10(struct Obj *obj)
{
    func_022938(obj);
    D_00030480 = func_01F778(0x1A9F);
    D_00030484 = func_01F778(0x173C);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 1;
    func_022988((struct S *)obj, 0x18);
}
