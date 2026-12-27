/* RAC5 role
 * Symbol: func_0BF428
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_124E98. D_002FD1D0 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0C0140
 */
struct Obj;

extern char D_002FD1D0[];
extern char *D_001D4000;
extern char *D_001D4004;
extern char *D_001D4008;
extern unsigned char D_001D4010;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_123C28(int id);
extern int func_124E98(void);
extern void func_126DF0(struct Obj *o);
extern void func_126E40(struct Obj *o, int a);

void func_0BF428(struct Obj *o)
{
    func_126DF0(o);
    sprintf(D_002FD1D0, func_123C28(0x1ACD), func_124E98(), func_124E98());
    D_001D4000 = D_002FD1D0;
    D_001D4004 = func_123C28(0x1758);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 0;
    func_126E40(o, 0x18);
}
