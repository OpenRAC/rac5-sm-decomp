/* RAC5 role
 * Symbol: func_0C1D40
 * Name: PromptRetryFormat
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Let the player retry formatting the card or cancel after a format failure.
 * Evidence: State 24 receives the format error 0x1ACC and the Retry and Cancel labels
 *   0x1758 and 0x1649. D_001D1890 disables the presence check.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2A68
 */
struct Obj;
struct S;

extern void func_12B178(struct Obj *p);
extern int func_127FB0(int key);
extern void func_12B1C8(struct S *p, int v);
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern unsigned char D_001D1890;

void func_0C1D40(struct Obj *o)
{
    func_12B178(o);
    D_001D1880 = func_127FB0(0x1ACC);
    D_001D1884 = func_127FB0(0x1758);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 0;
    func_12B1C8((struct S *)o, 0x18);
}
