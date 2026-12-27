/* RAC5 role
 * Symbol: func_0C83C0
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00219290 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C9148
 */
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern unsigned char D_00219290;

struct Obj;
struct S;
extern void func_133A40(struct Obj *p);
extern int func_130878(int index);
extern void func_133A90(struct S *p, int v);

void func_0C83C0(struct Obj *p)
{
    func_133A40(p);
    D_00219280 = func_130878(0x1ACB);
    D_00219284 = func_130878(0x1758);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 0;
    func_133A90((struct S *)p, 0x18);
}
