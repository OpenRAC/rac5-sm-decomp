/* USA LEVEL_03:0x1970F0. Initialize the static platform and register its
 * collision proxy when its model and current attachment permit it. */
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
    int d_14;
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
    char pad_00[0xE];
    unsigned char kind_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int link_14;
} Sub;

typedef struct {
    char pad_00[0x68];
} Entry;

typedef struct {
    int w_00;
    int w_04;
    char pad_08[0x14];
    float f_1C;
    float f_20;
} Node;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    char pad_45[0x13];
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x76 - 0x68];
    unsigned char b_76, b_77;
};

extern Entry D_0024A578[];
extern int func_081B70(void *a, void *b, void *c);
extern void func_0951A0(Entry *e, Sub *s, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

int func_1970F0(Obj *o)
{
    Node *n;
    Sub *sub;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int base;
    unsigned int old;
    int far;
    Cfg *cfg;

    o->b_77 = 0x20;
    old = o->flags_64 | 0x1010;
    o->b_76 = 0x20;
    o->flags_64 = old;
    cfg = o->cfg_40;
    n = o->node_58;
    sub = (Sub *)n;
    rec = (Rec *)(o->idx_44 * sizeof(Rec) + (int)cfg->recs_04);
    if (rec->d_14 != 0) {
        if (sub->link_14 == 0) {
            base = old & 0x1420;
            fl = base | 1;
            if (rec->a_0C != 0) {
                fl = base | 0x81;
            }
            if (rec->b_10 != 0) {
                fl |= 0x100;
            }
            fl |= 0x200;
            if (cfg->sel_3F == 1) {
                fl |= 0x800;
            }
            if ((old >> 3) & 1) {
                fl |= 0x400;
            }
            if (func_081B70(&p0, &p1, sub->owner_10) != 0) {
                far = isFar(&p0, &p1);
                sub->far_0F = far;
                func_0951A0(&D_0024A578[far], sub, &p0, &p1, fl);
            }
        }
    }
    return 1;
}
