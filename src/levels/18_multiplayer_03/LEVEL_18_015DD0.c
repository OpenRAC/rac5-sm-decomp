/* RAC5 role
 * Symbol: func_015DD0
 * Name: UpdateVolumeFlags
 * Kind: descriptive
 * Subsystem: Triggers / Volume flags
 * Confidence: medium
 * Behavior: When the table is enabled and a point is available, it tests
 *   every used entry's volume against the point and combines the masks of
 *   those that contain it. It then removes the bits of the pending clear mask,
 *   adds the pending set mask, passes a nonzero result to func_015EC8, and
 *   resets both pending masks. It returns nothing.
 * Evidence: func_075B30 is the point in volume predicate, func_016E38
 *   returns the address of a position or null, and func_015EC8 stores the
 *   combined value in one global. Which object owns the position and what the
 *   individual bits mean are not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x015DD0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x015DD0 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_0019C1C8[];
extern unsigned int D_0019C2C8;
extern unsigned int D_0019C2CC;
extern unsigned int D_0019C2D0;
extern unsigned char D_0019C2E0;

extern int func_016E38(void);
extern int func_075B30(const struct Volume *volume, const float *point);
extern void func_015EC8(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_0019C2E0 != 0;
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
    return func_075B30(entry->volume, point) != 0;
}

void func_015DD0(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_016E38();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_0019C2C8; i++) {
            if (IsUsed(&D_0019C1C8[i]) && Contains(&D_0019C1C8[i], point))
                flags |= D_0019C1C8[i].mask;
        }
    }
    flags &= ~D_0019C2CC;
    flags |= D_0019C2D0;
    if (flags != 0)
        func_015EC8(flags);
    D_0019C2CC = 0;
    D_0019C2D0 = 0;
}
