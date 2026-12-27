/* RAC5 role
 * Symbol: func_0D3500
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00249AD0 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4288
 */
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern unsigned char D_00249AD0;

struct Obj;
struct S;
extern void func_146BB0(struct Obj *p);
extern int func_1439E8(int index);
extern void func_146C00(struct S *p, int v);

void func_0D3500(struct Obj *p)
{
    func_146BB0(p);
    D_00249AC0 = func_1439E8(0x1ACB);
    D_00249AC4 = func_1439E8(0x1758);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 0;
    func_146C00((struct S *)p, 0x18);
}
