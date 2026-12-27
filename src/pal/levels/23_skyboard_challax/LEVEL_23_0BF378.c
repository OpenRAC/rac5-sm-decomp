/* RAC5 role
 * Symbol: func_0BF378
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001D4010 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C0090
 */
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern unsigned char D_001D4010;

struct Obj;
struct S;
extern void func_126DF0(struct Obj *p);
extern int func_123C28(int index);
extern void func_126E40(struct S *p, int v);

void func_0BF378(struct Obj *p)
{
    func_126DF0(p);
    D_001D4000 = func_123C28(0x1ACB);
    D_001D4004 = func_123C28(0x1758);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 0;
    func_126E40((struct S *)p, 0x18);
}
