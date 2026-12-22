/* RAC5 role
 * Symbol: func_14DFC0
 * Name: TryHitNearbyEntry
 * Kind: descriptive
 * Subsystem: Multiplayer / Proximity trigger
 * Confidence: medium
 * Behavior: Walks the record range from D_001B11A4 to D_001B11A8 and looks
 *   for an enabled entry within 6 units of the linked target, or within 9
 *   units when func_16A818 is true for the entry. An entry with the same owner
 *   number as the target is skipped unless func_1125C8 allows it. The first
 *   entry found is tested with func_16A720; if it passes, func_14E158 is
 *   called on it and 1 is returned, otherwise 0.
 * Evidence: The two radii come from the comparisons of the squared distance
 *   with 36 and 81. func_16A7D0 returns the entry's owner or team number and
 *   func_1125C8 tests one global mode value for zero. What func_14E158 does
 *   with the entry is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x14DFC0; one complete USA placement
 */

/* LEVEL_17.REL:0x14DFC0 */
typedef struct {
    float x, y, z;
} Vec;

typedef struct {
    char pad0[0x30];
    Vec p;
    char pad1[0xFC - 0x3C];
    int fFC;
} Target;

typedef struct {
    char pad0[0x30];
    Vec p;
    char pad1[0x64 - 0x3C];
    unsigned flags;
    char pad2[0x80 - 0x68];
} Entry;

typedef struct {
    char pad0[0x58];
    Target **tp;
} Self;

extern Entry *D_001B11A4;
extern Entry *D_001B11A8;

extern int func_16A818(Entry *e);
extern int func_16A7D0(Entry *e);
extern int func_1125C8(void);
extern int func_16A720(Entry *e);
extern void func_14E158(Self *s, Entry *e);

static __inline__ float DistSq(const Vec *a, const Vec *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

int func_14DFC0(Self *self)
{
    Target *t = *self->tp;
    Entry *e;

    if (t) {
        for (e = D_001B11A4; e != D_001B11A8; e++) {
            if (!(e->flags & 1))
                continue;
            if (!((!func_16A818(e) && DistSq(&e->p, &t->p) < 36.0f) ||
                  (func_16A818(e) && DistSq(&e->p, &t->p) < 81.0f)))
                continue;
            if (func_16A7D0(e) == t->fFC) {
                if (!func_1125C8())
                    continue;
            }
            if (!func_16A720(e))
                return 0;
            func_14E158(self, e);
            return 1;
        }
    }
    return 0;
}
