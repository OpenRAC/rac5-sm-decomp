/* RAC5 role
 * Symbol: func_1843E0
 * Name: HitPlayerWithBombParticle
 * Kind: descriptive
 * Subsystem: Combat / Bomb particles
 * Confidence: medium
 * Behavior: Tests one particle of a bomb against the shapes of the player
 *   and damages the player when it touches one. Adds the particle offset to
 *   the position of the bomb, tests the point against the shape list or the
 *   mesh of the player model, takes the damage from the level table D_00208D00
 *   and sets a flag in the owner after a hit. The radius of the particle is
 *   the third argument, 0.3 in the known caller.
 * Evidence: func_01E7A0 and func_10FA58 are the shape and mesh tests,
 *   func_0270A8 returns the difficulty and func_039890 applies a hit to the
 *   player D_002213DC.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1843E0; one complete USA placement
 */

/* LEVEL_05.REL:0x1843E0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int w0;
    int w4;
    float f20;
} Row;

typedef struct {
    unsigned char b0;
    char pad1[3];
    int w4;
} Spec;

typedef struct {
    char pad00[0x10];
    Spec *spec;
    int w14;
    char pad18[0x1C];
} Rec;

typedef struct {
    char pad00[4];
    Rec *recs;
} Cfg;

typedef struct {
    char pad00[0x40];
    Cfg *cfg;
    unsigned char idx;
} Cur;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Owner;

typedef struct {
    char pad00[0x4C];
    Owner *owner;
} Info;

typedef struct {
    char pad00[0x20];
    Vec3 dir20;
    float pad2C;
    Vec3 pos30;
    char pad3C[0x1C];
    Info *info;
} Obj;

typedef struct {
    char pad00[0x24];
    Vec3 pt;
} Pt;

extern Cur *D_002213DC;
extern char D_00208D00[];
extern int D_002096F0;

extern int func_01E7A0(float radius, Vec3 *v, int a, int b, Cur *c);
extern int func_10FA58(float radius, Vec3 *v, int a, Cur *c);
extern int func_0270A8(void);
extern int func_039890(float duration, int effect, int mode, const float *position,
                       const float *axis, void *object);

static __inline__ void AddVec(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void func_1843E0(Obj *o, Pt *p, float radius)
{
    Vec3 v;
    Cur *cur;
    Rec *rec;
    Info *info;
    unsigned char ok;
    int idx;
    int off;
    char *base;

    AddVec(&v, &o->pos30, &p->pt);
    cur = D_002213DC;
    rec = &cur->cfg->recs[cur->idx];
    if (rec->spec != 0) {
        ok = func_01E7A0(radius, &v, rec->spec->w4, rec->spec->b0, cur);
    } else {
        ok = func_10FA58(radius, &v, rec->w14, cur);
    }
    if (ok) {
        info = o->info;
        base = D_00208D00;
        idx = func_0270A8();
        off = idx * 16 + 8;
        off += (D_002096F0 - 1) * 64;
        base += off;
        func_039890(*(float *)(base + 0x20), 0, 3, &o->pos30, &o->dir20, o);
        info->owner->flags |= 0x200000;
    }
}
