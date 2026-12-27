/* RAC5 role
 * Symbol: func_0CDDF0
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_0021A0D0 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CEB78
 */
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern unsigned char D_0021A0D0;

struct Obj;
struct S;
extern void func_141AF8(struct Obj *p);
extern int func_13E930(int index);
extern void func_141B48(struct S *p, int v);

void func_0CDDF0(struct Obj *p)
{
    func_141AF8(p);
    D_0021A0C0 = func_13E930(0x1ACB);
    D_0021A0C4 = func_13E930(0x1758);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 0;
    func_141B48((struct S *)p, 0x18);
}
