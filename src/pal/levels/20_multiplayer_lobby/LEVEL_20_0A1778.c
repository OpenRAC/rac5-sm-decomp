/* RAC5 role
 * Symbol: func_0A1778
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_00111368 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2400
 */
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern unsigned char D_00111368;

struct Obj;
struct S;
extern void func_0E4B30(struct Obj *p);
extern int func_0E2118(int index);
extern void func_0E4B80(struct S *p, int v);

void func_0A1778(struct Obj *p)
{
    func_0E4B30(p);
    D_00111358 = func_0E2118(0x1ACB);
    D_0011135C = func_0E2118(0x1758);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 0;
    func_0E4B80((struct S *)p, 0x18);
}
