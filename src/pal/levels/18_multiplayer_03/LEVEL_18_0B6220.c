/* RAC5 role
 * Symbol: func_0B6220
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001B0108 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6F18
 */
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern unsigned char D_001B0108;

struct Obj;
struct S;
extern void func_1109F8(struct Obj *p);
extern int func_10DFE0(int index);
extern void func_110A48(struct S *p, int v);

void func_0B6220(struct Obj *p)
{
    func_1109F8(p);
    D_001B00F8 = func_10DFE0(0x1ACB);
    D_001B00FC = func_10DFE0(0x1758);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 0;
    func_110A48((struct S *)p, 0x18);
}
