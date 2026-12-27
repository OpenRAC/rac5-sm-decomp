/* RAC5 role
 * Symbol: func_0C6AD0
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_12DE28 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7848
 */
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern char D_001EFF90;

struct Obj;
extern void func_130FF0(struct Obj *p);
extern int func_12DE28(int id);
extern void func_131040(struct Obj *p, int v);

void func_0C6AD0(struct Obj *o)
{
    func_130FF0(o);
    D_001EFF80 = func_12DE28(0x1ACF);
    D_001EFF84 = func_12DE28(0x1758);
    D_001EFF88 = func_12DE28(0x1649);
    D_001EFF90 = 0;
    func_131040(o, 0x18);
}
