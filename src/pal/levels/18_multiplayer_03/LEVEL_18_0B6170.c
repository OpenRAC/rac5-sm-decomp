/* RAC5 role
 * Symbol: func_0B6170
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_10DFE0 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x0B6E68
 */
extern int D_001B00F8;
extern int D_001B00FC;
extern int D_001B0100;
extern char D_001B0108;

struct Obj;
extern void func_1109F8(struct Obj *p);
extern int func_10DFE0(int id);
extern void func_110A48(struct Obj *p, int v);

void func_0B6170(struct Obj *o)
{
    func_1109F8(o);
    D_001B00F8 = func_10DFE0(0x1ACF);
    D_001B00FC = func_10DFE0(0x1758);
    D_001B0100 = func_10DFE0(0x1649);
    D_001B0108 = 0;
    func_110A48(o, 0x18);
}
