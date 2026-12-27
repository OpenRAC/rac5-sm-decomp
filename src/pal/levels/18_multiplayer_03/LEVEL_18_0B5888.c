/* RAC5 role
 * Symbol: func_0B5888
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_10DFE0 supplies three adjacent string pointers starting at D_001B00F8.
 *   func_110A48 selects the next state.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6580
 */
struct Obj;
struct S;

extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern void func_1109F8(struct Obj *p);
extern void func_027338(int i);
extern int func_10DFE0(int id);
extern void func_110A48(struct S *p, int v);

void func_0B5888(struct Obj *object)
{
    func_1109F8(object);
    func_027338(0xB);
    D_001B00F8 = func_10DFE0(0x1AC5);
    D_001B00FC = func_10DFE0(0x173C);
    D_001B0100 = func_10DFE0(0x1649);
    func_110A48((struct S *)object, 0x18);
}
