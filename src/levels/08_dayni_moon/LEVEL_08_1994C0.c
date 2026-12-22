/* RAC5 role
 * Symbol: func_1994C0
 * Name: SpawnReplacementObject
 * Kind: descriptive
 * Subsystem: Objects / Spawning
 * Confidence: medium
 * Behavior: Creates an object of class 0x7189465F at the place of the first
 *   argument, copies the 44-byte settings block and four values into its data,
 *   and replaces the old object by the new one in the slot list of the owner.
 *   Copies three flag bits, plays an effect at an offset from the object and
 *   starts it with func_19A1F0.
 * Evidence: The class lookup in the table D_0024FC50 followed by func_0844E0
 *   is the common creation sequence; the slot search compares with the first
 *   argument and stores the created object. The class name behind the key is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1994C0; one complete USA placement
 */

/* LEVEL_08.REL:0x1994C0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad0[0x24];
    int id;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad0[0x34];
    Entry *ents;
    unsigned int count;
} Table;

typedef struct {
    int w[11];
} Blk;

struct Obj;

typedef struct {
    Blk blk;
    int w2C;
    int w30;
    int w34;
    int w38;
    struct Obj *owner;
} Data;

typedef struct {
    struct Obj *slot[8];
    char pad20;
    unsigned char count;
} OwnerData;

typedef struct Obj {
    char pad0[0x45];
    unsigned char b45;
    char pad46[0x54 - 0x46];
    void *data;
    char pad58[0x64 - 0x58];
    int flags;
} Obj;

typedef struct {
    Vec3 pos;
    float a;
    float b;
    float c;
    float d;
    char *name;
} Eff;

extern Table *D_0024FC50;
extern Vec3 D_0026D7E8;
extern char D_003E6D38[];
extern int D_00250FEC;

extern Obj *func_0844E0(Entry *e, unsigned int id, Obj *parent, int n);
extern void func_137108(Vec3 *dst, Mat4 *mat, Vec3 *v);
extern void func_110EE0(float a, float b, int c, Eff *eff, int n);
extern void func_19A1F0(Obj *o);

static __inline__ Entry *FindEntry(unsigned int id)
{
    Table *t;
    unsigned int i;

    t = D_0024FC50;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].id == id) {
            return &t->ents[i];
        }
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int id, Obj *parent)
{
    Entry *e;

    e = FindEntry(id);
    if (e == 0) {
        return 0;
    }
    return func_0844E0(e, id, parent, 1);
}

static __inline__ void Replace(OwnerData *od, Obj *from, Obj *to)
{
    unsigned int i;

    for (i = 0; i < od->count; i++) {
        if (od->slot[i] == from) {
            od->slot[i] = to;
            return;
        }
    }
}

void func_1994C0(Obj *parent, Blk *src, int w2c, int w30, int w34, int w38, Obj *owner)
{
    Obj *o;
    Data *d;
    Eff eff;

    o = Spawn(0x7189465F, parent);
    if (o != 0) {
        d = o->data;
        d->w30 = w30;
        d->w2C = w2c;
        d->blk = *src;
        d->w34 = w34;
        d->w38 = w38;
        d->owner = owner;
        if (owner != 0) {
            Replace(owner->data, parent, o);
        }
        o->b45 = 0;
        o->flags = (o->flags & ~0x10) | (parent->flags & 0x10);
        o->flags = (o->flags & ~0x20) | (parent->flags & 0x20);
        o->flags = (o->flags & ~0x40) | (parent->flags & 0x40);
        func_137108(&eff.pos, (Mat4 *)o, &D_0026D7E8);
        eff.name = D_003E6D38;
        eff.a = 0.28f;
        eff.b = 0.35f;
        eff.c = -1.0f;
        eff.d = 1.0f;
        func_110EE0(0.0f, 0.0f, D_00250FEC, &eff, 0x32);
        func_19A1F0(o);
    }
}
