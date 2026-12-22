/* RAC5 role
 * Symbol: func_018B38
 * Name: UpdateTriggerVolumeBits
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Collects the bit masks of all registered trigger volumes that
 *   contain the player's position, when the check is enabled and a position
 *   exists. It then removes the bits in D_00204044 and adds the bits in
 *   D_00204048, passes a nonzero result to func_018C30, and clears both masks.
 * Evidence: A sibling appends volume and mask pairs to the 32-entry table
 *   D_00203F40 and counts them in D_00204040. func_01A070 returns a position
 *   0x30 bytes into an object, func_08B060 tests a point against a volume and
 *   func_018C30 stores the value in a word that two drawing calls read. What
 *   writes the two correction masks is not established here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x018B38; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x018B38 */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_00203F40[32];
extern unsigned int D_00204040;
extern unsigned int D_00204044;
extern unsigned int D_00204048;
extern unsigned char D_00204058;

extern void func_018C30(unsigned int bits);
extern const float *func_01A070(void);
extern int func_08B060(const TriggerVolume *volume, const float *point);

static __inline__ unsigned char IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ unsigned char Contains(const Trigger *trigger, const float *point)
{
    return func_08B060(trigger->volume, point) != 0;
}

void func_018B38(void)
{
    unsigned int bits = 0;
    const float *point = func_01A070();

    if (D_00204058 && point) {
        unsigned int i;

        for (i = 0; i < D_00204040; i++) {
            if (IsUsed(&D_00203F40[i]) && Contains(&D_00203F40[i], point))
                bits |= D_00203F40[i].bits;
        }
    }
    bits &= ~D_00204044;
    bits |= D_00204048;
    if (bits)
        func_018C30(bits);
    D_00204044 = 0;
    D_00204048 = 0;
}
