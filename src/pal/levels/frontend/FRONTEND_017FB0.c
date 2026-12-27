/* RAC5 role
 * Symbol: func_017FB0
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, FRONTEND.REL + 0x019128
 */
extern int D_00030480;
extern int D_00030484;
extern int D_00030488;
extern unsigned char D_00030490;
extern void func_022938(void *p);
extern int func_01F778(int id);
extern void func_022988(void *p, int a);

void func_017FB0(void *p)
{
    func_022938(p);
    D_00030480 = func_01F778(0x1ACE);
    D_00030484 = func_01F778(0x1AD0);
    D_00030488 = func_01F778(0x1AD1);
    D_00030490 = 1;
    func_022988(p, 0x18);
}
