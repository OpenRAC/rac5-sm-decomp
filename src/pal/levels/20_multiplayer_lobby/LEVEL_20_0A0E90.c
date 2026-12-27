/* RAC5 role
 * Symbol: func_0A0E90
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00111368 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1B18
 */
struct Obj;
struct S;
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern char D_00111368;
extern void func_0E4B30(struct Obj *p);
extern int func_0E2118(int id);
extern void func_0E4B80(struct S *p, int v);

void func_0A0E90(struct Obj *obj)
{
    func_0E4B30(obj);
    D_00111358 = func_0E2118(0x1A9F);
    D_0011135C = func_0E2118(0x173C);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 1;
    func_0E4B80((struct S *)obj, 0x18);
}
