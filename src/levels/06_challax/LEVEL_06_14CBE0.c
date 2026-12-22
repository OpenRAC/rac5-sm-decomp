/* RAC5 role
 * Symbol: func_14CBE0
 * Name: ActivateBustyNurse
 * Kind: descriptive
 * Subsystem: BustyNurse / Lifecycle
 * Confidence: high
 * Behavior: Prepares a BustyNurse when it is activated. It relocates its two
 *   links, claims a slot with the first one, and rebases the settings links.
 *   It then sets the record scale to 1, fills the collision node with flags
 *   derived from the class record, and registers the node in the near or far
 *   collision group by its extent. It returns 1 when ready and 0 when the
 *   object is past its first states or a link is missing.
 * Evidence: The body is the activate callback of BustyNurse. func_15BD78
 *   claims a slot in a twelve-slot table, func_02DCB0 rebases three link
 *   fields, func_07B530 returns the two bounds, and D_0021C478 holds the two
 *   groups selected by an extent above 8.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x14CBE0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x14CBE0 */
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
    char pad_18[0x10];
    float scale_28;
    char pad_2C[8];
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
    unsigned char kind_0E;
    unsigned char far_0F;
    Obj *owner_10;
    int link_14;
    int w_18;
} Node;

typedef struct {
    char pad_00[0x40];
    int w_40;
} Link;

typedef struct {
    char pad_00[0x2C];
    int path_2C;
    int link_30;
    char pad_34[0xA];
    unsigned char r_3E;
    char pad_3F[0x1D];
    float timer_5C;
} State;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char mode_45;
    char pad_46[0xE];
    State *st_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x10];
    unsigned int w_78;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern int D_001F5994;
extern Entry D_0021C478[];
extern int func_15BD78(char *a, Obj *b, int c, float x, float y);
extern int func_02DCB0(State *st);
extern int func_07B530(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_08E1C0(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ int RelocLink(int *p)
{
    Link *l;

    if (*p == 0) {
        return 0;
    }
    l = (Link *)(D_001F5994 + *p);
    if (l->w_40 == 0) {
        *p = 0;
        return 0;
    }
    *p = (int)l;
    return 1;
}

static __inline__ int Reloc(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = D_001F5994 + *p;
    return 1;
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

int func_14CBE0(Obj *o)
{
    State *st;
    Node *n;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int fl;
    unsigned int fl2;
    unsigned int base;
    unsigned int alt;
    int far;

    o->flags_64 |= 0x1000;
    st = o->st_54;
    if (o->mode_45 >= 2) {
        return 0;
    }
    if (!RelocLink(&st->path_2C)) {
        return 0;
    }
    st->r_3E = func_15BD78((char *)st->path_2C, o, (int)st, 0.5f, 0.75f);
    if (!Reloc(&st->link_30)) {
        return 0;
    }
    ((int (*)(State *st, Obj *o))func_02DCB0)(st, o);
    o->cfg_40->recs_04[o->idx_44].scale_28 = 1.0f;
    n = o->node_58;
    n->kind_0E = 2;
    n->owner_10 = o;
    n->link_14 = 0;
    n->w_00 = 0;
    rec = &o->cfg_40->recs_04[o->idx_44];
    base = o->flags_64 & 0x1420;
    alt = base | 1;
    fl = base | 0x81;
    if (rec->a_0C == 0) {
        fl = alt;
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
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x10;
    if (func_07B530(&p0, &p1, o) != 0) {
        far = isFar(&p0, &p1);
        n->far_0F = far;
        func_08E1C0(&D_0021C478[far], n, &p0, &p1, fl2);
    }
    st->timer_5C = 10.0f;
    n->w_18 = 0;
    o->w_78 = (o->w_78 & 0xFFF0FFFF) | 0x20000;
    return 1;
}
