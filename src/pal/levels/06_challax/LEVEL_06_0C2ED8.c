/* RAC5 role
 * Symbol: func_0C2ED8
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001EFB10 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3C50
 */
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern unsigned char D_001EFB10;

struct Obj;
struct S;
extern void func_12BD48(struct Obj *p);
extern int func_128B80(int index);
extern void func_12BD98(struct S *p, int v);

void func_0C2ED8(struct Obj *p)
{
    func_12BD48(p);
    D_001EFB00 = func_128B80(0x1ACB);
    D_001EFB04 = func_128B80(0x1758);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 0;
    func_12BD98((struct S *)p, 0x18);
}
