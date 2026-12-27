/* RAC5 role
 * Symbol: func_0D35B0
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_144C58. D_0037B010 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D4338
 */
struct Obj;

extern char D_0037B010[];
extern char *D_00249AC0;
extern char *D_00249AC4;
extern char *D_00249AC8;
extern unsigned char D_00249AD0;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_1439E8(int id);
extern int func_144C58(void);
extern void func_146BB0(struct Obj *o);
extern void func_146C00(struct Obj *o, int a);

void func_0D35B0(struct Obj *o)
{
    func_146BB0(o);
    sprintf(D_0037B010, func_1439E8(0x1ACD), func_144C58(), func_144C58());
    D_00249AC0 = D_0037B010;
    D_00249AC4 = func_1439E8(0x1758);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 0;
    func_146C00(o, 0x18);
}
