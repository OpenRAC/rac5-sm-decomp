/* RAC5 role
 * Symbol: func_0B6A88
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_0015FF90 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B77A0
 */
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern unsigned char D_0015FF90;

struct Obj;
struct S;
extern void func_10CB48(struct Obj *p);
extern int func_109980(int index);
extern void func_10CB98(struct S *p, int v);

void func_0B6A88(struct Obj *p)
{
    func_10CB48(p);
    D_0015FF80 = func_109980(0x1ACB);
    D_0015FF84 = func_109980(0x1758);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 0;
    func_10CB98((struct S *)p, 0x18);
}
