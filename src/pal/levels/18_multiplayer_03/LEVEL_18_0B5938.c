/* RAC5 role
 * Symbol: func_0B5938
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001B0108 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6630
 */
struct Obj;
struct S;
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern char D_001B0108;
extern void func_1109F8(struct Obj *p);
extern int func_10DFE0(int id);
extern void func_110A48(struct S *p, int v);

void func_0B5938(struct Obj *obj)
{
    func_1109F8(obj);
    D_001B00F8 = func_10DFE0(0x1A9F);
    D_001B00FC = func_10DFE0(0x173C);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 1;
    func_110A48((struct S *)obj, 0x18);
}
