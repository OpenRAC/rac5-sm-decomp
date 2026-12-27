/* RAC5 role
 * Symbol: func_018610
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00030490 is cleared for state 24.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019788
 */
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern unsigned char D_00030490;

struct Obj;
struct S;
extern void func_022938(struct Obj *p);
extern int func_01F778(int index);
extern void func_022988(struct S *p, int v);

void func_018610(struct Obj *p)
{
    func_022938(p);
    D_00030480 = func_01F778(0x1ACB);
    D_00030484 = func_01F778(0x1758);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 0;
    func_022988((struct S *)p, 0x18);
}
