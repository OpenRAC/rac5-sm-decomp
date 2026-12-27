/* RAC5 role
 * Symbol: func_0B6928
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_0015FF90 disables the presence check.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7640
 */
struct Obj;
struct S;

extern void func_10CB48(struct Obj *p);
extern int func_109980(int key);
extern void func_10CB98(struct S *p, int v);
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern unsigned char D_0015FF90;

void func_0B6928(struct Obj *o)
{
    func_10CB48(o);
    D_0015FF80 = func_109980(0x1ACC);
    D_0015FF84 = func_109980(0x1758);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 0;
    func_10CB98((struct S *)o, 0x18);
}
