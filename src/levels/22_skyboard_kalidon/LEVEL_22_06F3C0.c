/* RAC5 role
 * Symbol: func_06F3C0
 * Name: ComputeObjectReward
 * Kind: descriptive
 * Subsystem: Enemies / Rewards
 * Confidence: medium
 * Behavior: Returns the value paid when an object is released. It uses the
 *   definition's own callback when there is one, returns 0 without a scale
 *   table, and otherwise multiplies a base amount by the table entry of the
 *   current level and divides it by the owner's count. The result is reduced
 *   by a quarter for each three repeats read from the packed counter, down to
 *   about 5 percent from twelve repeats on.
 * Evidence: func_014E18 supplies the base amount, D_00177C70 indexes the
 *   table, func_14A630 converts the product to an unsigned integer, and
 *   func_06F320 returns the packed four bit count stored for the object. That
 *   the value is an experience or currency reward is inferred from the release
 *   path that passes it to a callback.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x06F3C0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x06F3C0 */
struct O;
typedef struct T {
    char pad0[0x38];
    float *scale;
    char pad3C[0x18];
    int (*reward)(struct O *o);
} T;
typedef struct U {
    char pad0[0x10];
    T *def;
    char pad14[0x1C];
    unsigned count;
} U;
typedef struct O {
    char pad0[0x40];
    U *owner;
} O;

extern int D_00177C70;
extern int func_014E18(void);
extern unsigned int func_14A630(float f);
extern int func_06F320(O *o, int *index);

/* One quarter less per tier, in 8-bit fixed point. */
#define SCALE_FOR_TIER(dst, full, tier) \
    do { (dst) = (full) - (((tier) & 0xFF) << 6); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 2 of 74 words differ */

int func_06F3C0(O *o)
{
    T *def;
    float *scale;
    unsigned base;
    unsigned share;
    unsigned value;
    int full;
    int factor;

    def = o->owner->def;
    scale = def->scale;
    if (def->reward)
        return def->reward(o);
    if (scale == 0)
        return 0;
    base = func_014E18();
    value = func_14A630((float)base * scale[D_00177C70]);
    if (base)
        share = value / o->owner->count;
    else
        share = 0;
    value = func_06F320(o, 0);
    full = 0x100;
    if (value < 12)
        SCALE_FOR_TIER(factor, full, value / 3);
    else
        factor = 13;
    return (int)(share * factor + 0x80) >> 8;
}
