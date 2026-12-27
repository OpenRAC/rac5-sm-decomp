/* RAC5 role
 * Symbol: func_0C9FD0
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x0CAD58
 */
extern int D_00214F00;
extern int D_00214F04;
extern int D_00214F08;
extern unsigned char D_00214F10;
extern void func_138678(void *p);
extern int func_1354B0(int id);
extern void func_1386C8(void *p, int a);

void func_0C9FD0(void *p)
{
    func_138678(p);
    D_00214F00 = func_1354B0(0x1ACE);
    D_00214F04 = func_1354B0(0x1AD0);
    D_00214F08 = func_1354B0(0x1AD1);
    D_00214F10 = 1;
    func_1386C8(p, 0x18);
}
