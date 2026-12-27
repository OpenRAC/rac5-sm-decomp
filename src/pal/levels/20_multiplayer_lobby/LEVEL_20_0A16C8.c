/* RAC5 role
 * Symbol: func_0A16C8
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_0E2118 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0A2350
 */
extern int D_00111358;
extern int D_0011135C;
extern int D_00111360;
extern char D_00111368;

struct Obj;
extern void func_0E4B30(struct Obj *p);
extern int func_0E2118(int id);
extern void func_0E4B80(struct Obj *p, int v);

void func_0A16C8(struct Obj *o)
{
    func_0E4B30(o);
    D_00111358 = func_0E2118(0x1ACF);
    D_0011135C = func_0E2118(0x1758);
    D_00111360 = func_0E2118(0x1649);
    D_00111368 = 0;
    func_0E4B80(o, 0x18);
}
