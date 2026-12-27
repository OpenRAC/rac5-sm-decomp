/* RAC5 role
 * Symbol: func_0C8260
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00219290 disables the presence check.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8FE8
 */
struct Obj;
struct S;

extern void func_133A40(struct Obj *p);
extern int func_130878(int key);
extern void func_133A90(struct S *p, int v);
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern unsigned char D_00219290;

void func_0C8260(struct Obj *o)
{
    func_133A40(o);
    D_00219280 = func_130878(0x1ACC);
    D_00219284 = func_130878(0x1758);
    D_00219288 = func_130878(0x1649);
    D_00219290 = 0;
    func_133A90((struct S *)o, 0x18);
}
