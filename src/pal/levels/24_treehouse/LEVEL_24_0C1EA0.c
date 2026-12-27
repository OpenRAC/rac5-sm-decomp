/* RAC5 role
 * Symbol: func_0C1EA0
 * Name: PromptRetrySaveCreation
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Ask whether to retry creating the save file or cancel.
 * Evidence: The creation error 0x1ACB shares the Retry and Cancel labels 0x1758 and
 *   0x1649 with the other card errors. D_001D1890 is cleared for state 24.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2BC8
 */
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern unsigned char D_001D1890;

struct Obj;
struct S;
extern void func_12B178(struct Obj *p);
extern int func_127FB0(int index);
extern void func_12B1C8(struct S *p, int v);

void func_0C1EA0(struct Obj *p)
{
    func_12B178(p);
    D_001D1880 = func_127FB0(0x1ACB);
    D_001D1884 = func_127FB0(0x1758);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 0;
    func_12B1C8((struct S *)p, 0x18);
}
