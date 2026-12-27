/* RAC5 role
 * Symbol: func_0C4EF0
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_12B448 supplies three adjacent string pointers starting at D_001EAA00.
 *   func_12E660 selects the next state.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5C78
 */
struct Obj;
struct S;

extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern void func_12E610(struct Obj *p);
extern void func_0291A8(int i);
extern int func_12B448(int id);
extern void func_12E660(struct S *p, int v);

void func_0C4EF0(struct Obj *object)
{
    func_12E610(object);
    func_0291A8(0xB);
    D_001EAA00 = func_12B448(0x1AC5);
    D_001EAA04 = func_12B448(0x173C);
    D_001EAA08 = func_12B448(0x1649);
    func_12E660((struct S *)object, 0x18);
}
