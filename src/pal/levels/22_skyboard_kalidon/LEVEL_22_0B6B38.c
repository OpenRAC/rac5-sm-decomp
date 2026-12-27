/* RAC5 role
 * Symbol: func_0B6B38
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_10ABF0. D_00281950 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7850
 */
struct Obj;

extern char D_00281950[];
extern char *D_0015FF80;
extern char *D_0015FF84;
extern char *D_0015FF88;
extern unsigned char D_0015FF90;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_109980(int id);
extern int func_10ABF0(void);
extern void func_10CB48(struct Obj *o);
extern void func_10CB98(struct Obj *o, int a);

void func_0B6B38(struct Obj *o)
{
    func_10CB48(o);
    sprintf(D_00281950, func_109980(0x1ACD), func_10ABF0(), func_10ABF0());
    D_0015FF80 = D_00281950;
    D_0015FF84 = func_109980(0x1758);
    D_0015FF88 = func_109980(0x1649);
    D_0015FF90 = 0;
    func_10CB98(o, 0x18);
}
