/* RAC5 role
 * Symbol: func_0B6BE0
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x0B78D8
 */
extern int D_001AEC78;
extern int D_001AEC7C;
extern int D_001AEC80;
extern unsigned char D_001AEC88;
extern void func_111D48(void *p);
extern int func_10F330(int id);
extern void func_111D98(void *p, int a);

void func_0B6BE0(void *p)
{
    func_111D48(p);
    D_001AEC78 = func_10F330(0x1ACE);
    D_001AEC7C = func_10F330(0x1AD0);
    D_001AEC80 = func_10F330(0x1AD1);
    D_001AEC88 = 1;
    func_111D98(p, 0x18);
}
