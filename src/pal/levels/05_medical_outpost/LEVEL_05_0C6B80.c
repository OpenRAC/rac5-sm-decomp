/* RAC5 role
 * Symbol: func_0C6B80
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001EFF90 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C78F8
 */
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern unsigned char D_001EFF90;

struct Obj;
struct S;
extern void func_130FF0(struct Obj *p);
extern int func_12DE28(int index);
extern void func_131040(struct S *p, int v);

void func_0C6B80(struct Obj *p)
{
    func_130FF0(p);
    D_001EFF80 = func_12DE28(0x1ACB);
    D_001EFF84 = func_12DE28(0x1758);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 0;
    func_131040((struct S *)p, 0x18);
}
