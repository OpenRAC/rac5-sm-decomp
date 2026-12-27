/* RAC5 role
 * Symbol: func_0D33A0
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00249AD0 disables the presence check.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4128
 */
struct Obj;
struct S;

extern void func_146BB0(struct Obj *p);
extern int func_1439E8(int key);
extern void func_146C00(struct S *p, int v);
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern unsigned char D_00249AD0;

void func_0D33A0(struct Obj *o)
{
    func_146BB0(o);
    D_00249AC0 = func_1439E8(0x1ACC);
    D_00249AC4 = func_1439E8(0x1758);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 0;
    func_146C00((struct S *)o, 0x18);
}
