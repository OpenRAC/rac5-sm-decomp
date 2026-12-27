/* RAC5 role
 * Symbol: func_0C57D8
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_12B448 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C6560
 */
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern char D_001EAA10;

struct Obj;
extern void func_12E610(struct Obj *p);
extern int func_12B448(int id);
extern void func_12E660(struct Obj *p, int v);

void func_0C57D8(struct Obj *o)
{
    func_12E610(o);
    D_001EAA00 = func_12B448(0x1ACF);
    D_001EAA04 = func_12B448(0x1758);
    D_001EAA08 = func_12B448(0x1649);
    D_001EAA10 = 0;
    func_12E660(o, 0x18);
}
