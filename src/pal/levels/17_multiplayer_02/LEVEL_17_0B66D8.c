/* RAC5 role
 * Symbol: func_0B66D8
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_10E8A8 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x0B73D0
 */
extern int D_001A2278;
extern int D_001A227C;
extern int D_001A2280;
extern char D_001A2288;

struct Obj;
extern void func_1112C0(struct Obj *p);
extern int func_10E8A8(int id);
extern void func_111310(struct Obj *p, int v);

void func_0B66D8(struct Obj *o)
{
    func_1112C0(o);
    D_001A2278 = func_10E8A8(0x1ACF);
    D_001A227C = func_10E8A8(0x1758);
    D_001A2280 = func_10E8A8(0x1649);
    D_001A2288 = 0;
    func_111310(o, 0x18);
}
