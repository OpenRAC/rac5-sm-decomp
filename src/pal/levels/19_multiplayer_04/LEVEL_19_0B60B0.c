/* RAC5 role
 * Symbol: func_0B60B0
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001AFE08 enables the
 *   presence check in func_0B5770.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6DA8
 */
struct Obj;
struct S;

extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern unsigned char D_001AFE08;

extern void func_1123E8(struct Obj *p);
extern int func_10F9D0(int a0);
extern void func_112438(struct S *p, int v);

void func_0B60B0(struct Obj *o)
{
    func_1123E8(o);
    D_001AFDF8 = func_10F9D0(0x1AA3);
    D_001AFDFC = func_10F9D0(0x173B);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 1;
    func_112438((struct S *)o, 0x18);
}
