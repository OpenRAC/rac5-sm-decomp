/* RAC5 role
 * Symbol: func_0C1508
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_127FB0 supplies three adjacent string pointers starting at D_001D1880.
 *   func_12B1C8 selects the next state.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2230
 */
struct Obj;
struct S;

extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern void func_12B178(struct Obj *p);
extern void func_027880(int i);
extern int func_127FB0(int id);
extern void func_12B1C8(struct S *p, int v);

void func_0C1508(struct Obj *object)
{
    func_12B178(object);
    func_027880(0xB);
    D_001D1880 = func_127FB0(0x1AC5);
    D_001D1884 = func_127FB0(0x173C);
    D_001D1888 = func_127FB0(0x1649);
    func_12B1C8((struct S *)object, 0x18);
}
