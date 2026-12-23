/* RAC5 role
 * Symbol: func_0188B8
 * Name: UpdateTriggerVolumeMask
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Once per frame it tests the followed position against every
 *   registered trigger volume and collects the bits of the volumes that
 *   contain it. It removes the bits of the suppress word, adds the bits of the
 *   force word, stores a nonzero result through func_0189B0 and clears both
 *   words. The volume test is skipped when the feature is off or there is no
 *   position.
 * Evidence: The function at LEVEL_03:0x018070 fills the table D_002035C0
 *   with a volume and its bits, the function at LEVEL_03:0x0180C0 sets the
 *   words D_002036C8 and D_002036C4, and func_086800 tests a point against a
 *   volume. The frame function at LEVEL_03:0x01AB00 calls it. What the
 *   resulting bits select is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0188B8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0188B8 */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_002035C0[32];
extern unsigned int D_002036C0;
extern unsigned int D_002036C4;
extern unsigned int D_002036C8;
extern unsigned char D_002036D8;

extern const float *func_019DE0(void);
extern int func_086800(const TriggerVolume *volume, const float *point);
extern void func_0189B0(unsigned int bits);

static __inline__ int IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ int Contains(const Trigger *trigger, const float *point)
{
    return func_086800(trigger->volume, point) != 0;
}

void func_0188B8(void)
{
    unsigned int bits = 0;
    const float *point = func_019DE0();
    unsigned int i;

    if (D_002036D8 && point) {
        for (i = 0; i < D_002036C0; i++) {
            if (IsUsed(&D_002035C0[i]) && Contains(&D_002035C0[i], point))
                bits |= D_002035C0[i].bits;
        }
    }
    bits &= ~D_002036C4;
    bits |= D_002036C8;
    if (bits)
        func_0189B0(bits);
    D_002036C4 = 0;
    D_002036C8 = 0;
}
