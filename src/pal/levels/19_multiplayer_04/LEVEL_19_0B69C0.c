/* RAC5 role
 * Symbol: func_0B69C0
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001AFE08 disables the presence check.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B76B8
 */
struct Obj;
struct S;

extern void func_1123E8(struct Obj *p);
extern int func_10F9D0(int key);
extern void func_112438(struct S *p, int v);
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern unsigned char D_001AFE08;

void func_0B69C0(struct Obj *o)
{
    func_1123E8(o);
    D_001AFDF8 = func_10F9D0(0x1ACC);
    D_001AFDFC = func_10F9D0(0x1758);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 0;
    func_112438((struct S *)o, 0x18);
}
