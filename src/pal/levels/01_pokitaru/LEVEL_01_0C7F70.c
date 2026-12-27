/* RAC5 role
 * Symbol: func_0C7F70
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0C8CF8
 */
extern int D_00200C00;
extern int D_00200C04;
extern int D_00200C08;
extern unsigned char D_00200C10;
extern void func_135678(void *p);
extern int func_1324B0(int id);
extern void func_1356C8(void *p, int a);

void func_0C7F70(void *p)
{
    func_135678(p);
    D_00200C00 = func_1324B0(0x1ACE);
    D_00200C04 = func_1324B0(0x1AD0);
    D_00200C08 = func_1324B0(0x1AD1);
    D_00200C10 = 1;
    func_1356C8(p, 0x18);
}
