/* RAC5 role
 * Symbol: func_0C9968
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_130310 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA6F0
 */
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern char D_00209C10;

struct Obj;
extern void func_1334F8(struct Obj *p);
extern int func_130310(int id);
extern void func_133548(struct Obj *p, int v);

void func_0C9968(struct Obj *o)
{
    func_1334F8(o);
    D_00209C00 = func_130310(0x1ACF);
    D_00209C04 = func_130310(0x1758);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 0;
    func_133548(o, 0x18);
}
