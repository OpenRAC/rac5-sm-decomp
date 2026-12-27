/* RAC5 role
 * Symbol: func_0C5888
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001EAA10 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6610
 */
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern unsigned char D_001EAA10;

struct Obj;
struct S;
extern void func_12E610(struct Obj *p);
extern int func_12B448(int index);
extern void func_12E660(struct S *p, int v);

void func_0C5888(struct Obj *p)
{
    func_12E610(p);
    D_001EAA00 = func_12B448(0x1ACB);
    D_001EAA04 = func_12B448(0x1758);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 0;
    func_12E660((struct S *)p, 0x18);
}
