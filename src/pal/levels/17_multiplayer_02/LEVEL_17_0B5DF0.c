/* RAC5 role
 * Symbol: func_0B5DF0
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_10E8A8 supplies three adjacent string pointers starting at D_001A2278.
 *   func_111310 selects the next state.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B6AE8
 */
struct Obj;
struct S;

extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern void func_1112C0(struct Obj *p);
extern void func_027708(int i);
extern int func_10E8A8(int id);
extern void func_111310(struct S *p, int v);

void func_0B5DF0(struct Obj *object)
{
    func_1112C0(object);
    func_027708(0xB);
    D_001A2278 = func_10E8A8(0x1AC5);
    D_001A227C = func_10E8A8(0x173C);
    D_001A2280 = func_10E8A8(0x1649);
    func_111310((struct S *)object, 0x18);
}
