/* RAC5 role
 * Symbol: func_0B6788
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001A2288 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7480
 */
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern unsigned char D_001A2288;

struct Obj;
struct S;
extern void func_1112C0(struct Obj *p);
extern int func_10E8A8(int index);
extern void func_111310(struct S *p, int v);

void func_0B6788(struct Obj *p)
{
    func_1112C0(p);
    D_001A2278 = func_10E8A8(0x1ACB);
    D_001A227C = func_10E8A8(0x1758);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 0;
    func_111310((struct S *)p, 0x18);
}
