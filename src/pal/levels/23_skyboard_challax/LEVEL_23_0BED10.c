/* RAC5 role
 * Symbol: func_0BED10
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x0BFA28
 */
extern int D_001D4000;
extern int D_001D4004;
extern int D_001D4008;
extern unsigned char D_001D4010;
extern void func_126DF0(void *p);
extern int func_123C28(int id);
extern void func_126E40(void *p, int a);

void func_0BED10(void *p)
{
    func_126DF0(p);
    D_001D4000 = func_123C28(0x1ACE);
    D_001D4004 = func_123C28(0x1AD0);
    D_001D4008 = func_123C28(0x1AD1);
    D_001D4010 = 1;
    func_126E40(p, 0x18);
}
