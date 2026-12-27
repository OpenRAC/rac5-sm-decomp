/* RAC5 role
 * Symbol: func_0D3450
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_1439E8 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x0D41D8
 */
extern int D_00249AC0;
extern int D_00249AC4;
extern int D_00249AC8;
extern char D_00249AD0;

struct Obj;
extern void func_146BB0(struct Obj *p);
extern int func_1439E8(int id);
extern void func_146C00(struct Obj *p, int v);

void func_0D3450(struct Obj *o)
{
    func_146BB0(o);
    D_00249AC0 = func_1439E8(0x1ACF);
    D_00249AC4 = func_1439E8(0x1758);
    D_00249AC8 = func_1439E8(0x1649);
    D_00249AD0 = 0;
    func_146C00(o, 0x18);
}
