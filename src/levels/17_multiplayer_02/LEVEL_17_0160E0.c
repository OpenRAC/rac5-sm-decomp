/* RAC5 role
 * Symbol: func_0160E0
 * Name: UpdateVolumeFlags
 * Kind: descriptive
 * Subsystem: Triggers / Volume flags
 * Confidence: medium
 * Behavior: When the table is enabled and a point is available, it tests
 *   every used entry's volume against the point and combines the masks of
 *   those that contain it. It then removes the bits of the pending clear mask,
 *   adds the pending set mask, passes a nonzero result to func_0161D8, and
 *   resets both pending masks. It returns nothing.
 * Evidence: func_076C28 is the point in volume predicate, func_017198
 *   returns the address of a position or null, and func_0161D8 stores the
 *   combined value in one global. Which object owns the position and what the
 *   individual bits mean are not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0160E0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0160E0 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_0018E348[];
extern unsigned int D_0018E448;
extern unsigned int D_0018E44C;
extern unsigned int D_0018E450;
extern unsigned char D_0018E460;

extern int func_017198(void);
extern int func_076C28(const struct Volume *volume, const float *point);
extern void func_0161D8(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_0018E460 != 0;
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
    return func_076C28(entry->volume, point) != 0;
}

void func_0160E0(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_017198();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_0018E448; i++) {
            if (IsUsed(&D_0018E348[i]) && Contains(&D_0018E348[i], point))
                flags |= D_0018E348[i].mask;
        }
    }
    flags &= ~D_0018E44C;
    flags |= D_0018E450;
    if (flags != 0)
        func_0161D8(flags);
    D_0018E44C = 0;
    D_0018E450 = 0;
}
