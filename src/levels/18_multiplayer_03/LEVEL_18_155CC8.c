/* RAC5 role
 * Symbol: func_155CC8
 * Name: ActivateLevelCog
 * Kind: descriptive
 * Subsystem: Multiplayer / Level cog
 * Confidence: high
 * Behavior: Refuses with -1 while func_111BB8 reports a busy state, or when
 *   the mode test passes and the class kind is 1. It turns the class record's
 *   stored offset into an address once and returns 0 when that record is
 *   empty. Otherwise it looks up the resource for the kind, prepares a segment
 *   node, builds its flag word from three optional joint entries and the
 *   object's flags, and starts the segment in one of two table entries chosen
 *   by the distance between its two end points. It then registers two
 *   callbacks for the class, sets the start values and returns 1.
 * Evidence: The body is the activate callback of LevelMP03Cog. func_16E080
 *   appends the pair D_001563C0 and D_00156610 to a table keyed by the class,
 *   func_1140D8 reads a resource table, and func_085AA0 receives the chosen
 *   entry of D_001DE778 with the node and both points. The meaning of the flag
 *   bits is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x155CC8; one complete USA placement
 */

/* LEVEL_18.REL:0x155CC8 */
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
    unsigned char kind_04;
} Info;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char b_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int w_14;
} Node;

typedef struct {
    int w_00;
    Node n_04;
    char pad_1C[4];
    float f_20;
    unsigned w_24;
    float f_28;
    unsigned char b_2C;
} Blk;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Info *info_54;
    Blk *blk_58;
    char pad_5C[8];
    unsigned int flags_64;
    unsigned int w_68;
    int w_6C;
    char pad_70[7];
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern char *D_001B5D24;
extern Entry D_001DE778[];
extern char D_001563C0[];
extern char D_00156610[];
extern int func_111BB8(void);
extern unsigned int func_111BF0(void);
extern unsigned int func_1140D8(unsigned int index);
extern int func_073F50(Vec4 *a, Vec4 *b, Obj *o);
extern void func_085AA0(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);
extern void func_16E080(void *a, void *b, void *key, void *d);

static __inline__ int Resolve(int *p)
{
    char *q;

    if (*p == 0) {
        return 0;
    }
    q = D_001B5D24 + *p;
    if (*(int *)(q + 0x40) == 0) {
        *p = 0;
        return 0;
    }
    *p = (int)q;
    return 1;
}

static __inline__ void Spawn(Node *n, Vec4 *a, Vec4 *b, unsigned int fl, int idx)
{
    n->far_0F = idx;
    func_085AA0(&D_001DE778[idx], n, a, b, fl);
}

static __inline__ int IsFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

int func_155CC8(Obj *o)
{
    Info *info;
    Blk *blk;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    int bit;

    if (func_111BB8() != 0) {
        return -1;
    }
    info = o->info_54;
    if (func_111BF0() != 0) {
        if (info->kind_04 == 1) {
            return -1;
        }
    }
    blk = o->blk_58;
    if (!Resolve(&info->w_00)) {
        return 0;
    }
    o->w_6C = func_1140D8(info->kind_04);
    n = &blk->n_04;
    n->owner_10 = o;
    n->b_0E = 2;
    n->w_14 = 0;
    n->w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    fl = (o->flags_64 & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl |= 0x80;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (o->cfg_40->sel_3F == 1) {
        fl |= 0x800;
    }
    bit = (o->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    if (func_073F50(&p0, &p1, n->owner_10)) {
        Spawn(n, &p0, &p1, fl, IsFar(&p0, &p1));
    }
    func_16E080(D_001563C0, D_00156610, o->cfg_40, 0);
    blk->w_00 = 0;
    blk->w_24 = 0x89719487;
    blk->f_28 = 1.0f;
    blk->f_20 = 9.0f;
    blk->b_2C = 1;
    o->w_68 = 0xFFFFFFFF;
    o->b_77 = 0x60;
    return 1;
}
