/* RAC5 role
 * Symbol: func_0B68B0
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_10F330 supplies three adjacent string pointers starting at D_001AEC78.
 *   func_111D98 selects the next state.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B75A8
 */
struct Obj;
struct S;

extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern void func_111D48(struct Obj *p);
extern void func_027D88(int i);
extern int func_10F330(int id);
extern void func_111D98(struct S *p, int v);

void func_0B68B0(struct Obj *object)
{
    func_111D48(object);
    func_027D88(0xB);
    D_001AEC78 = func_10F330(0x1AC5);
    D_001AEC7C = func_10F330(0x173C);
    D_001AEC80 = func_10F330(0x1649);
    func_111D98((struct S *)object, 0x18);
}
