/* RAC5 role
 * Symbol: func_0C8478
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_00200C10 disables the presence check.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9200
 */
struct Obj;
struct S;

extern void func_135678(struct Obj *p);
extern int func_1324B0(int key);
extern void func_1356C8(struct S *p, int v);
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern unsigned char D_00200C10;

void func_0C8478(struct Obj *o)
{
    func_135678(o);
    D_00200C00 = func_1324B0(0x1ACC);
    D_00200C04 = func_1324B0(0x1758);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 0;
    func_1356C8((struct S *)o, 0x18);
}
