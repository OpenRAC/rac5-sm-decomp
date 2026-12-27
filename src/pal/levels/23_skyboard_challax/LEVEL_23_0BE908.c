/* RAC5 role
 * Symbol: func_0BE908
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001D4010 enables the
 *   presence check in func_0BDFC8.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BF620
 */
struct Obj;
struct S;

extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern unsigned char D_001D4010;

extern void func_126DF0(struct Obj *p);
extern int func_123C28(int a0);
extern void func_126E40(struct S *p, int v);

void func_0BE908(struct Obj *o)
{
    func_126DF0(o);
    D_001D4000 = func_123C28(0x1AA3);
    D_001D4004 = func_123C28(0x173B);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 1;
    func_126E40((struct S *)o, 0x18);
}
