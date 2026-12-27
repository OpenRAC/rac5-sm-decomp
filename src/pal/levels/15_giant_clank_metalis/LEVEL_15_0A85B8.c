/* RAC5 role
 * Symbol: func_0A85B8
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x0A9290
 */
extern int D_00155880;
extern int D_00155884;
extern int D_00155888;
extern unsigned char D_00155890;
extern void func_0F4540(void *p);
extern int func_0F1378(int id);
extern void func_0F4590(void *p, int a);

void func_0A85B8(void *p)
{
    func_0F4540(p);
    D_00155880 = func_0F1378(0x1ACE);
    D_00155884 = func_0F1378(0x1AD0);
    D_00155888 = func_0F1378(0x1AD1);
    D_00155890 = 1;
    func_0F4590(p, 0x18);
}
