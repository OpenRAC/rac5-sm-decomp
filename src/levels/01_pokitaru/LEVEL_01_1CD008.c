/* RAC5 role
 * Symbol: func_1CD008
 * Name: AttachObjectProxy
 * Kind: inferred
 * Subsystem: Crates / Collision proxies
 * Confidence: medium
 * Behavior: Does nothing unless the byte D_00398829 is set. Otherwise it
 *   empties the one-entry id list of the holder, detaches the holder's linked
 *   objects with func_1CD7D0 and clears the object's own link fields with
 *   func_1CBA40. It then builds an axis-aligned box from the object's three
 *   axes and the half extents in D_0022A3F8 (0.5, 1.5, 0.5), centred half an
 *   axis below the position, and registers it for the object's link record
 *   with flags 0x181.
 * Evidence: func_11B348 projects the extents through the absolute axes, and
 *   func_095270 receives the proxy grid D_0022F6F8, the link and the two
 *   corners. The meaning of the enable byte and of the id list is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1CD008; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x1CD008 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x38];
    int ids[1];
} Holder;

typedef struct {
    char pad00[3];
    unsigned char b3;
} Link;

typedef struct {
    Vec3 v00;
    char pad0C[4];
    Vec3 v10;
    char pad1C[4];
    Vec3 v20;
    char pad2C[4];
    Vec3 pos;
    char pad3C[0x58 - 0x3C];
    Link *link;
} Obj;

extern unsigned char D_00398829;
extern Vec3 D_0022A3F8;
extern char D_0022F6F8[];

extern void func_1CD7D0(Holder *s);
extern void func_1CBA40(Obj *o);
extern void func_11B348(Vec3 *out, const Vec3 *extent, const Vec3 *first, const Vec3 *second, const Vec3 *third);
extern void func_095270(void *table, Link *link, Vec3 *min, Vec3 *max, int flags);

static __inline__ void Register(Link *link, Vec3 *min, Vec3 *max)
{
    link->b3 = 0;
    func_095270(D_0022F6F8, link, min, max, 0x181);
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

void func_1CD008(Holder *s, Obj *o)
{
    Vec3 min;
    Vec3 max;
    Vec3 ext;
    Vec3 ctr;
    const Vec3 *extent;
    unsigned int i;

    if (D_00398829 != 0) {
        for (i = 0; i < 1; i++)
            s->ids[i] = -1;
        func_1CD7D0(s);
        func_1CBA40(o);
        extent = &D_0022A3F8;
        func_11B348(&ext, extent, &o->v00, &o->v10, &o->v20);
        AddScaled(&ctr, &o->pos, &o->v10, -0.5f);
        Sub(&min, &ctr, &ext);
        Add(&max, &ctr, &ext);
        Register(o->link, &min, &max);
    }
}
