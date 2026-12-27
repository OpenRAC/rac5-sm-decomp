/* RAC5 role
 * Symbol: func_0A1618
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00111368 disables the presence check.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A22A0
 */
struct Obj;
struct S;

extern void func_0E4B30(struct Obj *p);
extern int func_0E2118(int key);
extern void func_0E4B80(struct S *p, int v);
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern unsigned char D_00111368;

void func_0A1618(struct Obj *o)
{
    func_0E4B30(o);
    D_00111358 = func_0E2118(0x1ACC);
    D_0011135C = func_0E2118(0x1758);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 0;
    func_0E4B80((struct S *)o, 0x18);
}
