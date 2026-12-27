/* RAC5 role
 * Symbol: func_0CDC90
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_0021A0D0 disables the presence check.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CEA18
 */
struct Obj;
struct S;

extern void func_141AF8(struct Obj *p);
extern int func_13E930(int key);
extern void func_141B48(struct S *p, int v);
extern int D_0021A0C0;
extern int D_0021A0C4;
extern int D_0021A0C8;
extern unsigned char D_0021A0D0;

void func_0CDC90(struct Obj *o)
{
    func_141AF8(o);
    D_0021A0C0 = func_13E930(0x1ACC);
    D_0021A0C4 = func_13E930(0x1758);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 0;
    func_141B48((struct S *)o, 0x18);
}
