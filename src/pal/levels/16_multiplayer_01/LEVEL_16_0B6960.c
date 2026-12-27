/* RAC5 role
 * Symbol: func_0B6960
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001AEC88 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7658
 */
struct Obj;
struct S;
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern char D_001AEC88;
extern void func_111D48(struct Obj *p);
extern int func_10F330(int id);
extern void func_111D98(struct S *p, int v);

void func_0B6960(struct Obj *obj)
{
    func_111D48(obj);
    D_001AEC78 = func_10F330(0x1A9F);
    D_001AEC7C = func_10F330(0x173C);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 1;
    func_111D98((struct S *)obj, 0x18);
}
