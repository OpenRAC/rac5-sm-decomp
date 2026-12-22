/* RAC5 role
 * Symbol: func_0181A8
 * Name: UpdateVolumeFlags
 * Kind: descriptive
 * Subsystem: Triggers / Volume flags
 * Confidence: medium
 * Behavior: When the table is enabled and a point is available, it tests
 *   every used entry's volume against the point and combines the masks of
 *   those that contain it. It then removes the bits of the pending clear mask,
 *   adds the pending set mask, passes a nonzero result to func_0182A0, and
 *   resets both pending masks. It returns nothing.
 * Evidence: func_084708 is the point in volume predicate, func_019670
 *   returns the address of a position or null, and func_0182A0 stores the
 *   combined value in one global. Which object owns the position and what the
 *   individual bits mean are not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0181A8; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0181A8 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_001EF2C0[];
extern unsigned int D_001EF3C0;
extern unsigned int D_001EF3C4;
extern unsigned int D_001EF3C8;
extern unsigned char D_001EF3D8;

extern int func_019670(void);
extern int func_084708(const struct Volume *volume, const float *point);
extern void func_0182A0(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_001EF3D8 != 0;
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
    return func_084708(entry->volume, point) != 0;
}

void func_0181A8(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_019670();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_001EF3C0; i++) {
            if (IsUsed(&D_001EF2C0[i]) && Contains(&D_001EF2C0[i], point))
                flags |= D_001EF2C0[i].mask;
        }
    }
    flags &= ~D_001EF3C4;
    flags |= D_001EF3C8;
    if (flags != 0)
        func_0182A0(flags);
    D_001EF3C4 = 0;
    D_001EF3C8 = 0;
}
