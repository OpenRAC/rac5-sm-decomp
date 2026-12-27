/* RAC5 role
 * Symbol: func_0BE9E0
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_123C28 supplies three adjacent string pointers starting at D_001D4000.
 *   func_126E40 selects the next state.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BF6F8
 */
struct Obj;
struct S;

extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern void func_126DF0(struct Obj *p);
extern void func_027EB0(int i);
extern int func_123C28(int id);
extern void func_126E40(struct S *p, int v);

void func_0BE9E0(struct Obj *object)
{
    func_126DF0(object);
    func_027EB0(0xB);
    D_001D4000 = func_123C28(0x1AC5);
    D_001D4004 = func_123C28(0x173C);
    D_001D4008 = func_123C28(0x1649);
    func_126E40((struct S *)object, 0x18);
}
