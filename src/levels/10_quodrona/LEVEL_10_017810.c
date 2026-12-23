/* RAC5 role
 * Symbol: func_017810
 * Name: UpdateTriggerVolumeMask
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Once per frame it tests the followed position against every
 *   registered trigger volume and collects the bits of the volumes that
 *   contain it. It removes the bits of the suppress word, adds the bits of the
 *   force word, stores a nonzero result through func_017908 and clears both
 *   words. The volume test is skipped when the feature is off or there is no
 *   position.
 * Evidence: The function at LEVEL_03:0x018070 fills the table D_001F82C0
 *   with a volume and its bits, the function at LEVEL_03:0x0180C0 sets the
 *   words D_001F83C8 and D_001F83C4, and func_084D08 tests a point against a
 *   volume. The frame function at LEVEL_03:0x01AB00 calls it. What the
 *   resulting bits select is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x017810; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x017810 */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_001F82C0[32];
extern unsigned int D_001F83C0;
extern unsigned int D_001F83C4;
extern unsigned int D_001F83C8;
extern unsigned char D_001F83D8;

extern const float *func_018D08(void);
extern int func_084D08(const TriggerVolume *volume, const float *point);
extern void func_017908(unsigned int bits);

static __inline__ int IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ int Contains(const Trigger *trigger, const float *point)
{
    return func_084D08(trigger->volume, point) != 0;
}

void func_017810(void)
{
    unsigned int bits = 0;
    const float *point = func_018D08();
    unsigned int i;

    if (D_001F83D8 && point) {
        for (i = 0; i < D_001F83C0; i++) {
            if (IsUsed(&D_001F82C0[i]) && Contains(&D_001F82C0[i], point))
                bits |= D_001F82C0[i].bits;
        }
    }
    bits &= ~D_001F83C4;
    bits |= D_001F83C8;
    if (bits)
        func_017908(bits);
    D_001F83C4 = 0;
    D_001F83C8 = 0;
}
