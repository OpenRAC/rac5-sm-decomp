/* RAC5 role
 * Symbol: func_0C97F8
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00209C10 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA580
 */
struct Obj;

extern char *D_00209C00;
extern char *D_00209C04;
extern char *D_00209C08;
extern unsigned char D_00209C10;

extern char *func_130310(int id);
extern void func_1334F8(struct Obj *o);
extern void func_133548(struct Obj *o, int a);

void func_0C97F8(struct Obj *o)
{
    func_1334F8(o);
    D_00209C00 = func_130310(0x1AC9);
    D_00209C04 = func_130310(0x1758);
    D_00209C08 = func_130310(0x1649);
    D_00209C10 = 0;
    func_133548(o, 0x18);
}
