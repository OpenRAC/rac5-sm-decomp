/* RAC5 role
 * Symbol: func_0CA638
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00214F10 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB3C0
 */
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern unsigned char D_00214F10;

struct Obj;
struct S;
extern void func_138678(struct Obj *p);
extern int func_1354B0(int index);
extern void func_1386C8(struct S *p, int v);

void func_0CA638(struct Obj *p)
{
    func_138678(p);
    D_00214F00 = func_1354B0(0x1ACB);
    D_00214F04 = func_1354B0(0x1758);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 0;
    func_1386C8((struct S *)p, 0x18);
}
