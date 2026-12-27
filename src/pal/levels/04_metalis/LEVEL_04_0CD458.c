/* RAC5 role
 * Symbol: func_0CD458
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_13E930 supplies three adjacent string pointers starting at D_0021A0C0.
 *   func_141B48 selects the next state.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CE1E0
 */
struct Obj;
struct S;

extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern void func_141AF8(struct Obj *p);
extern void func_029DE8(int i);
extern int func_13E930(int id);
extern void func_141B48(struct S *p, int v);

void func_0CD458(struct Obj *object)
{
    func_141AF8(object);
    func_029DE8(0xB);
    D_0021A0C0 = func_13E930(0x1AC5);
    D_0021A0C4 = func_13E930(0x173C);
    D_0021A0C8 = func_13E930(0x1649);
    func_141B48((struct S *)object, 0x18);
}
