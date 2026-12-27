/* RAC5 role
 * Symbol: func_0BF2C8
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_123C28 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BFFE0
 */
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern char D_001D4010;

struct Obj;
extern void func_126DF0(struct Obj *p);
extern int func_123C28(int id);
extern void func_126E40(struct Obj *p, int v);

void func_0BF2C8(struct Obj *o)
{
    func_126DF0(o);
    D_001D4000 = func_123C28(0x1ACF);
    D_001D4004 = func_123C28(0x1758);
    D_001D4008 = func_123C28(0x1649);
    D_001D4010 = 0;
    func_126E40(o, 0x18);
}
