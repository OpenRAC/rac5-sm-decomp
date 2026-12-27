/* RAC5 role
 * Symbol: func_0C6298
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001EFF90 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7010
 */
struct Obj;
struct S;
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern char D_001EFF90;
extern void func_130FF0(struct Obj *p);
extern int func_12DE28(int id);
extern void func_131040(struct S *p, int v);

void func_0C6298(struct Obj *obj)
{
    func_130FF0(obj);
    D_001EFF80 = func_12DE28(0x1A9F);
    D_001EFF84 = func_12DE28(0x173C);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 1;
    func_131040((struct S *)obj, 0x18);
}
