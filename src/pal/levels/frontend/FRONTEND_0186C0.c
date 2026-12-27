/* RAC5 role
 * Symbol: func_0186C0
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_0210B0. D_001973B8 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019838
 */
struct Obj;

extern char D_001973B8[];
extern char *D_00030480;
extern char *D_00030484;
extern char *D_00030488;
extern unsigned char D_00030490;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_01F778(int id);
extern int func_0210B0(void);
extern void func_022938(struct Obj *o);
extern void func_022988(struct Obj *o, int a);

void func_0186C0(struct Obj *o)
{
    func_022938(o);
    sprintf(D_001973B8, func_01F778(0x1ACD), func_0210B0(), func_0210B0());
    D_00030480 = D_001973B8;
    D_00030484 = func_01F778(0x1758);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 0;
    func_022988(o, 0x18);
}
