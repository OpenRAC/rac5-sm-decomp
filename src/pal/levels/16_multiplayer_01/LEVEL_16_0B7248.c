/* RAC5 role
 * Symbol: func_0B7248
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001AEC88 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7F40
 */
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern unsigned char D_001AEC88;

struct Obj;
struct S;
extern void func_111D48(struct Obj *p);
extern int func_10F330(int index);
extern void func_111D98(struct S *p, int v);

void func_0B7248(struct Obj *p)
{
    func_111D48(p);
    D_001AEC78 = func_10F330(0x1ACB);
    D_001AEC7C = func_10F330(0x1758);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 0;
    func_111D98((struct S *)p, 0x18);
}
