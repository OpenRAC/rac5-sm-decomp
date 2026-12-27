/* RAC5 role
 * Symbol: func_0CD508
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_0021A0D0 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE290
 */
struct Obj;
struct S;
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern char D_0021A0D0;
extern void func_141AF8(struct Obj *p);
extern int func_13E930(int id);
extern void func_141B48(struct S *p, int v);

void func_0CD508(struct Obj *obj)
{
    func_141AF8(obj);
    D_0021A0C0 = func_13E930(0x1A9F);
    D_0021A0C4 = func_13E930(0x173C);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 1;
    func_141B48((struct S *)obj, 0x18);
}
