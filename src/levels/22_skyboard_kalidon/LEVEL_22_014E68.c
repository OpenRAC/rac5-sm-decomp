/* RAC5 role
 * Symbol: func_014E68
 * Name: UpdateTriggerVolumeMask
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Once per frame it tests the followed position against every
 *   registered trigger volume and collects the bits of the volumes that
 *   contain it. It removes the bits of the suppress word, adds the bits of the
 *   force word, stores a nonzero result through func_014F60 and clears both
 *   words. The volume test is skipped when the feature is off or there is no
 *   position.
 * Evidence: The function at LEVEL_03:0x018070 fills the table D_0014E640
 *   with a volume and its bits, the function at LEVEL_03:0x0180C0 sets the
 *   words D_0014E748 and D_0014E744, and func_0764B0 tests a point against a
 *   volume. The frame function at LEVEL_03:0x01AB00 calls it. What the
 *   resulting bits select is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x014E68; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x014E68 */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_0014E640[32];
extern unsigned int D_0014E740;
extern unsigned int D_0014E744;
extern unsigned int D_0014E748;
extern unsigned char D_0014E758;

extern const float *func_015DE0(void);
extern int func_0764B0(const TriggerVolume *volume, const float *point);
extern void func_014F60(unsigned int bits);

static __inline__ int IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ int Contains(const Trigger *trigger, const float *point)
{
    return func_0764B0(trigger->volume, point) != 0;
}

void func_014E68(void)
{
    unsigned int bits = 0;
    const float *point = func_015DE0();
    unsigned int i;

    if (D_0014E758 && point) {
        for (i = 0; i < D_0014E740; i++) {
            if (IsUsed(&D_0014E640[i]) && Contains(&D_0014E640[i], point))
                bits |= D_0014E640[i].bits;
        }
    }
    bits &= ~D_0014E744;
    bits |= D_0014E748;
    if (bits)
        func_014F60(bits);
    D_0014E744 = 0;
    D_0014E748 = 0;
}
