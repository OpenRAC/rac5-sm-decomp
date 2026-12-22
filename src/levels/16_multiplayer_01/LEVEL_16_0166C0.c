/* RAC5 role
 * Symbol: func_0166C0
 * Name: UpdateVolumeFlags
 * Kind: descriptive
 * Subsystem: Triggers / Volume flags
 * Confidence: medium
 * Behavior: When the table is enabled and a point is available, it tests
 *   every used entry's volume against the point and combines the masks of
 *   those that contain it. It then removes the bits of the pending clear mask,
 *   adds the pending set mask, passes a nonzero result to func_0167B8, and
 *   resets both pending masks. It returns nothing.
 * Evidence: func_0763F8 is the point in volume predicate, func_0177E8
 *   returns the address of a position or null, and func_0167B8 stores the
 *   combined value in one global. Which object owns the position and what the
 *   individual bits mean are not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0166C0; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0166C0 */
typedef unsigned char bool8;

struct Volume;

typedef struct {
    struct Volume *volume;
    unsigned int mask;
} Entry;

extern Entry D_0019AD48[];
extern unsigned int D_0019AE48;
extern unsigned int D_0019AE4C;
extern unsigned int D_0019AE50;
extern unsigned char D_0019AE60;

extern int func_0177E8(void);
extern int func_0763F8(const struct Volume *volume, const float *point);
extern void func_0167B8(unsigned int value);

static __inline__ bool8 IsEnabled(void)
{
    return D_0019AE60 != 0;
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
    return func_0763F8(entry->volume, point) != 0;
}

void func_0166C0(void)
{
    unsigned int flags = 0;
    const float *point = (const float *)func_0177E8();

    if (IsEnabled() && IsValid(point)) {
        unsigned int i;

        for (i = 0; i < D_0019AE48; i++) {
            if (IsUsed(&D_0019AD48[i]) && Contains(&D_0019AD48[i], point))
                flags |= D_0019AD48[i].mask;
        }
    }
    flags &= ~D_0019AE4C;
    flags |= D_0019AE50;
    if (flags != 0)
        func_0167B8(flags);
    D_0019AE4C = 0;
    D_0019AE50 = 0;
}
