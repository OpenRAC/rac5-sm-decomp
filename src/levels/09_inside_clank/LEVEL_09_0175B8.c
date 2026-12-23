/* RAC5 role
 * Symbol: func_0175B8
 * Name: UpdateTriggerVolumeBits
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Collects the bit masks of all registered trigger volumes that
 *   contain the player's position, when the check is enabled and a position
 *   exists. It then removes the bits in D_001D91C4 and adds the bits in
 *   D_001D91C8, passes a nonzero result to func_0176B0, and clears both masks.
 * Evidence: func_018AE0 returns a position 0x30 bytes into an object,
 *   func_0810E8 tests a point against a volume, and func_0176B0 stores the
 *   value in one word. D_001D90C0 is the table of volume and mask pairs and
 *   D_001D91C0 counts them. LEVEL_09:0x01A188 calls the function. What writes
 *   the two correction masks is not established here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0175B8; 19 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0175B8 */
typedef struct TriggerVolume TriggerVolume;

typedef struct {
    const TriggerVolume *volume;
    unsigned int bits;
} Trigger;

extern Trigger D_001D90C0[32];
extern unsigned int D_001D91C0;
extern unsigned int D_001D91C4;
extern unsigned int D_001D91C8;
extern unsigned char D_001D91D8;

extern void func_0176B0(unsigned int bits);
extern const float *func_018AE0(void);
extern int func_0810E8(const TriggerVolume *volume, const float *point);

static __inline__ unsigned char IsUsed(const Trigger *trigger)
{
    return trigger->volume != 0;
}

static __inline__ unsigned char Contains(const Trigger *trigger, const float *point)
{
    return func_0810E8(trigger->volume, point) != 0;
}

void func_0175B8(void)
{
    unsigned int bits = 0;
    const float *point = func_018AE0();

    if (D_001D91D8 && point) {
        unsigned int i;

        for (i = 0; i < D_001D91C0; i++) {
            if (IsUsed(&D_001D90C0[i]) && Contains(&D_001D90C0[i], point))
                bits |= D_001D90C0[i].bits;
        }
    }
    bits &= ~D_001D91C4;
    bits |= D_001D91C8;
    if (bits)
        func_0176B0(bits);
    D_001D91C4 = 0;
    D_001D91C8 = 0;
}
