/* RAC5 role
 * Symbol: func_0B6BD0
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_110B28. D_00279E50 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B78C8
 */
struct Obj;

extern char D_00279E50[];
extern char *D_001AFDF8;
extern char *D_001AFDFC;
extern char *D_001AFE00;
extern unsigned char D_001AFE08;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_10F9D0(int id);
extern int func_110B28(void);
extern void func_1123E8(struct Obj *o);
extern void func_112438(struct Obj *o, int a);

void func_0B6BD0(struct Obj *o)
{
    func_1123E8(o);
    sprintf(D_00279E50, func_10F9D0(0x1ACD), func_110B28(), func_110B28());
    D_001AFDF8 = D_00279E50;
    D_001AFDFC = func_10F9D0(0x1758);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 0;
    func_112438(o, 0x18);
}
