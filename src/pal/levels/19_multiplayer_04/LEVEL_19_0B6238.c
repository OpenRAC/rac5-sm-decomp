/* RAC5 role
 * Symbol: func_0B6238
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001AFE08 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6F30
 */
struct Obj;
struct S;
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern char D_001AFE08;
extern void func_1123E8(struct Obj *p);
extern int func_10F9D0(int id);
extern void func_112438(struct S *p, int v);

void func_0B6238(struct Obj *obj)
{
    func_1123E8(obj);
    D_001AFDF8 = func_10F9D0(0x1A9F);
    D_001AFDFC = func_10F9D0(0x173C);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 1;
    func_112438((struct S *)obj, 0x18);
}
