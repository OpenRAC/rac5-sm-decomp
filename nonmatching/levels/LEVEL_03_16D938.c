/* LEVEL_03.REL:0x16D938
 * 408-byte local exact with -fno-gcse. The default first differs at +0x10 by
 * preserving the second endpoint address across calls. Reopen with a
 * qualified per-source route and indexed-proxy family bindings.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int record_0C;
    int record_10;
    int record_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *records;
    char pad_08[0x37];
    unsigned char mode_3F;
} Cfg;

typedef struct Actor Actor;

typedef struct {
    unsigned short id;
    char pad2;
    unsigned char pool_index;
    Actor *owner;
} State;

struct Actor {
    char pad_00[0x40];
    Cfg *model;
    unsigned char model_index;
    char pad_45[0x13];
    State *proxy;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_0024A578[];
extern int func_081B70(void *a, void *b, void *c);
extern void func_095488(Entry *pool, unsigned int index);
extern void func_094EA0(Entry *pool, State *state, Vec3 *a, Vec3 *b, unsigned int flags);

static __inline__ int selectPool(Vec3 *a, Vec3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void release(State *state)
{
    int offset = state->pool_index * sizeof(Entry);
    Entry *pool;

    offset += (int)D_0024A578;
    pool = (Entry *)offset;

    if (state->id != 0xFFFF) {
        func_095488(pool, state->id);
        state->id = 0xFFFF;
    }
}

void func_16D938(Actor *o)
{
    State *n;
    Rec *rec;
    Vec3 p0;
    Vec3 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;

    rec = &o->model->records[o->model_index];
    n = o->proxy;
    base = o->flags & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->record_0C == 0) {
        fl = alt;
    }
    if (rec->record_10 != 0) {
        fl |= 0x100;
    }
    if (rec->record_14 != 0) {
        fl |= 0x200;
    }
    if (o->model->mode_3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x1010;
    if (func_081B70(&p0, &p1, n->owner) != 0) {
        int far = selectPool(&p0, &p1);

        release(n);
        n->pool_index = far;
        func_094EA0(&D_0024A578[far], n, &p0, &p1, fl2);
    } else {
        release(n);
    }
}
