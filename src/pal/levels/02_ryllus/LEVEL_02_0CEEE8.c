/* RAC5 role
 * Symbol: func_0CEEE8
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00215BD0 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CFC70
 */
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern unsigned char D_00215BD0;

struct Obj;
struct S;
extern void func_13BA28(struct Obj *p);
extern int func_138860(int index);
extern void func_13BA78(struct S *p, int v);

void func_0CEEE8(struct Obj *p)
{
    func_13BA28(p);
    D_00215BC0 = func_138860(0x1ACB);
    D_00215BC4 = func_138860(0x1758);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 0;
    func_13BA78((struct S *)p, 0x18);
}
