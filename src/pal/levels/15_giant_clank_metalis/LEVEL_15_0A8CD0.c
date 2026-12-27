/* RAC5 role
 * Symbol: func_0A8CD0
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_0F25E8. D_002435D0 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A99A8
 */
struct Obj;

extern char D_002435D0[];
extern char *D_00155880;
extern char *D_00155884;
extern char *D_00155888;
extern unsigned char D_00155890;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_0F1378(int id);
extern int func_0F25E8(void);
extern void func_0F4540(struct Obj *o);
extern void func_0F4590(struct Obj *o, int a);

void func_0A8CD0(struct Obj *o)
{
    func_0F4540(o);
    sprintf(D_002435D0, func_0F1378(0x1ACD), func_0F25E8(), func_0F25E8());
    D_00155880 = D_002435D0;
    D_00155884 = func_0F1378(0x1758);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 0;
    func_0F4590(o, 0x18);
}
