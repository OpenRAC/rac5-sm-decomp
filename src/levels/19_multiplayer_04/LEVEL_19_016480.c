/* RAC5 role
 * Symbol: func_016480
 * Name: UpdateVolumeFlags
 * Kind: descriptive
 * Subsystem: Triggers / Volume flags
 * Confidence: medium
 * Behavior: When the table is enabled and a point is available, it tests
 *   every used entry's volume against the point and combines the masks of
 *   those that contain it. It then removes the bits of the pending clear mask,
 *   adds the pending set mask, passes a nonzero result to func_016578, and
 *   resets both pending masks. It returns nothing.
 * Evidence: func_076698 is the point in volume predicate, func_0174E8
 *   returns the address of a position or null, and func_016578 stores the
 *   combined value in one global. Which object owns the position and what the
 *   individual bits mean are not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x016480; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x016480 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_0019BEC8[];
extern unsigned int D_0019BFC8;
extern unsigned int D_0019BFCC;
extern unsigned int D_0019BFD0;
extern unsigned char D_0019BFE0;

extern int func_0174E8(void);
extern int func_076698(const struct Volume *volume, const float *point);
extern void func_016578(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_0019BFE0 != 0;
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
    return func_076698(entry->volume, point) != 0;
}

void func_016480(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_0174E8();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_0019BFC8; i++) {
            if (IsUsed(&D_0019BEC8[i]) && Contains(&D_0019BEC8[i], point))
                flags |= D_0019BEC8[i].mask;
        }
    }
    flags &= ~D_0019BFCC;
    flags |= D_0019BFD0;
    if (flags != 0)
        func_016578(flags);
    D_0019BFCC = 0;
    D_0019BFD0 = 0;
}
