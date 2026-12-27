/* RAC5 role
 * Symbol: func_0CA4D8
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00214F10 disables the presence check.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB260
 */
struct Obj;
struct S;

extern void func_138678(struct Obj *p);
extern int func_1354B0(int key);
extern void func_1386C8(struct S *p, int v);
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern unsigned char D_00214F10;

void func_0CA4D8(struct Obj *o)
{
    func_138678(o);
    D_00214F00 = func_1354B0(0x1ACC);
    D_00214F04 = func_1354B0(0x1758);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 0;
    func_1386C8((struct S *)o, 0x18);
}
