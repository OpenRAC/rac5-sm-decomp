/* RAC5 role
 * Symbol: func_0C93B0
 * Name: PromptDeleteCorruptSave
 * Kind: descriptive
 * Subsystem: Memory card / Menu
 * Confidence: high
 * Behavior: Offer to delete corrupt data or cancel saving while the card remains present.
 * Evidence: Text 0x1ACE describes the damaged save. The two action labels 0x1AD0 and
 *   0x1AD1 replace the usual OK and Cancel in state 24.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0CA138
 */
extern int D_00209C00;
extern int D_00209C04;
extern int D_00209C08;
extern unsigned char D_00209C10;
extern void func_1334F8(void *p);
extern int func_130310(int id);
extern void func_133548(void *p, int a);

void func_0C93B0(void *p)
{
    func_1334F8(p);
    D_00209C00 = func_130310(0x1ACE);
    D_00209C04 = func_130310(0x1AD0);
    D_00209C08 = func_130310(0x1AD1);
    D_00209C10 = 1;
    func_133548(p, 0x18);
}
