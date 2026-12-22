/* RAC5 role
 * Symbol: func_017818
 * Name: UpdateTriggerVolumeBits
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Collects the bit masks of all registered trigger volumes that
 *   contain the player's position, when the check is enabled and a position
 *   exists. It then removes the bits in D_001DE744 and adds the bits in
 *   D_001DE748, passes a nonzero result to func_017910, and clears both masks.
 * Evidence: A sibling appends volume and mask pairs to the 32-entry table
 *   D_001DE640 and counts them in D_001DE740. func_018CB0 returns a position
 *   0x30 bytes into an object, func_082088 tests a point against a volume and
 *   func_017910 stores the value in a word that two drawing calls read. What
 *   writes the two correction masks is not established here.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x017818; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x017818 */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_001DE640[32];
extern unsigned int D_001DE740;
extern unsigned int D_001DE744;
extern unsigned int D_001DE748;
extern unsigned char D_001DE758;

extern void func_017910(unsigned int bits);
extern const float *func_018CB0(void);
extern int func_082088(const TriggerVolume *volume, const float *point);

static __inline__ unsigned char IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ unsigned char Contains(const Trigger *trigger, const float *point)
{
    return func_082088(trigger->volume, point) != 0;
}

void func_017818(void)
{
    unsigned int bits = 0;
    const float *point = func_018CB0();

    if (D_001DE758 && point) {
        unsigned int i;

        for (i = 0; i < D_001DE740; i++) {
            if (IsUsed(&D_001DE640[i]) && Contains(&D_001DE640[i], point))
                bits |= D_001DE640[i].bits;
        }
    }
    bits &= ~D_001DE744;
    bits |= D_001DE748;
    if (bits)
        func_017910(bits);
    D_001DE744 = 0;
    D_001DE748 = 0;
}
