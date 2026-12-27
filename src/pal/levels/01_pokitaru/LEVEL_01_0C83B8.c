/* RAC5 role
 * Symbol: func_0C83B8
 * Name: PromptRetrySave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to retry a failed save or cancel saving.
 * Evidence: The save failure message 0x1AC9 pairs with Retry (0x1758) and Cancel
 *   (0x1649). Clearing D_00200C10 lets the prompt survive card removal.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C9140
 */
struct Obj;

extern char *D_00200C00;
extern char *D_00200C04;
extern char *D_00200C08;
extern unsigned char D_00200C10;

extern char *func_1324B0(int id);
extern void func_135678(struct Obj *o);
extern void func_1356C8(struct Obj *o, int a);

void func_0C83B8(struct Obj *o)
{
    func_135678(o);
    D_00200C00 = func_1324B0(0x1AC9);
    D_00200C04 = func_1324B0(0x1758);
    D_00200C08 = func_1324B0(0x1649);
    D_00200C10 = 0;
    func_1356C8(o, 0x18);
}
