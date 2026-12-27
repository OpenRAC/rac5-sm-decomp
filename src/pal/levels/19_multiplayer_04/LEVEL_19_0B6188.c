/* RAC5 role
 * Symbol: func_0B6188
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_10F9D0 supplies three adjacent string pointers starting at D_001AFDF8.
 *   func_112438 selects the next state.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B6E80
 */
struct Obj;
struct S;

extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern void func_1123E8(struct Obj *p);
extern void func_027930(int i);
extern int func_10F9D0(int id);
extern void func_112438(struct S *p, int v);

void func_0B6188(struct Obj *object)
{
    func_1123E8(object);
    func_027930(0xB);
    D_001AFDF8 = func_10F9D0(0x1AC5);
    D_001AFDFC = func_10F9D0(0x173C);
    D_001AFE00 = func_10F9D0(0x1649);
    func_112438((struct S *)object, 0x18);
}
