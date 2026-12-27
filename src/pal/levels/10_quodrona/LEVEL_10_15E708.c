/* RAC5 role
 * Symbol: func_15E708
 * Name: ActivateCrystalGroundShard
 * Kind: descriptive
 * Subsystem: Effects / Crystal shard
 * Confidence: high
 * Behavior: Starts a crystal ground shard. It gives the object a random
 *   timer between 27 and 32, and its effect record two random scale factors
 *   and a fixed one of 0.1, then calls func_15ECD8. It sets up the proxy node
 *   at offset 0x78 with owner and kind 2, builds the flag word from the object
 *   flags, the model entry and the class mode, and registers the node with the
 *   near or far pool when func_0823F0 yields bounds. The result is always 1.
 * Evidence: The class table names this callback
 *   CrystalGroundShard::activate. The proxy setup and flag tests match the
 *   other accepted activation callbacks; the meaning of the two scale factors
 *   is not known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x15FA40
 */

/* LEVEL_10.REL:0x15FA40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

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

typedef struct Obj Obj;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char b_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int w_14;
} Node;

typedef struct {
    char pad_00[4];
    float f_04;
    float f_08;
    float f_0C;
    char pad_10[0x68];
    Node n;
} Dst;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Dst *dst_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[8];
    float f_70;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_00238AF8[];
extern int rand(void);
extern void func_15ECD8(Obj *o);
extern int func_0823F0(Vec4 *a, Vec4 *b, Obj *o);
extern void func_0958E0(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ void spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    func_0958E0(&D_00238AF8[idx], n, a, b, fl);
}

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ float RandomRange(float base, float range)
{
    return (float)rand() * 4.656613e-10f * range + base;
}

int func_15E708(Obj *o)
{
    Dst *d;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int base;
    int bit;

    d = o->dst_58;
    o->f_70 = RandomRange(22.50045f, (5.0000973f / STEP));
    d->f_08 = RandomRange(0.42f, -0.16999999f);
    d->f_0C = RandomRange(1.8f, 0.29999995f);
    d->f_04 = 0.1f;
    func_15ECD8(o);
    n = &d->n;
    n->owner_10 = o;
    n->b_0E = 2;
    n->w_14 = 0;
    n->w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    base = o->flags_64 & 0x1420;
    fl = base | 1;
    if (rec->a_0C != 0)
        fl = base | 0x81;
    if (rec->b_10 != 0)
        fl |= 0x100;
    if (rec->c_14 != 0)
        fl |= 0x200;
    if (o->cfg_40->sel_3F == 1)
        fl |= 0x800;
    bit = (o->flags_64 >> 3) & 1;
    if (bit != 0)
        fl |= 0x400;
    if (func_0823F0(&p0, &p1, n->owner_10))
        spawn(n, &p0, &p1, fl, isFar(&p0, &p1));
    return 1;
}
