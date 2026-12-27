/* RAC5 role
 * Symbol: func_0B6628
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001A2288 disables the presence check.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7320
 */
struct Obj;
struct S;

extern void func_1112C0(struct Obj *p);
extern int func_10E8A8(int key);
extern void func_111310(struct S *p, int v);
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern unsigned char D_001A2288;

void func_0B6628(struct Obj *o)
{
    func_1112C0(o);
    D_001A2278 = func_10E8A8(0x1ACC);
    D_001A227C = func_10E8A8(0x1758);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 0;
    func_111310((struct S *)o, 0x18);
}
