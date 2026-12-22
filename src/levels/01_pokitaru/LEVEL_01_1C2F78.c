/* RAC5 role
 * Symbol: func_1C2F78
 * Name: UpdateTimedBlastObject
 * Kind: inferred
 * Subsystem: Objects / Update
 * Confidence: medium
 * Behavior: Runs one frame of an object that owns a registered bounds
 *   segment. It moves the object by the step of its state, places both end
 *   points of the segment from the owner position, rebuilds the owner flags
 *   and registers the segment again in the grid of its set. It then counts the
 *   frame; on frames 50 to 52 it tests the targets in front of the object and,
 *   when that succeeds, spawns a blast with the damage value of the current
 *   level. A pending hit is forwarded as a reaction code.
 * Evidence: func_0145D0 moves the position by the step, func_095858 and
 *   func_095270 remove and add the segment in D_0022F6F8, func_014358 notifies
 *   the objects found ahead, D_00219E00 is the table indexed by the level
 *   number D_0021A7F0, and func_1C3630 gives the reaction code passed to
 *   func_1C1E90. The object class is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C2F78; one complete USA placement
 */

/* LEVEL_01.REL:0x1C2F78 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int pad_00[3];
    int w0C;
    int w10;
    int w14;
    char pad_18[0x34 - 0x18];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x37];
    unsigned char b3F;
} Table;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[4];
    Table *table;
    unsigned char idx;
    char pad_45[0x1F];
    unsigned int flags;
} Owner;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char set;
    Owner *owner;
    Vec3 a;
    Vec3 b;
    unsigned char b20;
    char pad_21;
    unsigned short h22;
} Slot;

typedef struct {
    char pad_00[0x10];
    Slot sl;
    char pad_34[0x28];
    Vec3 step;
    char pad_68[0x18];
    unsigned short cnt;
} State;

typedef struct {
    char pad_00[0x10];
    void *w10;
} Sub;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x18];
    Sub *w54;
    State *state;
} Actor;

typedef struct {
    char pad60[0x60];
    void *entries;
    void *nodes;
} Obj;

extern Obj D_0022F6F8[];
extern int D_0021A7F0;
typedef struct {
    float first[2][4];
    float second[2][4];
} LevelRow;

extern LevelRow D_00219E00[];
extern int func_0145D0(Vec3 *pos, Vec3 *delta, void *checker, void *arg, float radius);
extern int func_030AB8(Sub *w, Vec3 *pos, int check);
extern void func_095858(Obj *o, unsigned int index);
extern void func_095270(Obj *o, unsigned short *handle, Vec3 *a, Vec3 *b, unsigned int flags);
extern int func_014358(Actor *o, float a, float b, float c);
extern int func_028290(void);
extern int func_01A4B0(int count, int kind, Vec3 *pos, int target, Actor *src, float amount, float height);
extern int func_07CAB8(char *object, int mode);
extern int func_1C3630(Actor *obj);
extern void func_1C1E90(Actor *a, int mask, int value);

static __inline__ float LevelValue(int column)
{
    return D_00219E00[D_0021A7F0 - 1].second[func_028290()][column];
}

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095858(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void Add(Vec3 *out, Vec3 *p, Vec3 *q)
{
    out->x = p->x + q->x;
    out->y = p->y + q->y;
    out->z = p->z + q->z;
}

void func_1C2F78(Actor *a)
{
    State *s;
    Slot *sl;
    Owner *o;
    Rec *r;
    Vec3 p0;
    Vec3 p1;
    Sub *w;
    unsigned int f;
    unsigned int v;
    unsigned int plain;
    unsigned int u;
    unsigned char set;

    w = a->w54;
    s = a->state;
    func_0145D0(&a->pos, &s->step, w->w10, 0, 0.2f);
    func_030AB8(w, &a->pos, 1);
    sl = &s->sl;
    o = sl->owner;
    Add(&p0, &sl->a, &o->pos);
    Add(&p1, &sl->b, &o->pos);
    r = &o->table->recs[o->idx];
    f = o->flags & 0x1420;
    plain = f | 1;
    v = f | 0x81;
    if (r->w0C == 0)
        v = plain;
    if (r->w10 != 0)
        v |= 0x100;
    if (r->w14 != 0)
        v |= 0x200;
    if (o->table->b3F == 1)
        v |= 0x800;
    if (o->flags >> 3 & 1)
        v |= 0x400;
    set = sl->b20;
    u = v | sl->h22;
    Release(&D_0022F6F8[sl->set], &sl->slot);
    sl->set = set;
    func_095270(&D_0022F6F8[set], &sl->slot, &p0, &p1, u);
    s->cnt++;
    if ((unsigned short)(s->cnt - 0x32) < 3 && func_014358(a, 1.2f, 2.0f, 0.8660254f) != 0)
        func_01A4B0(2, 1, &a->pos, 0, a, LevelValue(2), 1.0f);
    if (func_07CAB8((char *)a, 0) != 0)
        func_1C1E90(a, 0xFF, (unsigned char)func_1C3630(a));
}
