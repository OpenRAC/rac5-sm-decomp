/* RAC5 role
 * Symbol: func_0B6A70
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_10F9D0 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0B7768
 */
extern int D_001AFDF8;
extern int D_001AFDFC;
extern int D_001AFE00;
extern char D_001AFE08;

struct Obj;
extern void func_1123E8(struct Obj *p);
extern int func_10F9D0(int id);
extern void func_112438(struct Obj *p, int v);

void func_0B6A70(struct Obj *o)
{
    func_1123E8(o);
    D_001AFDF8 = func_10F9D0(0x1ACF);
    D_001AFDFC = func_10F9D0(0x1758);
    D_001AFE00 = func_10F9D0(0x1649);
    D_001AFE08 = 0;
    func_112438(o, 0x18);
}
