/* RAC5 role
 * Symbol: func_0CA588
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_1354B0 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CB310
 */
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern char D_00214F10;

struct Obj;
extern void func_138678(struct Obj *p);
extern int func_1354B0(int id);
extern void func_1386C8(struct Obj *p, int v);

void func_0CA588(struct Obj *o)
{
    func_138678(o);
    D_00214F00 = func_1354B0(0x1ACF);
    D_00214F04 = func_1354B0(0x1758);
    D_00214F08 = func_1354B0(0x1649);
    D_00214F10 = 0;
    func_1386C8(o, 0x18);
}
