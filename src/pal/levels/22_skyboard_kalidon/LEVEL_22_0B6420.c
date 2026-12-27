/* RAC5 role
 * Symbol: func_0B6420
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x0B7138
 */
extern int D_0015FF80;
extern int D_0015FF84;
extern int D_0015FF88;
extern unsigned char D_0015FF90;
extern void func_10CB48(void *p);
extern int func_109980(int id);
extern void func_10CB98(void *p, int a);

void func_0B6420(void *p)
{
    func_10CB48(p);
    D_0015FF80 = func_109980(0x1ACE);
    D_0015FF84 = func_109980(0x1AD0);
    D_0015FF88 = func_109980(0x1AD1);
    D_0015FF90 = 1;
    func_10CB98(p, 0x18);
}
