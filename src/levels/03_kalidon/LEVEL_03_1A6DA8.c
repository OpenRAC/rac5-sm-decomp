/* RAC5 role
 * Symbol: func_1A6DA8
 * Name: HitActorsInRing
 * Kind: inferred
 * Subsystem: Damage / Radius check
 * Confidence: medium
 * Behavior: Measures the horizontal distance from the object to a shared
 *   position. When the distance lies between the configured radius and that
 *   radius times D_003B2050, and the height difference is below 1, it calls
 *   func_039E80 with an amount taken from a table by D_002336F0 and
 *   func_028170. It then finds up to two linked objects and calls their hit
 *   method when they are within the outer radius plus 1.
 * Evidence: func_01A0B0 copies a four-float position. The method at offset
 *   0x20 of the linked object's table gets the position, direction and source
 *   object with a scale of 1, and accepted code calls the same slot for hits.
 *   Reading func_039E80 as damage to the player is an inference.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A6DA8; one complete USA placement
 */

/* LEVEL_03.REL:0x1A6DA8 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float x, z; } Vec2;
typedef struct { float x, y, z, w; } Vec4;

typedef struct Obj Obj;
typedef struct Target Target;

typedef struct {
    char pad00[0x20];
    void (*hit)(Target *self, int a, int b, Vec3 *pos, Vec4 *dir, Obj *source, float scale);
} Vt;

struct Target {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Vt *vt;
};

typedef struct {
    char pad00[0xA8];
    char *first;
    char *second;
} Links;

typedef struct {
    char pad00[0x54];
    Links *links;
} Owner;

typedef struct {
    float radius;
    Owner *owner;
} Cfg;

struct Obj {
    char pad00[0x20];
    Vec4 dir;
    Vec3 pos;
    char pad3C[0x18];
    Cfg *cfg;
};

typedef struct {
    char pad00[0x20];
    float values[256];
} Table;

extern float D_003B2050;
extern Table D_00232D00;
extern int D_002336F0;

extern void func_01A0B0(float *a0);
extern int func_028170(void);
extern void func_039E80(long long, long long, long long, long long, long long);
extern int func_1A3010(char *object);

static __inline__ void SubXZ(Vec2 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ void SubXZ3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ float LenSqXZ(Vec2 *d)
{
    return d->x * d->x + d->z * d->z;
}

static __inline__ float LenSqXZ3(Vec3 *d)
{
    return d->x * d->x + d->z * d->z;
}

void func_1A6DA8(Obj *o)
{
    Cfg *cfg;
    Links *links;
    Vec4 p;
    Vec3 d;
    float in;
    float out;
    float dist;
    Target *t;
    Vt *vt;
    Vec2 e;
    Table *tbl;
    float *values;
    int idx;
    int off;

    cfg = o->cfg;
    func_01A0B0((float *)&p);
    SubXZ3(&d, (Vec3 *)&p, &o->pos);
    dist = LenSqXZ3(&d);
    in = cfg->radius * cfg->radius;
    out = (cfg->radius * D_003B2050) * (cfg->radius * D_003B2050);
    if (dist < out) {
        if (dist > in && p.y - o->pos.y < 1.0f) {
            tbl = &D_00232D00;
            idx = func_028170();
            off = (idx << 4) + 4;
            off += (D_002336F0 - 1) << 6;
            values = tbl->values;
            ((void (*)(float amount, int a, int b, Vec3 *pos, Vec4 *dir, Obj *source))func_039E80)(*(float *)((char *)values + off), 0, 2, &o->pos, &o->dir, o);
        }
    }
    links = cfg->owner->links;
    t = (Target *)func_1A3010(links->first);
    if (t != 0) {
        SubXZ(&e, &o->pos, &t->pos);
        if (LenSqXZ(&e) < out + 1.0f) {
            vt = t->vt;
            vt->hit(t, 0, 3, &o->pos, &o->dir, o, 1.0f);
        }
    }
    t = (Target *)func_1A3010(links->second);
    if (t != 0) {
        SubXZ(&e, &o->pos, &t->pos);
        if (LenSqXZ(&e) < out + 1.0f) {
            vt = t->vt;
            vt->hit(t, 0, 3, &o->pos, &o->dir, o, 1.0f);
        }
    }
}
