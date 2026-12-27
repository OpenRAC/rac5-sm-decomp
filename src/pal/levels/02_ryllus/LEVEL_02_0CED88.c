/* RAC5 role
 * Symbol: func_0CED88
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00215BD0 disables the presence check.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CFB10
 */
struct Obj;
struct S;

extern void func_13BA28(struct Obj *p);
extern int func_138860(int key);
extern void func_13BA78(struct S *p, int v);
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern unsigned char D_00215BD0;

void func_0CED88(struct Obj *o)
{
    func_13BA28(o);
    D_00215BC0 = func_138860(0x1ACC);
    D_00215BC4 = func_138860(0x1758);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 0;
    func_13BA78((struct S *)o, 0x18);
}
