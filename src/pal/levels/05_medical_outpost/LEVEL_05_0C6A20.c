/* RAC5 role
 * Symbol: func_0C6A20
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001EFF90 disables the presence check.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7798
 */
struct Obj;
struct S;

extern void func_130FF0(struct Obj *p);
extern int func_12DE28(int key);
extern void func_131040(struct S *p, int v);
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern unsigned char D_001EFF90;

void func_0C6A20(struct Obj *o)
{
    func_130FF0(o);
    D_001EFF80 = func_12DE28(0x1ACC);
    D_001EFF84 = func_12DE28(0x1758);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 0;
    func_131040((struct S *)o, 0x18);
}
