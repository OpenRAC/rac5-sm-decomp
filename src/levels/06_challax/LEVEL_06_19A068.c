/* RAC5 role
 * Symbol: func_19A068
 * Name: SpawnStraightShot
 * Kind: inferred
 * Subsystem: Actors / Projectiles
 * Confidence: medium
 * Behavior: Looks up the entry with key 0xB7E306B3 in the global definition
 *   table and creates an object from it with the given matrix; returns 0 when
 *   the entry is missing or creation fails. It stores the owner and a value in
 *   the new object's record, then tests the segment from its position along 45
 *   steps of its velocity with func_01FA58 while flag 8 is set on the owner's
 *   cell. The record gets the hit fraction times 45, or 1000 when nothing is
 *   hit.
 * Evidence: func_01FA58 receives the segment (start, end, delta) and writes
 *   a fraction; the flag is set only when the owner exists and has a valid
 *   cell number, and is cleared after the test. The object class behind the
 *   key and the exact meaning of flag 8 are not identified.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x19A068; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x19A068 */
typedef struct { float x, y, z; } V3;
typedef struct {
    char pad0[8];
    unsigned short flags;
    char padA[6];
} Cell;
typedef struct {
    char pad0[0x64];
    Cell *cells;
} Rec;
typedef struct {
    unsigned short h;
    char pad2;
    unsigned char cp;
} Ref;
typedef struct {
    char pad0[0x58];
    Ref *ref;
} Holder;
typedef struct {
    char pad0[8];
    int a;
    Holder *b;
    char pad10[4];
    float t;
} Ext;
typedef struct {
    char pad0[0x20];
    V3 vel;
    char pad2C[4];
    V3 pos;
    char pad3C[0x54 - 0x3C];
    Ext *ext;
} Obj;
typedef struct {
    char pad0[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Ent;
typedef struct {
    char pad0[0x34];
    Ent *items;
    unsigned int count;
} Tbl;
extern Tbl *D_001F5990;
extern Rec D_0021C478[];
extern Obj *func_076150(Ent *e, int a, float *matrix, int c);
typedef struct {
    V3 start;
    V3 end;
    V3 delta;
} Ray;

extern int func_01FA58(Ray *ray, float *t, void *hit);

static __inline__ Ent *FindEntry(unsigned int key)
{
    Tbl *table = D_001F5990;
    unsigned int i;

    for (i = 0; i < table->count; i++)
        if (table->items[i].key == key)
            return &table->items[i];
    return 0;
}

static __inline__ Obj *Spawn(unsigned int key, float *matrix)
{
    Ent *entry = FindEntry(key);

    if (!entry)
        return 0;
    return func_076150(entry, 0, matrix, 0xFF);
}

static __inline__ void Copy(V3 *d, const V3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(V3 *d, const V3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static __inline__ void Add(V3 *d, const V3 *a, const V3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void SetCellFlag(Ref *ref, int on)
{
    if (ref->h != 0xFFFF) {
        Cell *cell = D_0021C478[ref->cp].cells + ref->h;

        if (on)
            cell->flags |= 8;
        else
            cell->flags &= ~8;
    }
}

Obj *func_19A068(float *matrix, Holder *h, int v)
{
    Obj *o = Spawn(0xB7E306B3, matrix);
    Ext *ext;
    Ray ray;
    float d;

    if (o == 0)
        return 0;
    ext = o->ext;
    ext->a = v;
    ext->b = h;
    Copy(&ray.start, &o->pos);
    Scale(&ray.delta, &o->vel, 45.0f);
    Add(&ray.end, &ray.delta, &ray.start);
    d = 0.0f;
    if (h != 0)
        SetCellFlag(h->ref, 1);
    if (func_01FA58(&ray, &d, 0) != 0)
        ext->t = d * 45.0f;
    else
        ext->t = 1000.0f;
    if (h != 0)
        SetCellFlag(h->ref, 0);
    return o;
}
