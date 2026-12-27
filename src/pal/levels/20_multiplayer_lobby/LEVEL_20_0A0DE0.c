/* RAC5 role
 * Symbol: func_0A0DE0
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_0E2118 supplies three adjacent string pointers starting at D_00111358.
 *   func_0E4B80 selects the next state.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A1A68
 */
struct Obj;
struct S;

extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern void func_0E4B30(struct Obj *p);
extern void func_024890(int i);
extern int func_0E2118(int id);
extern void func_0E4B80(struct S *p, int v);

void func_0A0DE0(struct Obj *object)
{
    func_0E4B30(object);
    func_024890(0xB);
    D_00111358 = func_0E2118(0x1AC5);
    D_0011135C = func_0E2118(0x173C);
    D_00111360 = func_0E2118(0x1649);
    func_0E4B80((struct S *)object, 0x18);
}
