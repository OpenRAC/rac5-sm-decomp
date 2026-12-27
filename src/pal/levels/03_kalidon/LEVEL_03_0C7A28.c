/* RAC5 role
 * Symbol: func_0C7A28
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_130878 supplies three adjacent string pointers starting at D_00219280.
 *   func_133A90 selects the next state.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C87B0
 */
struct Obj;
struct S;

extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern void func_133A40(struct Obj *p);
extern void func_02A138(int i);
extern int func_130878(int id);
extern void func_133A90(struct S *p, int v);

void func_0C7A28(struct Obj *object)
{
    func_133A40(object);
    func_02A138(0xB);
    D_00219280 = func_130878(0x1AC5);
    D_00219284 = func_130878(0x173C);
    D_00219288 = func_130878(0x1649);
    func_133A90((struct S *)object, 0x18);
}
