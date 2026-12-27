/* RAC5 role
 * Symbol: func_0B60C0
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001B0108 disables the presence check.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6DB8
 */
struct Obj;
struct S;

extern void func_1109F8(struct Obj *p);
extern int func_10DFE0(int key);
extern void func_110A48(struct S *p, int v);
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern unsigned char D_001B0108;

void func_0B60C0(struct Obj *o)
{
    func_1109F8(o);
    D_001B00F8 = func_10DFE0(0x1ACC);
    D_001B00FC = func_10DFE0(0x1758);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 0;
    func_110A48((struct S *)o, 0x18);
}
