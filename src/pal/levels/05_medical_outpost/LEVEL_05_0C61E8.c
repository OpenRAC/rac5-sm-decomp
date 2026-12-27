/* RAC5 role
 * Symbol: func_0C61E8
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_12DE28 supplies three adjacent string pointers starting at D_001EFF80.
 *   func_131040 selects the next state.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C6F60
 */
struct Obj;
struct S;

extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern void func_130FF0(struct Obj *p);
extern void func_028FB8(int i);
extern int func_12DE28(int id);
extern void func_131040(struct S *p, int v);

void func_0C61E8(struct Obj *object)
{
    func_130FF0(object);
    func_028FB8(0xB);
    D_001EFF80 = func_12DE28(0x1AC5);
    D_001EFF84 = func_12DE28(0x173C);
    D_001EFF88 = func_12DE28(0x1649);
    func_131040((struct S *)object, 0x18);
}
