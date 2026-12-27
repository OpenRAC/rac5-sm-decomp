/* RAC5 role
 * Symbol: func_0C1838
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x0C2560
 */
extern int D_001D1880;
extern int D_001D1884;
extern int D_001D1888;
extern unsigned char D_001D1890;
extern void func_12B178(void *p);
extern int func_127FB0(int id);
extern void func_12B1C8(void *p, int a);

void func_0C1838(void *p)
{
    func_12B178(p);
    D_001D1880 = func_127FB0(0x1ACE);
    D_001D1884 = func_127FB0(0x1AD0);
    D_001D1888 = func_127FB0(0x1AD1);
    D_001D1890 = 1;
    func_12B1C8(p, 0x18);
}
