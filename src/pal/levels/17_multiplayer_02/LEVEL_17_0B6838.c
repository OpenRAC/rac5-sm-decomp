/* RAC5 role
 * Symbol: func_0B6838
 * Name: PromptRetryWithSpace
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Show the space required to save and ask for a card with that much free space.
 *   Offer Retry or Cancel.
 * Evidence: Both KB fields in 0x1ACD use func_10FA00. D_0026AFD0 holds the formatted
 *   question for state 24 with labels 0x1758 and 0x1649.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B7530
 */
struct Obj;

extern char D_0026AFD0[];
extern char *D_001A2278;
extern char *D_001A227C;
extern char *D_001A2280;
extern unsigned char D_001A2288;

extern int sprintf(char *buf, const char *fmt, ...);
extern char *func_10E8A8(int id);
extern int func_10FA00(void);
extern void func_1112C0(struct Obj *o);
extern void func_111310(struct Obj *o, int a);

void func_0B6838(struct Obj *o)
{
    func_1112C0(o);
    sprintf(D_0026AFD0, func_10E8A8(0x1ACD), func_10FA00(), func_10FA00());
    D_001A2278 = D_0026AFD0;
    D_001A227C = func_10E8A8(0x1758);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 0;
    func_111310(o, 0x18);
}
