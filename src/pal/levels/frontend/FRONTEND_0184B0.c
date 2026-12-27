/* RAC5 role
 * Symbol: func_0184B0
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00030490 disables the presence check.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019628
 */
struct Obj;
struct S;

extern void func_022938(struct Obj *p);
extern int func_01F778(int key);
extern void func_022988(struct S *p, int v);
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern unsigned char D_00030490;

void func_0184B0(struct Obj *o)
{
    func_022938(o);
    D_00030480 = func_01F778(0x1ACC);
    D_00030484 = func_01F778(0x1758);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 0;
    func_022988((struct S *)o, 0x18);
}
