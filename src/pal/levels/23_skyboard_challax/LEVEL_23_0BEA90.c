/* RAC5 role
 * Symbol: func_0BEA90
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001D4010 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BF7A8
 */
struct Obj;
struct S;
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern char D_001D4010;
extern void func_126DF0(struct Obj *p);
extern int func_123C28(int id);
extern void func_126E40(struct S *p, int v);

void func_0BEA90(struct Obj *obj)
{
    func_126DF0(obj);
    D_001D4000 = func_123C28(0x1A9F);
    D_001D4004 = func_123C28(0x173C);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 1;
    func_126E40((struct S *)obj, 0x18);
}
