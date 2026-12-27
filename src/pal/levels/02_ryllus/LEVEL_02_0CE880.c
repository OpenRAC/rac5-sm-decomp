/* RAC5 role
 * Symbol: func_0CE880
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x0CF608
 */
extern int D_00215BC0;
extern int D_00215BC4;
extern int D_00215BC8;
extern unsigned char D_00215BD0;
extern void func_13BA28(void *p);
extern int func_138860(int id);
extern void func_13BA78(void *p, int a);

void func_0CE880(void *p)
{
    func_13BA28(p);
    D_00215BC0 = func_138860(0x1ACE);
    D_00215BC4 = func_138860(0x1AD0);
    D_00215BC8 = func_138860(0x1AD1);
    D_00215BD0 = 1;
    func_13BA78(p, 0x18);
}
