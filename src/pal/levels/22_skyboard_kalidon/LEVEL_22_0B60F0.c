/* RAC5 role
 * Symbol: func_0B60F0
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_109980 supplies three adjacent string pointers starting at D_0015FF80.
 *   func_10CB98 selects the next state.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B6E08
 */
struct Obj;
struct S;

extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern void func_10CB48(struct Obj *p);
extern void func_0248D8(int i);
extern int func_109980(int id);
extern void func_10CB98(struct S *p, int v);

void func_0B60F0(struct Obj *object)
{
    func_10CB48(object);
    func_0248D8(0xB);
    D_0015FF80 = func_109980(0x1AC5);
    D_0015FF84 = func_109980(0x173C);
    D_0015FF88 = func_109980(0x1649);
    func_10CB98((struct S *)object, 0x18);
}
