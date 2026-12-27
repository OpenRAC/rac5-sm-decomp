/* RAC5 role
 * Symbol: func_0C85D8
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00200C10 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9360
 */
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern unsigned char D_00200C10;

struct Obj;
struct S;
extern void func_135678(struct Obj *p);
extern int func_1324B0(int index);
extern void func_1356C8(struct S *p, int v);

void func_0C85D8(struct Obj *p)
{
    func_135678(p);
    D_00200C00 = func_1324B0(0x1ACB);
    D_00200C04 = func_1324B0(0x1758);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 0;
    func_1356C8((struct S *)p, 0x18);
}
