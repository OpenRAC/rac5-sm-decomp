/* RAC5 role
 * Symbol: func_0A8AC0
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00155890 disables the presence check.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x0A9798
 */
struct Obj;
struct S;

extern void func_0F4540(struct Obj *p);
extern int func_0F1378(int key);
extern void func_0F4590(struct S *p, int v);
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern unsigned char D_00155890;

void func_0A8AC0(struct Obj *o)
{
    func_0F4540(o);
    D_00155880 = func_0F1378(0x1ACC);
    D_00155884 = func_0F1378(0x1758);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 0;
    func_0F4590((struct S *)o, 0x18);
}
