/* RAC5 role
 * Symbol: func_0C8688
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_133720. D_0032BD90 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9410
 */
struct Obj;

extern char D_0032BD90[];
extern char *D_00200C00;
extern char *D_00200C04;
extern char *D_00200C08;
extern unsigned char D_00200C10;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_1324B0(int id);
extern int func_133720(void);
extern void func_135678(struct Obj *o);
extern void func_1356C8(struct Obj *o, int a);

void func_0C8688(struct Obj *o)
{
    func_135678(o);
    sprintf(D_0032BD90, func_1324B0(0x1ACD), func_133720(), func_133720());
    D_00200C00 = D_0032BD90;
    D_00200C04 = func_1324B0(0x1758);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 0;
    func_1356C8(o, 0x18);
}
