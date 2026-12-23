/* RAC5 role
 * Symbol: func_016FB0
 * Name: UpdateTriggerVolumeBits
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Collects the bit masks of all registered trigger volumes that
 *   contain the player's position, when the check is enabled and a position
 *   exists. It then removes the bits in D_001C27C4 and adds the bits in
 *   D_001C27C8, passes a nonzero result to func_0170A8, and clears both masks.
 * Evidence: func_0182D8 returns a position 0x30 bytes into an object,
 *   func_07AF58 tests a point against a volume, and func_0170A8 stores the
 *   value in one word. D_001C26C0 is the table of volume and mask pairs and
 *   D_001C27C0 counts them. LEVEL_23:0x0198A8 calls the function. What writes
 *   the two correction masks is not established here.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x016FB0; 19 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x016FB0 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_001C26C0[];
extern unsigned int D_001C27C0;
extern unsigned int D_001C27C4;
extern unsigned int D_001C27C8;
extern unsigned char D_001C27D8;

extern int func_0182D8(void);
extern int func_07AF58(const struct Volume *volume, const float *point);
extern void func_0170A8(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_001C27D8 != 0;
}

static __inline__ bool8 IsValid(const float *point)
{
    return point != 0;
}

static __inline__ bool8 IsUsed(const Entry *entry)
{
    return entry->volume != 0;
}

static __inline__ bool8 Contains(const Entry *entry, const float *point)
{
    return func_07AF58(entry->volume, point) != 0;
}

void func_016FB0(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_0182D8();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_001C27C0; i++) {
            if (IsUsed(&D_001C26C0[i]) && Contains(&D_001C26C0[i], point))
                flags |= D_001C26C0[i].mask;
        }
    }
    flags &= ~D_001C27C4;
    flags |= D_001C27C8;
    if (flags != 0)
        func_0170A8(flags);
    D_001C27C4 = 0;
    D_001C27C8 = 0;
}
