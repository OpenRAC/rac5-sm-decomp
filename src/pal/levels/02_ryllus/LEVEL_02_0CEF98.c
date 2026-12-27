/* RAC5 role
 * Symbol: func_0CEF98
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_139AD0. D_00343290 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CFD20
 */
struct Obj;

extern char D_00343290[];
extern char *D_00215BC0;
extern char *D_00215BC4;
extern char *D_00215BC8;
extern unsigned char D_00215BD0;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_138860(int id);
extern int func_139AD0(void);
extern void func_13BA28(struct Obj *o);
extern void func_13BA78(struct Obj *o, int a);

void func_0CEF98(struct Obj *o)
{
    func_13BA28(o);
    sprintf(D_00343290, func_138860(0x1ACD), func_139AD0(), func_139AD0());
    D_00215BC0 = D_00343290;
    D_00215BC4 = func_138860(0x1758);
    D_00215BC8 = func_138860(0x1649);
    D_00215BD0 = 0;
    func_13BA78(o, 0x18);
}
