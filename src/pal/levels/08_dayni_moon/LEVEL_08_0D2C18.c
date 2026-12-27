/* RAC5 role
 * Symbol: func_0D2C18
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_00249AD0 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D39A0
 */
struct Obj;
struct S;
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern char D_00249AD0;
extern void func_146BB0(struct Obj *p);
extern int func_1439E8(int id);
extern void func_146C00(struct S *p, int v);

void func_0D2C18(struct Obj *obj)
{
    func_146BB0(obj);
    D_00249AC0 = func_1439E8(0x1A9F);
    D_00249AC4 = func_1439E8(0x173C);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 1;
    func_146C00((struct S *)obj, 0x18);
}
