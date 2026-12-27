/* RAC5 role
 * Symbol: func_0C25F0
 * Name: ConfirmCardFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to format an unformatted card and dismiss the question if the card
 *   disappears.
 * Evidence: Text 0x1A9F uses OK and Cancel (0x173C and 0x1649). D_001EFB10 enables the
 *   card check for state 24.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3368
 */
struct Obj;
struct S;
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern char D_001EFB10;
extern void func_12BD48(struct Obj *p);
extern int func_128B80(int id);
extern void func_12BD98(struct S *p, int v);

void func_0C25F0(struct Obj *obj)
{
    func_12BD48(obj);
    D_001EFB00 = func_128B80(0x1A9F);
    D_001EFB04 = func_128B80(0x173C);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 1;
    func_12BD98((struct S *)obj, 0x18);
}
