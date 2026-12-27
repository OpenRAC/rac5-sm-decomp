/* RAC5 role
 * Symbol: func_0BF218
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001D4010 disables the presence check.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BFF30
 */
struct Obj;
struct S;

extern void func_126DF0(struct Obj *p);
extern int func_123C28(int key);
extern void func_126E40(struct S *p, int v);
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern unsigned char D_001D4010;

void func_0BF218(struct Obj *o)
{
    func_126DF0(o);
    D_001D4000 = func_123C28(0x1ACC);
    D_001D4004 = func_123C28(0x1758);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 0;
    func_126E40((struct S *)o, 0x18);
}
