/* RAC5 role
 * Symbol: func_0C2870
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x0C35E8
 */
extern int D_001EFB00;
extern int D_001EFB04;
extern int D_001EFB08;
extern unsigned char D_001EFB10;
extern void func_12BD48(void *p);
extern int func_128B80(int id);
extern void func_12BD98(void *p, int a);

void func_0C2870(void *p)
{
    func_12BD48(p);
    D_001EFB00 = func_128B80(0x1ACE);
    D_001EFB04 = func_128B80(0x1AD0);
    D_001EFB08 = func_128B80(0x1AD1);
    D_001EFB10 = 1;
    func_12BD98(p, 0x18);
}
