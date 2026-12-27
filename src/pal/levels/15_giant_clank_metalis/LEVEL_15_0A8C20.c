/* RAC5 role
 * Symbol: func_0A8C20
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00155890 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A98F8
 */
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern unsigned char D_00155890;

struct Obj;
struct S;
extern void func_0F4540(struct Obj *p);
extern int func_0F1378(int index);
extern void func_0F4590(struct S *p, int v);

void func_0A8C20(struct Obj *p)
{
    func_0F4540(p);
    D_00155880 = func_0F1378(0x1ACB);
    D_00155884 = func_0F1378(0x1758);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 0;
    func_0F4590((struct S *)p, 0x18);
}
