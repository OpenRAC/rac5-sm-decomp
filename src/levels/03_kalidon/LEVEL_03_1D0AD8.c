/* RAC5 role
 * Symbol: func_1D0AD8
 * Name: FindNearestObjectInVolume
 * Kind: descriptive
 * Subsystem: Objects / Search
 * Confidence: high
 * Behavior: Searches the level object array for active objects of one kind
 *   that lie inside the volume attached to the caller and are not yet linked
 *   to another object. It returns the nearest one by squared horizontal
 *   distance, or null, and optionally writes that squared distance, whose
 *   upper limit is 10000.
 * Evidence: Each candidate is tested by func_084588, a point-in-volume
 *   predicate, and by the kind value in D_00221E40; the array and its count
 *   come from D_0021F410. The class of the objects searched is not known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1D0AD8; one complete USA placement
 */

/* LEVEL_03.REL:0x1D0AD8 */
typedef struct { float x, y, z; } V3;
typedef struct { int pad0[9]; int kind; } K;
typedef struct { char pad0[0x24]; void *link; } Q;
typedef struct {
    char pad0[0x30];
    V3 pos;
    char pad3C[0x40 - 0x3C];
    K *k40;
    char pad44[0x58 - 0x44];
    Q *q58;
    char pad5C[0x64 - 0x5C];
    unsigned flags;
    char pad68[0x80 - 0x68];
} E;
typedef struct {
    char pad0[0x44];
    E *arr;
    unsigned count;
} T;
typedef struct {
    char pad0[0x30];
    V3 pos;
    char pad3C[0x54 - 0x3C];
    Q *q54;
} O;
extern T *D_0021F410;
extern int D_00221E40;
extern int func_084588(const void *volume, const float *point);

static __inline__ void SubXZ(V3 *d, V3 *a, V3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ float LenXZ(V3 *d)
{
    return d->x * d->x + d->z * d->z;
}

E *func_1D0AD8(O *o, float *out)
{
    V3 d;
    E *best;
    E *e;
    unsigned i;
    unsigned j;
    float bd;
    Q *q;

    best = 0;
    bd = 10000.0f;
    q = o->q54;
    for (i = 0; i < D_0021F410->count; i++) {
        e = &D_0021F410->arr[i];
        if (!(e->flags & 1))
            continue;
        for (j = 0; j < 1; j++)
            if (e->k40->kind == D_00221E40)
                break;
        if (j == 1)
            continue;
        if (!func_084588(q->link, &e->pos.x))
            continue;
        if (e->q58->link != 0)
            continue;
        {
            float dist;
            SubXZ(&d, &e->pos, &o->pos);
            dist = LenXZ(&d);
            if (dist < bd) {
                best = e;
                bd = dist;
            }
        }
    }
    if (out)
        *out = bd;
    return best;
}
