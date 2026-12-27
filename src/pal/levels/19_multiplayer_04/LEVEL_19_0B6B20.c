/* RAC5 role
 * Symbol: func_0B6B20
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001AFE08 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7818
 */
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern unsigned char D_001AFE08;

struct Obj;
struct S;
extern void func_1123E8(struct Obj *p);
extern int func_10F9D0(int index);
extern void func_112438(struct S *p, int v);

void func_0B6B20(struct Obj *p)
{
    func_1123E8(p);
    D_001AFDF8 = func_10F9D0(0x1ACB);
    D_001AFDFC = func_10F9D0(0x1758);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 0;
    func_112438((struct S *)p, 0x18);
}
