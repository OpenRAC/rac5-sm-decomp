/* RAC5 role
 * Symbol: func_016DE8
 * Name: UpdateTriggerVolumeBits
 * Kind: descriptive
 * Subsystem: Level / Trigger volumes
 * Confidence: high
 * Behavior: Collects the bit masks of all registered trigger volumes that
 *   contain the player's position, when the check is enabled and a position
 *   exists. It then removes the bits in D_001C0044 and adds the bits in
 *   D_001C0048, passes a nonzero result to func_016EE0, and clears both masks.
 * Evidence: func_017DB8 returns a position 0x30 bytes into an object,
 *   func_07E278 tests a point against a volume, and func_016EE0 stores the
 *   value in one word. D_001BFF40 is the table of volume and mask pairs and
 *   D_001C0040 counts them. LEVEL_23:0x0198A8 calls the function. What writes
 *   the two correction masks is not established here.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x016DE8; 19 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x016DE8 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_001BFF40[];
extern unsigned int D_001C0040;
extern unsigned int D_001C0044;
extern unsigned int D_001C0048;
extern unsigned char D_001C0058;

extern int func_017DB8(void);
extern int func_07E278(const struct Volume *volume, const float *point);
extern void func_016EE0(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_001C0058 != 0;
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
    return func_07E278(entry->volume, point) != 0;
}

void func_016DE8(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_017DB8();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_001C0040; i++) {
            if (IsUsed(&D_001BFF40[i]) && Contains(&D_001BFF40[i], point))
                flags |= D_001BFF40[i].mask;
        }
    }
    flags &= ~D_001C0044;
    flags |= D_001C0048;
    if (flags != 0)
        func_016EE0(flags);
    D_001C0044 = 0;
    D_001C0048 = 0;
}
