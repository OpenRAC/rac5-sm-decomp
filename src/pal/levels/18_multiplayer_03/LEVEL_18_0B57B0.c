/* RAC5 role
 * Symbol: func_0B57B0
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001B0108 enables the
 *   presence check in func_0B4E70.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B64A8
 */
struct Obj;
struct S;

extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern unsigned char D_001B0108;

extern void func_1109F8(struct Obj *p);
extern int func_10DFE0(int a0);
extern void func_110A48(struct S *p, int v);

void func_0B57B0(struct Obj *o)
{
    func_1109F8(o);
    D_001B00F8 = func_10DFE0(0x1AA3);
    D_001B00FC = func_10DFE0(0x173B);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 1;
    func_110A48((struct S *)o, 0x18);
}
