/* RAC5 role
 * Symbol: func_0C7C40
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_1324B0 supplies three adjacent string pointers starting at D_00200C00.
 *   func_1356C8 selects the next state.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C89C8
 */
struct Obj;
struct S;

extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern void func_135678(struct Obj *p);
extern void func_02A340(int i);
extern int func_1324B0(int id);
extern void func_1356C8(struct S *p, int v);

void func_0C7C40(struct Obj *object)
{
    func_135678(object);
    func_02A340(0xB);
    D_00200C00 = func_1324B0(0x1AC5);
    D_00200C04 = func_1324B0(0x173C);
    D_00200C08 = func_1324B0(0x1649);
    func_1356C8((struct S *)object, 0x18);
}
