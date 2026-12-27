/* RAC5 role
 * Symbol: func_0C2468
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001EFB10 enables the
 *   presence check in func_0C1B28.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C31E0
 */
struct Obj;
struct S;

extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern unsigned char D_001EFB10;

extern void func_12BD48(struct Obj *p);
extern int func_128B80(int a0);
extern void func_12BD98(struct S *p, int v);

void func_0C2468(struct Obj *o)
{
    func_12BD48(o);
    D_001EFB00 = func_128B80(0x1AA3);
    D_001EFB04 = func_128B80(0x173B);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 1;
    func_12BD98((struct S *)o, 0x18);
}
