/* RAC5 role
 * Symbol: func_0CA6E8
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_136720. D_00341690 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB470
 */
struct Obj;

extern char D_00341690[];
extern char *D_00214F00;
extern char *D_00214F04;
extern char *D_00214F08;
extern unsigned char D_00214F10;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_1354B0(int id);
extern int func_136720(void);
extern void func_138678(struct Obj *o);
extern void func_1386C8(struct Obj *o, int a);

void func_0CA6E8(struct Obj *o)
{
    func_138678(o);
    sprintf(D_00341690, func_1354B0(0x1ACD), func_136720(), func_136720());
    D_00214F00 = D_00341690;
    D_00214F04 = func_1354B0(0x1758);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 0;
    func_1386C8(o, 0x18);
}
