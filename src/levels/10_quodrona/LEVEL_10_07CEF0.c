/* RAC5 role
 * Symbol: func_07CEF0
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
 * Evidence: func_017798 supplies the base amount, D_00223780 indexes the
 *   table, func_1F42D0 converts the product to an unsigned integer, and
 *   func_07CE50 returns the packed four bit count stored for the object. That
 *   the value is an experience or currency reward is inferred from the release
 *   path that passes it to a callback.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x07CEF0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x07CEF0 */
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

extern int D_00223780;
extern int func_017798(void *, int);
extern unsigned int func_1F42D0(float f);
extern int func_07CE50(O *o, int *index);

/* One quarter less per tier, in 8-bit fixed point. */
#define SCALE_FOR_TIER(dst, full, tier) \
    do { (dst) = (full) - (((tier) & 0xFF) << 6); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 2 of 74 words differ */

int func_07CEF0(O *o)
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
    base = ((int (*)(void))func_017798)();
    value = func_1F42D0((float)base * scale[D_00223780]);
    if (base)
        share = value / o->owner->count;
    else
        share = 0;
    value = func_07CE50(o, 0);
    full = 0x100;
    if (value < 12)
        SCALE_FOR_TIER(factor, full, value / 3);
    else
        factor = 13;
    return (int)(share * factor + 0x80) >> 8;
}
