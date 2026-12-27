/* RAC5 role
 * Symbol: func_0C9080
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_130310 supplies three adjacent string pointers starting at D_00209C00.
 *   func_133548 selects the next state.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0C9E08
 */
struct Obj;
struct S;

extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern void func_1334F8(struct Obj *p);
extern void func_02A118(int i);
extern int func_130310(int id);
extern void func_133548(struct S *p, int v);

void func_0C9080(struct Obj *object)
{
    func_1334F8(object);
    func_02A118(0xB);
    D_00209C00 = func_130310(0x1AC5);
    D_00209C04 = func_130310(0x173C);
    D_00209C08 = func_130310(0x1649);
    func_133548((struct S *)object, 0x18);
}
