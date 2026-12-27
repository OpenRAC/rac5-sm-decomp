/* RAC5 role
 * Symbol: func_0C9CA0
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_1354B0 supplies three adjacent string pointers starting at D_00214F00.
 *   func_1386C8 selects the next state.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CAA28
 */
struct Obj;
struct S;

extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern void func_138678(struct Obj *p);
extern void func_02A680(int i);
extern int func_1354B0(int id);
extern void func_1386C8(struct S *p, int v);

void func_0C9CA0(struct Obj *object)
{
    func_138678(object);
    func_02A680(0xB);
    D_00214F00 = func_1354B0(0x1AC5);
    D_00214F04 = func_1354B0(0x173C);
    D_00214F08 = func_1354B0(0x1649);
    func_1386C8((struct S *)object, 0x18);
}
