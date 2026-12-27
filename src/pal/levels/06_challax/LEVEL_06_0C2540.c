/* RAC5 role
 * Symbol: func_0C2540
 * Name: PrepareCardConfirmation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Resets the menu object and loads prompt 0x1AC5 with choices 0x173C and
 *   0x1649 before entering state 24.
 * Evidence: func_128B80 supplies three adjacent string pointers starting at D_001EFB00.
 *   func_12BD98 selects the next state.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C32B8
 */
struct Obj;
struct S;

extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern void func_12BD48(struct Obj *p);
extern void func_028728(int i);
extern int func_128B80(int id);
extern void func_12BD98(struct S *p, int v);

void func_0C2540(struct Obj *object)
{
    func_12BD48(object);
    func_028728(0xB);
    D_001EFB00 = func_128B80(0x1AC5);
    D_001EFB04 = func_128B80(0x173C);
    D_001EFB08 = func_128B80(0x1649);
    func_12BD98((struct S *)object, 0x18);
}
