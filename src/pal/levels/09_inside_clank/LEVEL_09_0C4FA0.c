/* RAC5 role
 * Symbol: func_0C4FA0
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001EAA10 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5D28
 */
struct Obj;
struct S;
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern char D_001EAA10;
extern void func_12E610(struct Obj *p);
extern int func_12B448(int id);
extern void func_12E660(struct S *p, int v);

void func_0C4FA0(struct Obj *obj)
{
    func_12E610(obj);
    D_001EAA00 = func_12B448(0x1A9F);
    D_001EAA04 = func_12B448(0x173C);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 1;
    func_12E660((struct S *)obj, 0x18);
}
