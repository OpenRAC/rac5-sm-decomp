/* RAC5 role
 * Symbol: func_0CDEA0
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_13FBA0. D_00346590 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x0CEC28
 */
struct Obj;

extern char D_00346590[];
extern char *D_0021A0C0;
extern char *D_0021A0C4;
extern char *D_0021A0C8;
extern unsigned char D_0021A0D0;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_13E930(int id);
extern int func_13FBA0(void);
extern void func_141AF8(struct Obj *o);
extern void func_141B48(struct Obj *o, int a);

void func_0CDEA0(struct Obj *o)
{
    func_141AF8(o);
    sprintf(D_00346590, func_13E930(0x1ACD), func_13FBA0(), func_13FBA0());
    D_0021A0C0 = D_00346590;
    D_0021A0C4 = func_13E930(0x1758);
    D_0021A0C8 = func_13E930(0x1649);
    D_0021A0D0 = 0;
    func_141B48(o, 0x18);
}
