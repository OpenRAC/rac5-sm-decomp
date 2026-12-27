/* RAC5 role
 * Symbol: func_0C5728
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001EAA10 disables the presence check.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C64B0
 */
struct Obj;
struct S;

extern void func_12E610(struct Obj *p);
extern int func_12B448(int key);
extern void func_12E660(struct S *p, int v);
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern unsigned char D_001EAA10;

void func_0C5728(struct Obj *o)
{
    func_12E610(o);
    D_001EAA00 = func_12B448(0x1ACC);
    D_001EAA04 = func_12B448(0x1758);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 0;
    func_12E660((struct S *)o, 0x18);
}
