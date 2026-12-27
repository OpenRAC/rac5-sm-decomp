/* RAC5 role
 * Symbol: func_0CE550
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_138860 supplies three adjacent string pointers starting at D_00215BC0.
 *   func_13BA78 selects the next state.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF2D8
 */
struct Obj;
struct S;

extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern void func_13BA28(struct Obj *p);
extern void func_02AB08(int i);
extern int func_138860(int id);
extern void func_13BA78(struct S *p, int v);

void func_0CE550(struct Obj *object)
{
    func_13BA28(object);
    func_02AB08(0xB);
    D_00215BC0 = func_138860(0x1AC5);
    D_00215BC4 = func_138860(0x173C);
    D_00215BC8 = func_138860(0x1649);
    func_13BA78((struct S *)object, 0x18);
}
