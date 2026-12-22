/* RAC5 role
 * Symbol: func_0169F8
 * Name: UpdateTriggerVolumeBits
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Collects the bit masks of all registered trigger volumes that
 *   contain the player's position, when the check is enabled and a position
 *   exists. It then removes the bits in D_001DE2C4 and adds the bits in
 *   D_001DE2C8, passes a nonzero result to func_016AF0, and clears both masks.
 * Evidence: A sibling appends volume and mask pairs to the 32-entry table
 *   D_001DE1C0 and counts them in D_001DE2C0. func_017F20 returns a position
 *   0x30 bytes into an object, func_07D818 tests a point against a volume and
 *   func_016AF0 stores the value in a word that two drawing calls read. What
 *   writes the two correction masks is not established here.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0169F8; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0169F8 */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_001DE1C0[32];
extern unsigned int D_001DE2C0;
extern unsigned int D_001DE2C4;
extern unsigned int D_001DE2C8;
extern unsigned char D_001DE2D8;

extern void func_016AF0(unsigned int bits);
extern const float *func_017F20(void);
extern int func_07D818(const TriggerVolume *volume, const float *point);

static __inline__ unsigned char IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ unsigned char Contains(const Trigger *trigger, const float *point)
{
    return func_07D818(trigger->volume, point) != 0;
}

void func_0169F8(void)
{
    unsigned int bits = 0;
    const float *point = func_017F20();

    if (D_001DE2D8 && point) {
        unsigned int i;

        for (i = 0; i < D_001DE2C0; i++) {
            if (IsUsed(&D_001DE1C0[i]) && Contains(&D_001DE1C0[i], point))
                bits |= D_001DE1C0[i].bits;
        }
    }
    bits &= ~D_001DE2C4;
    bits |= D_001DE2C8;
    if (bits)
        func_016AF0(bits);
    D_001DE2C4 = 0;
    D_001DE2C8 = 0;
}
