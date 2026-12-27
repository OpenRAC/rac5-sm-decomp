/* RAC5 role
 * Symbol: func_0B7198
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_10F330 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B7E90
 */
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern char D_001AEC88;

struct Obj;
extern void func_111D48(struct Obj *p);
extern int func_10F330(int id);
extern void func_111D98(struct Obj *p, int v);

void func_0B7198(struct Obj *o)
{
    func_111D48(o);
    D_001AEC78 = func_10F330(0x1ACF);
    D_001AEC7C = func_10F330(0x1758);
    D_001AEC80 = func_10F330(0x1649);
    D_001AEC88 = 0;
    func_111D98(o, 0x18);
}
