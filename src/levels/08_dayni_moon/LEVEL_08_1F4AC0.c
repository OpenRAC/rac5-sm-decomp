/* RAC5 role
 * Symbol: func_1F4AC0
 * Name: ThresherB_activate
 * Kind: descriptive
 * Subsystem: Moby / ThresherB
 * Confidence: high
 * Behavior: Sets two byte fields of the object to 50, then spawns two child
 *   objects of the same class and variant. If the first spawn fails it returns
 *   0; if the second fails it also releases the first child and returns 0.
 *   Otherwise it copies the two bytes to the children, places them at two
 *   offsets relative to the parent, builds a collision proxy around its owner
 *   and registers it in the pool selected by the proxy kind. It returns 1.
 * Evidence: The class callback table names this function as
 *   ThresherB::activate. func_0844E0 creates the children from the table entry
 *   found by hash, func_0845F8 and func_084758 release one, and func_09D190
 *   registers the proxy with bounds and a flag word. The meaning of the two
 *   bytes at 0x76 and 0x77 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F4AC0; one complete USA placement
 */

/* LEVEL_08.REL:0x1F4AC0 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x24];
    unsigned int hash_24;
    char pad_28[0x44 - 0x28];
} Item;

typedef struct {
    char pad_00[0x34];
    Item *items_34;
    unsigned int count_38;
} Table;

typedef struct {
    char pad_00[0x68];
} Pool;

typedef struct {
    char pad_00[3];
    unsigned char idx_03;
    Obj *owner_04;
    char pad_08[0x20 - 8];
    unsigned char kind_20;
    unsigned char pad_21;
    unsigned short extra_22;
} Sub;

typedef struct {
    Obj *a_00;
    Obj *b_04;
    int w_08;
    char pad_0C[4];
    float off0_10[3];
    float off1_1C[3];
} Info;



typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x1C];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Cfg;

struct Obj {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[4];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x58 - 0x45];
    Info *info_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
    char pad_68[0x76 - 0x68];
    unsigned char b_76;
    unsigned char b_77;
};

extern Table *D_0024FC50;
extern Pool D_0027E978[];
extern float D_00276E00[];
extern float D_00276E10[];

extern Obj *func_0844E0(Item *e, unsigned int key, Obj *o, int flags);
extern void func_0845F8(Obj *o, int a);
extern void func_084758(Obj *o);
extern void func_137108(float *out, Obj *o, float *src);
extern void func_013450(void *p, Obj *o, int a, int b);
extern void func_09D190(Pool *e, void *s, float *a, float *b, unsigned int fl);

static __inline__ void Add3(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

static __inline__ Item *Find(unsigned int hash)
{
    Table *t;
    unsigned int i;

    t = D_0024FC50;
    for (i = 0; i < t->count_38; i++) {
        if (t->items_34[i].hash_24 == hash) {
            return &t->items_34[i];
        }
    }
    return 0;
}

static __inline__ Obj *Spawn(Obj *o)
{
    Item *e;

    e = Find(0x5EB111E6u);
    if (e == 0)
        return 0;
    return func_0844E0(e, 0x2D84CEDBu, o, 0xFF);
}

int func_1F4AC0(Obj *o)
{
    Info *in;
    Sub *sub;
    Obj *c;
    Obj *p;
    Rec *rec;
    Cfg *cfg;
    float a[3];
    float b[3];
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int f;
    unsigned int kind;
    unsigned int all;

    o->b_76 = 0x32;
    o->b_77 = 0x32;
    in = o->info_58;
    in->a_00 = Spawn(o);
    if (in->a_00 == 0)
        return 0;
    in->b_04 = Spawn(o);
    if (in->b_04 == 0) {
        c = in->a_00;
        func_0845F8(c, 1);
        if (c->flags_64 & 6)
            func_084758(c);
        return 0;
    }
    in->a_00->b_76 = 0x32;
    in->a_00->b_77 = 0x32;
    in->b_04->b_76 = 0x32;
    in->b_04->b_77 = 0x32;
    sub = (Sub *)&in->w_08;
    func_137108(in->a_00->pos, o, D_00276E00);
    func_137108(in->b_04->pos, o, D_00276E10);
    func_013450(sub, o, 2, 0x1C);
    p = sub->owner_04;
    Add3(a, in->off0_10, p->pos);
    Add3(b, in->off1_1C, p->pos);
    cfg = p->cfg_40;
    rec = &cfg->recs_04[p->idx_44];
    f = p->flags_64;
    kind = sub->kind_20;
    base = f & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->a_0C == 0)
        fl = alt;
    if (rec->b_10 != 0)
        fl |= 0x100;
    if (rec->c_14 != 0)
        fl |= 0x200;
    if (cfg->sel_3F == 1)
        fl |= 0x800;
    if ((f >> 3) & 1)
        fl |= 0x400;
    all = fl | sub->extra_22;
    sub->idx_03 = kind;
    func_09D190(&D_0027E978[kind], sub, a, b, all);
    return 1;
}
