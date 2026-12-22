/* RAC5 role
 * Symbol: func_014A40
 * Name: UpdateVolumeFlags
 * Kind: descriptive
 * Subsystem: Triggers / Volume flags
 * Confidence: medium
 * Behavior: When the table is enabled and a point is available, it tests
 *   every used entry's volume against the point and combines the masks of
 *   those that contain it. It then removes the bits of the pending clear mask,
 *   adds the pending set mask, passes a nonzero result to func_014B38, and
 *   resets both pending masks. It returns nothing.
 * Evidence: func_069778 is the point in volume predicate, func_0159B8
 *   returns the address of a position or null, and func_014B38 stores the
 *   combined value in one global. Which object owns the position and what the
 *   individual bits mean are not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x014A40; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x014A40 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_00143F28[];
extern unsigned int D_00144028;
extern unsigned int D_0014402C;
extern unsigned int D_00144030;
extern unsigned char D_00144040;

extern int func_0159B8(void);
extern int func_069778(const struct Volume *volume, const float *point);
extern void func_014B38(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_00144040 != 0;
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
    return func_069778(entry->volume, point) != 0;
}

void func_014A40(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_0159B8();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_00144028; i++) {
            if (IsUsed(&D_00143F28[i]) && Contains(&D_00143F28[i], point))
                flags |= D_00143F28[i].mask;
        }
    }
    flags &= ~D_0014402C;
    flags |= D_00144030;
    if (flags != 0)
        func_014B38(flags);
    D_0014402C = 0;
    D_00144030 = 0;
}
