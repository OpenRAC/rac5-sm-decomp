/* RAC5 role
 * Symbol: func_0C2E28
 * Name: PromptRetryDeletion
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer another attempt to delete data after a card error.
 * Evidence: func_128B80 loads the deletion failure 0x1ACF and Retry and Cancel (0x1758
 *   and 0x1649). State 24 can run without the card present.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C3BA0
 */
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern char D_001EFB10;

struct Obj;
extern void func_12BD48(struct Obj *p);
extern int func_128B80(int id);
extern void func_12BD98(struct Obj *p, int v);

void func_0C2E28(struct Obj *o)
{
    func_12BD48(o);
    D_001EFB00 = func_128B80(0x1ACF);
    D_001EFB04 = func_128B80(0x1758);
    D_001EFB08 = func_128B80(0x1649);
    D_001EFB10 = 0;
    func_12BD98(o, 0x18);
}
