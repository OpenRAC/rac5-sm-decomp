/* RAC5 role
 * Symbol: func_0C1DF0
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_127FB0 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2B18
 */
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern char D_001D1890;

struct Obj;
extern void func_12B178(struct Obj *p);
extern int func_127FB0(int id);
extern void func_12B1C8(struct Obj *p, int v);

void func_0C1DF0(struct Obj *o)
{
    func_12B178(o);
    D_001D1880 = func_127FB0(0x1ACF);
    D_001D1884 = func_127FB0(0x1758);
    D_001D1888 = func_127FB0(0x1649);
    D_001D1890 = 0;
    func_12B1C8(o, 0x18);
}
