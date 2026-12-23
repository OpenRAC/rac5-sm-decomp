/* RAC5 role
 * Symbol: func_17FDB0
 * Name: ActivateMedicTurret
 * Kind: descriptive
 * Subsystem: Objects / Medic turret
 * Confidence: high
 * Behavior: Activates a medic turret. It clears and prepares the proxy node,
 *   computes the collision flags, registers the node and resolves the link to
 *   the linked object. When the stored counter has reached the limit of the
 *   turret, it passes the linked object to a helper, sets the state to 5 and
 *   returns 1. Otherwise it clears the eight slots, resolves the four stored
 *   links and returns 0 if one of them is empty; then it installs its two
 *   callbacks, starts its parts and returns 1.
 * Evidence: The class table names the slot Lvl06MedicTurret::activate.
 *   func_07B530 computes the bounds, func_08DEC0 adds the node to a grid of
 *   D_0021C478, D_001F5994 is the base added to stored links and func_1820C8
 *   and func_182500 are stored in the callback table of the object. What the
 *   counter read by func_0258B8 counts is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x17FDB0; one complete USA placement
 */

/* LEVEL_06.REL:0x17FDB0 */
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
    unsigned short h_00;
    unsigned char b_02;
    unsigned char far_03;
    Obj *owner_04;
    char pad_08[0x2C];
} Node;

typedef struct {
    int w_00;
    char pad_04[4];
    int w_08;
    int w_0C;
    int slot_10[8];
    int w_30;
    char pad_34[2];
    unsigned char b_36;
    unsigned char b_37;
    char sub_38[0x80];
    int p_B8;
    int n_BC;
} Info;

typedef struct Hooks {
    char pad_00[0xDC];
    int h_DC;
    int h_E0;
} Hooks;

struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char state_45;
    char pad_46[2];
    Hooks *hooks_48;
    char pad_4C[8];
    Info *info_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern char *D_001F5994;
extern Entry D_0021C478[];
extern char D_00211C20[];
extern void func_1820C8(Obj *o);
extern void func_182500(Obj *o);
extern void *memset(void *p, int c, int n);
extern int func_07B530(float *a, float *b, Obj *o);
extern void func_08DEC0(Entry *e, Node *n, float *a, float *b, unsigned int fl);
extern unsigned int func_0258B8(int offset, unsigned char mask);
extern void func_17DE20(Obj *target);
extern void func_071660(char *dst, int a, int b, int c, char *tab);
extern void func_082798(char *sub, unsigned char a, unsigned char b);
extern int func_084BE0(Hooks *h, char *sub);
extern void func_182760(Obj *o);

static __inline__ int Relocate(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = (int)(D_001F5994 + *p);
    return 1;
}

static __inline__ int Resolve(int *p)
{
    char *q;

    if (*p == 0) {
        return 0;
    }
    q = D_001F5994 + *p;
    if (*(int *)(q + 0x40) == 0) {
        *p = 0;
        return 0;
    }
    *p = (int)q;
    return 1;
}

static __inline__ int IsFar(float *a, float *b)
{
    float dx = b[0] - a[0];
    float dz = b[2] - a[2];

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Register(Node *n, float *lo, float *hi, int set, unsigned int flags)
{
    n->far_03 = set;
    func_08DEC0(&D_0021C478[set], n, lo, hi, flags);
}

static __inline__ unsigned int BuildFlags(Obj *o)
{
    Rec *rec = &o->cfg_40->recs_04[o->idx_44];
    unsigned int base = o->flags_64 & 0x1420;
    unsigned int plain = base | 1;
    unsigned int fl = base | 0x81;

    if (rec->a_0C == 0)
        fl = plain;
    if (rec->b_10 != 0)
        fl |= 0x100;
    if (rec->c_14 != 0)
        fl |= 0x200;
    if (o->cfg_40->sel_3F == 1)
        fl |= 0x800;
    if ((o->flags_64 >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static __inline__ void SetupNode(Obj *o, Node *n)
{
    float p0[4];
    float p1[4];
    unsigned int fl;

    n->b_02 = 2;
    n->h_00 = 0xFFFF;
    n->owner_04 = o;
    fl = BuildFlags(o) | 0x10;
    if (func_07B530(p0, p1, o) != 0)
        Register(n, p0, p1, IsFar(p0, p1), fl);
}

int func_17FDB0(Obj *o)
{
    Node *n;
    Info *info;
    unsigned int i;

    n = o->node_58;
    info = o->info_54;
    memset(n, 0, sizeof(Node));
    SetupNode(o, n);
    Resolve(&info->p_B8);
    if (func_0258B8(0x4C, 0xFF) >= (unsigned int)info->n_BC) {
        func_17DE20((Obj *)info->p_B8);
        o->state_45 = 5;
        o->flags_64 |= 0x10;
        ((Obj *)info->p_B8)->flags_64 |= 0x200000;
        return 1;
    }
    for (i = 0; i < 8; i++)
        info->slot_10[i] = 0;
    if (Relocate(&info->w_0C) && Relocate(&info->w_00) && Resolve(&info->w_08) && Relocate(&info->w_30)) {
        func_071660((char *)n + 8, 0, 0x42, 0x43, D_00211C20);
        o->hooks_48->h_E0 = (int)func_1820C8;
        o->hooks_48->h_DC = (int)func_182500;
        func_082798(info->sub_38, 8, 1);
        func_084BE0(o->hooks_48, info->sub_38);
        info->b_37 = 0;
        info->b_36 = 1;
        func_182760(o);
        return 1;
    }
    return 0;
}
