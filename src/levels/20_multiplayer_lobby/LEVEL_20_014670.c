/* RAC5 role
 * Symbol: func_014670
 * Name: UpdateVolumeFlags
 * Kind: descriptive
 * Subsystem: Triggers / Volume flags
 * Confidence: medium
 * Behavior: When the table is enabled and a point is available, it tests
 *   every used entry's volume against the point and combines the masks of
 *   those that contain it. It then removes the bits of the pending clear mask,
 *   adds the pending set mask, passes a nonzero result to func_014768, and
 *   resets both pending masks. It returns nothing.
 * Evidence: func_064788 is the point in volume predicate, func_0155D0
 *   returns the address of a position or null, and func_014768 stores the
 *   combined value in one global. Which object owns the position and what the
 *   individual bits mean are not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x014670; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x014670 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_000FD430[];
extern unsigned int D_000FD530;
extern unsigned int D_000FD534;
extern unsigned int D_000FD538;
extern unsigned char D_000FD548;

extern int func_0155D0(void);
extern int func_064788(const struct Volume *volume, const float *point);
extern void func_014768(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_000FD548 != 0;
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
    return func_064788(entry->volume, point) != 0;
}

void func_014670(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_0155D0();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_000FD530; i++) {
            if (IsUsed(&D_000FD430[i]) && Contains(&D_000FD430[i], point))
                flags |= D_000FD430[i].mask;
        }
    }
    flags &= ~D_000FD534;
    flags |= D_000FD538;
    if (flags != 0)
        func_014768(flags);
    D_000FD534 = 0;
    D_000FD538 = 0;
}
