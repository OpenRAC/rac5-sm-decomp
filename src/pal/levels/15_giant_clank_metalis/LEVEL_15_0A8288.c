/* RAC5 role
 * Symbol: func_0A8288
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_0F1378 supplies three adjacent string pointers starting at D_00155880.
 *   func_0F4590 selects the next state.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A8F60
 */
struct Obj;
struct S;

extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern void func_0F4540(struct Obj *p);
extern void func_023B18(int i);
extern int func_0F1378(int id);
extern void func_0F4590(struct S *p, int v);

void func_0A8288(struct Obj *object)
{
    func_0F4540(object);
    func_023B18(0xB);
    D_00155880 = func_0F1378(0x1AC5);
    D_00155884 = func_0F1378(0x173C);
    D_00155888 = func_0F1378(0x1649);
    func_0F4590((struct S *)object, 0x18);
}
