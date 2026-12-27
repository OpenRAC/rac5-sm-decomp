/* RAC5 role
 * Symbol: func_018560
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_01F778 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, FRONTEND.REL + 0x0196D8
 */
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern char D_00030490;

struct Obj;
extern void func_022938(struct Obj *p);
extern int func_01F778(int id);
extern void func_022988(struct Obj *p, int v);

void func_018560(struct Obj *o)
{
    func_022938(o);
    D_00030480 = func_01F778(0x1ACF);
    D_00030484 = func_01F778(0x1758);
    D_00030488 = func_01F778(0x1649);
    D_00030490 = 0;
    func_022988(o, 0x18);
}
