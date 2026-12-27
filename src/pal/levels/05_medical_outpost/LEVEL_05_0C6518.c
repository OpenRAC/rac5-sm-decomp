/* RAC5 role
 * Symbol: func_0C6518
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x0C7290
 */
extern int D_001EFF80;
extern int D_001EFF84;
extern int D_001EFF88;
extern unsigned char D_001EFF90;
extern void func_130FF0(void *p);
extern int func_12DE28(int id);
extern void func_131040(void *p, int a);

void func_0C6518(void *p)
{
    func_130FF0(p);
    D_001EFF80 = func_12DE28(0x1ACE);
    D_001EFF84 = func_12DE28(0x1AD0);
    D_001EFF88 = func_12DE28(0x1AD1);
    D_001EFF90 = 1;
    func_131040(p, 0x18);
}
