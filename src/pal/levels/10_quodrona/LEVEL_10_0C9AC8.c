/* RAC5 role
 * Symbol: func_0C9AC8
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_1315A0. D_00335190 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA850
 */
struct Obj;

extern char D_00335190[];
extern char *D_00209C00;
extern char *D_00209C04;
extern char *D_00209C08;
extern unsigned char D_00209C10;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_130310(int id);
extern int func_1315A0(void);
extern void func_1334F8(struct Obj *o);
extern void func_133548(struct Obj *o, int a);

void func_0C9AC8(struct Obj *o)
{
    func_1334F8(o);
    sprintf(D_00335190, func_130310(0x1ACD), func_1315A0(), func_1315A0());
    D_00209C00 = D_00335190;
    D_00209C04 = func_130310(0x1758);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 0;
    func_133548(o, 0x18);
}
