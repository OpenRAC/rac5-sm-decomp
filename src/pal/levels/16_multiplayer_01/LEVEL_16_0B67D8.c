/* RAC5 role
 * Symbol: func_0B67D8
 * Name: ConfirmSaveOverwrite
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to overwrite an existing save and require the card to remain
 *   present.
 * Evidence: Text 0x1AA3 offers Yes (0x173B) and Cancel (0x1649). D_001AEC88 enables the
 *   presence check in func_0B5E98.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B74D0
 */
struct Obj;
struct S;

extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern unsigned char D_001AEC88;

extern void func_111D48(struct Obj *p);
extern int func_10F330(int a0);
extern void func_111D98(struct S *p, int v);

void func_0B67D8(struct Obj *o)
{
    func_111D48(o);
    D_001AEC78 = func_10F330(0x1AA3);
    D_001AEC7C = func_10F330(0x173B);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 1;
    func_111D98((struct S *)o, 0x18);
}
