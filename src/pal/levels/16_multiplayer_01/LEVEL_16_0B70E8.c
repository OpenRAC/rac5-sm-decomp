/* RAC5 role
 * Symbol: func_0B70E8
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001AEC88 disables the presence check.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7DE0
 */
struct Obj;
struct S;

extern void func_111D48(struct Obj *p);
extern int func_10F330(int key);
extern void func_111D98(struct S *p, int v);
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern unsigned char D_001AEC88;

void func_0B70E8(struct Obj *o)
{
    func_111D48(o);
    D_001AEC78 = func_10F330(0x1ACC);
    D_001AEC7C = func_10F330(0x1758);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 0;
    func_111D98((struct S *)o, 0x18);
}
