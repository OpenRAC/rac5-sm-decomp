/* RAC5 role
 * Symbol: func_0C98B8
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00209C10 disables the presence check.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA640
 */
struct Obj;
struct S;

extern void func_1334F8(struct Obj *p);
extern int func_130310(int key);
extern void func_133548(struct S *p, int v);
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern unsigned char D_00209C10;

void func_0C98B8(struct Obj *o)
{
    func_1334F8(o);
    D_00209C00 = func_130310(0x1ACC);
    D_00209C04 = func_130310(0x1758);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 0;
    func_133548((struct S *)o, 0x18);
}
