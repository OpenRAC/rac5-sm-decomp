/* RAC5 role
 * Symbol: func_16C830
 * Name: CreateTrailObject
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Creates an object of class 0xEEDFF627, plays its start sounds,
 *   places its center and tail points at the given position and stores the
 *   owner, a value and a kind byte. It then computes the aim point and
 *   initializes four trails between tail and aim, two white, one with color
 *   0xFFFF0000 and one with color 0xFF0000FF, with half a turn between the two
 *   trails of a pair. Returns the object or 0.
 * Evidence: The class lookup in D_0021B090 followed by func_07E6D8 is the
 *   common creation sequence, func_1668E0 is the accepted aim point
 *   computation and func_1FE0A8 the accepted trail initializer that receives
 *   the two points and a color. The game object behind the class key is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x16C830; one complete USA placement
 */

/* LEVEL_07.REL:0x16C830 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    unsigned int key;
    char pad_28[0x44 - 0x28];
} Ent;

typedef struct {
    char pad_00[0x34];
    Ent *ents;
    unsigned int count;
} Tbl;

typedef struct {
    char pad_00[0x14];
    float a, b, c, d;
} Rec;

typedef struct {
    void *pool;
} Manager;

typedef struct {
    char pad_00[0x1C];
    float angle;
    char pad_20[0x18];
} Trail;

typedef struct {
    Trail trails[4];
    void *owner;
    int value;
    int sound;
    unsigned char kind;
} Link;

typedef struct {
    char pad_00[0x10];
    Vec3 tail;
    char pad_1C[4];
    Vec3 center;
    char pad_2C[4];
    Vec3 aim;
    char pad_3C[0x58 - 0x3C];
    Link *link;
} Obj;

extern Tbl *D_0021B090;
extern Rec *D_0021BB90;
extern Rec *D_0021BB94;
extern char D_0022CAC0[];
extern char D_00234F80[];
extern Manager D_003AB058;
extern Manager D_003AB05C;
extern Obj *func_07E6D8(Ent *e, unsigned int key, void *place, int flags);
extern void func_082B38(Obj *o, Rec *r, void *p, int a, int b, int c, int d, int e,
                        float f0, float f1, float f2, float f3);
extern void func_1668E0(void *o, Vec3 *out);
extern void func_1FE0A8(void *pool, Trail *trail, char *setup, Vec3 *p1, Vec3 *p0, unsigned int color, float f);

static __inline__ Ent *Find(unsigned int key)
{
    Tbl *t;
    unsigned int i;

    t = D_0021B090;
    for (i = 0; i < t->count; i++) {
        if (t->ents[i].key == key) {
            return &t->ents[i];
        }
    }
    return 0;
}

static __inline__ Obj *Spawn(unsigned int key, int a, void *place, int flags)
{
    Ent *e;

    e = Find(key);
    if (e == 0) {
        return 0;
    }
    return func_07E6D8(e, a, place, flags);
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

Obj *func_16C830(void *owner, Vec3 *pos, int value, int kind)
{
    Obj *o;
    Link *l;

    o = Spawn(0xEEDFF627, 0, D_0022CAC0, 255);
    if (o == 0) {
        return 0;
    }
    l = o->link;
    if (D_0021BB90 != 0) {
        func_082B38(o, D_0021BB90, 0, 0, 0, 0, 0, 1, D_0021BB90->a, D_0021BB90->b, D_0021BB90->c, D_0021BB90->d);
    }
    if (kind != 0 && D_0021BB94 != 0) {
        func_082B38(o, D_0021BB94, &l->sound, 0, 0, 0, 0, 1, D_0021BB94->a, D_0021BB94->b, D_0021BB94->c, D_0021BB94->d);
    } else {
        l->sound = 0;
    }
    Copy(&o->center, pos);
    Copy(&o->tail, pos);
    l->owner = owner;
    l->value = value;
    l->kind = kind;
    func_1668E0(owner, &o->aim);
    func_1FE0A8(D_003AB058.pool, &l->trails[0], D_00234F80, &o->aim, &o->tail, 0xFFFFFFFF, 0.3f);
    func_1FE0A8(D_003AB058.pool, &l->trails[1], D_00234F80, &o->aim, &o->tail, 0xFFFFFFFF, 0.3f);
    l->trails[1].angle = 3.1415927f;
    func_1FE0A8(D_003AB05C.pool, &l->trails[2], D_00234F80, &o->aim, &o->tail, 0xFFFF0000, 0.3f);
    func_1FE0A8(D_003AB05C.pool, &l->trails[3], D_00234F80, &o->aim, &o->tail, 0xFF0000FF, 0.3f);
    l->trails[3].angle = 3.1415927f;
    return o;
}
