/* RAC5 role
 * Symbol: func_175CC8
 * Name: ActivateGiantClankPlayer
 * Kind: descriptive
 * Subsystem: Giant Clank / Activation
 * Confidence: high
 * Behavior: Activation of the GiantClankPlayer. Links the beam emitter in
 *   the state to the object, sets flag bit 5 of the object, gives the emitter
 *   its table, 100 steps, a range of 100 units and two copies of the template
 *   frame, registers the collision node with the pool chosen by the size of
 *   the bounds, then calls func_173898 on the emitter and func_175C50. Always
 *   returns 1.
 * Evidence: The class callback table names GiantClankPlayer::activate.
 *   D_00220D40 is copied as a 4 by 4 matrix into the two frames, func_0823F0
 *   fills the bounds and func_0958E0 inserts the node. What the emitter draws
 *   is inferred from its frames and range.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x175CC8; one complete USA placement
 */

/* LEVEL_10.REL:0x175CC8 */
typedef struct Obj Obj;

typedef struct {
    float m[16];
} Mat;

typedef struct {
    int link;
    char pad_04[0xA];
    unsigned char kind;
    unsigned char pool;
    Obj *owner;
    int back;
} Node;

typedef struct {
    Obj *owner;
    void *table;
    char pad_08[0x28];
    float range;
    int count34;
    int count38;
    int count3C;
    char pad_40[0xB0];
    int steps;
    Mat start;
    Mat end;
} Emitter;

typedef struct {
    char pad_00[0x50];
    Emitter emitter;
    Node node;
    char pad_1DC[0x44];
    int w220;
} State;

typedef struct {
    char pad_00[0xC];
    int solid;
    int mask1;
    int mask2;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x37];
    unsigned char mode;
} Type;

struct Obj {
    char pad_00[0x40];
    Type *type;
    unsigned char idx;
    char pad_45[0x13];
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad[0x68];
} Pool;

extern Mat D_00220D40;
extern char D_0023E540[];
extern Pool D_00238AF8[];

extern int func_0823F0(float *lo, float *hi, Obj *o);
extern void func_0958E0(Pool *pool, Node *node, float *lo, float *hi, unsigned int flags);
extern void func_173898(Emitter *emitter);
extern void func_175C50(void);

static inline void CopyMat(Mat *d, Mat *s)
{
    d->m[8] = s->m[8];
    d->m[9] = s->m[9];
    d->m[10] = s->m[10];
    d->m[11] = s->m[11];
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[3] = s->m[3];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[7] = s->m[7];
    d->m[12] = s->m[12];
    d->m[13] = s->m[13];
    d->m[14] = s->m[14];
    d->m[15] = s->m[15];
}

static inline int IsLarge(float *lo, float *hi)
{
    float dx = hi[0] - lo[0];
    float dz = hi[2] - lo[2];

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(Obj *o)
{
    Rec *rec = &o->type->recs[o->idx];
    unsigned int flags;

    flags = (o->flags & 0x1420) | 1 | (rec->solid ? 0x80 : 0);
    if (rec->mask1 != 0)
        flags |= 0x100;
    if (rec->mask2 != 0)
        flags |= 0x200;
    if (o->type->mode == 1)
        flags |= 0x800;
    if ((o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void RegisterNode(Node *node, Obj *o, unsigned int extra)
{
    float lo[4];
    float hi[4];
    unsigned int flags;

    node->owner = o;
    node->kind = 2;
    node->back = 0;
    node->link = 0;
    flags = NodeFlags(o) | extra;
    if (func_0823F0(lo, hi, node->owner)) {
        int pool = IsLarge(lo, hi);

        node->pool = pool;
        func_0958E0(&D_00238AF8[pool], node, lo, hi, flags);
    }
}

static inline void InitEmitter(Emitter *e, Obj *o)
{
    e->owner = o;
    o->flags |= 0x20;
    e->table = D_0023E540;
    e->steps = 100;
    e->range = 100.0f;
    e->count34 = 0;
    e->count3C = 0;
    e->count38 = 0;
    CopyMat(&e->start, &D_00220D40);
    CopyMat(&e->end, &D_00220D40);
}

int func_175CC8(Obj *o)
{
    State *st = o->state;
    Emitter *e = &st->emitter;

    InitEmitter(e, o);
    st->w220 = 0;
    RegisterNode(&st->node, o, 0x10);
    func_173898(e);
    func_175C50();
    return 1;
}
