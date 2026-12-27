/* RAC5 role
 * Symbol: func_0A8B70
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_0F1378 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A9848
 */
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern char D_00155890;

struct Obj;
extern void func_0F4540(struct Obj *p);
extern int func_0F1378(int id);
extern void func_0F4590(struct Obj *p, int v);

void func_0A8B70(struct Obj *o)
{
    func_0F4540(o);
    D_00155880 = func_0F1378(0x1ACF);
    D_00155884 = func_0F1378(0x1758);
    D_00155888 = func_0F1378(0x1649);
    D_00155890 = 0;
    func_0F4590(o, 0x18);
}
