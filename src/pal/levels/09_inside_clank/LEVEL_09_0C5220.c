/* RAC5 role
 * Symbol: func_0C5220
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x0C5FA8
 */
extern int D_001EAA00;
extern int D_001EAA04;
extern int D_001EAA08;
extern unsigned char D_001EAA10;
extern void func_12E610(void *p);
extern int func_12B448(int id);
extern void func_12E660(void *p, int a);

void func_0C5220(void *p)
{
    func_12E610(p);
    D_001EAA00 = func_12B448(0x1ACE);
    D_001EAA04 = func_12B448(0x1AD0);
    D_001EAA08 = func_12B448(0x1AD1);
    D_001EAA10 = 1;
    func_12E660(p, 0x18);
}
