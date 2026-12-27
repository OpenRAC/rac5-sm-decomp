/* RAC5 role
 * Symbol: func_0C8528
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_1324B0 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C92B0
 */
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern char D_00200C10;

struct Obj;
extern void func_135678(struct Obj *p);
extern int func_1324B0(int id);
extern void func_1356C8(struct Obj *p, int v);

void func_0C8528(struct Obj *o)
{
    func_135678(o);
    D_00200C00 = func_1324B0(0x1ACF);
    D_00200C04 = func_1324B0(0x1758);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 0;
    func_1356C8(o, 0x18);
}
