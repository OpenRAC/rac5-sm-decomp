/* RAC5 role
 * Symbol: func_0D2B68
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_1439E8 supplies three adjacent string pointers starting at D_00249AC0.
 *   func_146C00 selects the next state.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D38F0
 */
struct Obj;
struct S;

extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern void func_146BB0(struct Obj *p);
extern void func_02A8B8(int i);
extern int func_1439E8(int id);
extern void func_146C00(struct S *p, int v);

void func_0D2B68(struct Obj *object)
{
    func_146BB0(object);
    func_02A8B8(0xB);
    D_00249AC0 = func_1439E8(0x1AC5);
    D_00249AC4 = func_1439E8(0x173C);
    D_00249AC8 = func_1439E8(0x1649);
    func_146C00((struct S *)object, 0x18);
}
