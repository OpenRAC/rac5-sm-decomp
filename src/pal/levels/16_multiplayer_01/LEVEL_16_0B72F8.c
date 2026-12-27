/* RAC5 role
 * Symbol: func_0B72F8
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_110488. D_00279CD0 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7FF0
 */
struct Obj;

extern char D_00279CD0[];
extern char *D_001AEC78;
extern char *D_001AEC7C;
extern char *D_001AEC80;
extern unsigned char D_001AEC88;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_10F330(int id);
extern int func_110488(void);
extern void func_111D48(struct Obj *o);
extern void func_111D98(struct Obj *o, int a);

void func_0B72F8(struct Obj *o)
{
    func_111D48(o);
    sprintf(D_00279CD0, func_10F330(0x1ACD), func_110488(), func_110488());
    D_001AEC78 = D_00279CD0;
    D_001AEC7C = func_10F330(0x1758);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 0;
    func_111D98(o, 0x18);
}
