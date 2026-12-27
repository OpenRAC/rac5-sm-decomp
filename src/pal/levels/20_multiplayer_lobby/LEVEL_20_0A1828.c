/* RAC5 role
 * Symbol: func_0A1828
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_0E3270. D_0019D510 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A24B0
 */
struct Obj;

extern char D_0019D510[];
extern char *D_00111358;
extern char *D_0011135C;
extern char *D_00111360;
extern unsigned char D_00111368;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_0E2118(int id);
extern int func_0E3270(void);
extern void func_0E4B30(struct Obj *o);
extern void func_0E4B80(struct Obj *o, int a);

void func_0A1828(struct Obj *o)
{
    func_0E4B30(o);
    sprintf(D_0019D510, func_0E2118(0x1ACD), func_0E3270(), func_0E3270());
    D_00111358 = D_0019D510;
    D_0011135C = func_0E2118(0x1758);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 0;
    func_0E4B80(o, 0x18);
}
