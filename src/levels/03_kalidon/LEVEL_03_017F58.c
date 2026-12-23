/* RAC5 role
 * Symbol: func_017F58
 * Name: UpdateTriggerVolumeMask
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Once per frame it tests the followed position against every
 *   registered trigger volume and collects the bits of the volumes that
 *   contain it. It removes the bits of the suppress word, adds the bits of the
 *   force word, stores a nonzero result through func_018050 and clears both
 *   words. The volume test is skipped when the feature is off or there is no
 *   position.
 * Evidence: The function at LEVEL_03:0x018070 fills the table D_00207940
 *   with a volume and its bits, the function at LEVEL_03:0x0180C0 sets the
 *   words D_00207A48 and D_00207A44, and func_084588 tests a point against a
 *   volume. The frame function at LEVEL_03:0x01AB00 calls it. What the
 *   resulting bits select is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x017F58; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x017F58 */
typedef struct {
    int volume;
    unsigned int mask;
} TriggerEntry;

extern TriggerEntry D_00207940[32];
extern unsigned int D_00207A40;
extern unsigned int D_00207A44;
extern unsigned int D_00207A48;
extern unsigned char D_00207A58;

extern int func_019480(void);
extern int func_084588(int volume, float *position);
extern void func_018050(unsigned int value);

void func_017F58(void)
{
    unsigned int active = 0;
    float *position = (float *)func_019480();
    unsigned int i;

    if (D_00207A58 && position) {
        for (i = 0; i < D_00207A40; i++) {
            if (D_00207940[i].volume && func_084588(D_00207940[i].volume, position))
                active |= D_00207940[i].mask;
        }
    }
    active &= ~D_00207A44;
    active |= D_00207A48;
    if (active)
        func_018050(active);
    D_00207A44 = 0;
    D_00207A48 = 0;
}
