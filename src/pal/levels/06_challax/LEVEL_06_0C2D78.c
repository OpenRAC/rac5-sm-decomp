/* RAC5 role
 * Symbol: func_0C2D78
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001EFB10 disables the presence check.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3AF0
 */
struct Obj;
struct S;

extern void func_12BD48(struct Obj *p);
extern int func_128B80(int key);
extern void func_12BD98(struct S *p, int v);
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern unsigned char D_001EFB10;

void func_0C2D78(struct Obj *o)
{
    func_12BD48(o);
    D_001EFB00 = func_128B80(0x1ACC);
    D_001EFB04 = func_128B80(0x1758);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 0;
    func_12BD98((struct S *)o, 0x18);
}
