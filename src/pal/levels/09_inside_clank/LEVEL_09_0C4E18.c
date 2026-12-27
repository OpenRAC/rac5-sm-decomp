/* RAC5 role
 * Symbol: func_0C4E18
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001EAA10 enables the
 *   presence check in func_0C44D8.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5BA0
 */
struct Obj;
struct S;

extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern unsigned char D_001EAA10;

extern void func_12E610(struct Obj *p);
extern int func_12B448(int a0);
extern void func_12E660(struct S *p, int v);

void func_0C4E18(struct Obj *o)
{
    func_12E610(o);
    D_001EAA00 = func_12B448(0x1AA3);
    D_001EAA04 = func_12B448(0x173B);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 1;
    func_12E660((struct S *)o, 0x18);
}
