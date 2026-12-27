/* RAC5 role
 * Symbol: func_0C7D58
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x0C8AE0
 */
extern int D_00219280;
extern int D_00219284;
extern int D_00219288;
extern unsigned char D_00219290;
extern void func_133A40(void *p);
extern int func_130878(int id);
extern void func_133A90(void *p, int a);

void func_0C7D58(void *p)
{
    func_133A40(p);
    D_00219280 = func_130878(0x1ACE);
    D_00219284 = func_130878(0x1AD0);
    D_00219288 = func_130878(0x1AD1);
    D_00219290 = 1;
    func_133A90(p, 0x18);
}
