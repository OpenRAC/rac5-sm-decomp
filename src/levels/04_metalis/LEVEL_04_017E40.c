/* RAC5 role
 * Symbol: func_017E40
 * Name: UpdateTriggerVolumeMask
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Once per frame it tests the followed position against every
 *   registered trigger volume and collects the bits of the volumes that
 *   contain it. It removes the bits of the suppress word, adds the bits of the
 *   force word, stores a nonzero result through func_017F38 and clears both
 *   words. The volume test is skipped when the feature is off or there is no
 *   position.
 * Evidence: The function at LEVEL_03:0x018070 fills the table D_00208440
 *   with a volume and its bits, the function at LEVEL_03:0x0180C0 sets the
 *   words D_00208548 and D_00208544, and func_087C38 tests a point against a
 *   volume. The frame function at LEVEL_03:0x01AB00 calls it. What the
 *   resulting bits select is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x017E40; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x017E40 */
typedef struct {
    int volume;
    unsigned int mask;
} TriggerEntry;

extern TriggerEntry D_00208440[32];
extern unsigned int D_00208540;
extern unsigned int D_00208544;
extern unsigned int D_00208548;
extern unsigned char D_00208558;

extern int func_019348(void);
extern int func_087C38(int volume, float *position);
extern void func_017F38(unsigned int value);

void func_017E40(void)
{
    unsigned int active = 0;
    float *position = (float *)func_019348();
    unsigned int i;

    if (D_00208558 && position) {
        for (i = 0; i < D_00208540; i++) {
            if (D_00208440[i].volume && func_087C38(D_00208440[i].volume, position))
                active |= D_00208440[i].mask;
        }
    }
    active &= ~D_00208544;
    active |= D_00208548;
    if (active)
        func_017F38(active);
    D_00208544 = 0;
    D_00208548 = 0;
}
