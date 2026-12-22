/* RAC5 role
 * Symbol: func_15D660
 * Name: BotFlinger_Activate
 * Kind: descriptive
 * Subsystem: Enemies / Bot flinger
 * Confidence: high
 * Behavior: Starts a bot flinger: turns stored offsets into pointers,
 *   doubles the scale of the linked object when a global option is set,
 *   converts its rate to frames, installs the update and draw functions,
 *   registers its attack record and enters its box into the grid. It then
 *   looks up the shared target range once and returns 1, or 0 when that asset
 *   is missing.
 * Evidence: Installed as the BotFlinger::activate callback; func_15F9B0 and
 *   func_15FAC0 are stored in the handler slots, func_088610 returns the box
 *   and func_09BC40 registers it, and the range at D_0021C450 is the one
 *   accepted code scans for the nearest target. The meaning of the option flag
 *   is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15D660; one complete USA placement
 */

/* LEVEL_02.REL:0x15D660 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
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
} Model;

typedef struct {
    char pad_00[0x40];
    int loaded_40;
    float scale_44;
} Resource;

typedef struct {
    char pad_00[0x10];
    Vec3 offset_10;
    char pad_1C[0x28];
} Attack;

typedef struct {
    char pad_00[0xDC];
    void (*update_DC)(Obj *o);
    void (*draw_E0)(Obj *o);
} Actor;

typedef struct {
    char pad_00[8];
    float rate_08;
    char pad_0C[0x40];
    int spawner_4C;
    Attack attack_50;
    char pad_94[0x32];
    unsigned char linked_C6;
    char pad_C7[5];
    Resource *target_CC;
} Setup;

typedef struct {
    int next_00;
    char pad_04[0xA];
    unsigned char kind_0E;
    unsigned char far_0F;
    Obj *owner_10;
    void *prev_14;
} Node;

typedef struct {
    char pad_00[0xB4];
    Node node_B4;
    char pad_CC[0x30];
} State;

struct Obj {
    char pad_00[0x40];
    Model *model_40;
    unsigned char idx_44;
    char pad_45[3];
    Actor *actor_48;
    char pad_4C[8];
    Setup *setup_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
};

typedef struct {
    char pad_00[0x68];
} Entry;

typedef struct {
    char pad_00[0x80];
} Target;

typedef struct {
    char pad_00[0xC];
    Target *first_0C;
    char pad_10[0x14];
    unsigned int key_24;
    char pad_28[8];
    unsigned int count_30;
    char pad_34[0x10];
} Asset;

typedef struct {
    char pad_00[0x34];
    Asset *assets_34;
    unsigned int count_38;
} AssetTable;

extern int D_0021BD54;
extern unsigned char D_0020B12C;
extern Vec3 D_0022CDF8;
extern Entry D_00246BF8[];
extern int D_002AF2DC;
extern unsigned int D_0021C44C;
extern Target *D_0021C450[];
extern Target *D_0021C454;
extern AssetTable *D_0021BD50;

extern void *memset(void *dst, int val, unsigned int n);
extern void func_160268(Obj *o, unsigned char a, unsigned char b);
extern void func_15F9B0(Obj *o);
extern void func_15FAC0(Obj *o);
extern void func_090250(Attack *attack, int a, int b);
extern int func_092660(Actor *actor, Attack *attack);
extern int func_088610(Vec4 *lo, Vec4 *hi, Obj *o);
extern void func_09BC40(Entry *e, Node *n, Vec4 *lo, Vec4 *hi, unsigned int fl);

static __inline__ int Relocate(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = D_0021BD54 + *p;
    return 1;
}

static __inline__ int RelocateLoaded(int *p)
{
    int v = *p;
    Resource *r;

    if (v == 0) {
        return 0;
    }
    r = (Resource *)(D_0021BD54 + v);
    if (r->loaded_40 == 0) {
        *p = 0;
        return 0;
    }
    *p = (int)r;
    return 1;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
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

static __inline__ void Register(Entry *e, Node *n, Vec4 *lo, Vec4 *hi, unsigned int fl)
{
    func_09BC40(e, n, lo, hi, fl);
}

static __inline__ Asset *FindAsset(unsigned int key)
{
    AssetTable *t;
    unsigned int i;

    t = D_0021BD50;
    for (i = 0; i < t->count_38; i++) {
        if (t->assets_34[i].key_24 == key) {
            return &t->assets_34[i];
        }
    }
    return 0;
}

int func_15D660(Obj *o)
{
    Setup *setup;
    State *s;
    Node *n;
    Rec *rec;
    Vec4 lo;
    Vec4 hi;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int fl2;
    int far;
    Asset *asset;

    setup = o->setup_54;
    RelocateLoaded(&setup->spawner_4C);
    if (setup->linked_C6 != 0) {
        Relocate((int *)&setup->target_CC);
    }
    if (D_0020B12C != 0) {
        setup->target_CC->scale_44 *= 2.0f;
    }
    func_160268(o, 2, 0);
    setup->rate_08 *= 0.033333335f;
    o->b_77 = 0x20;
    o->b_76 = 8;
    o->actor_48->update_DC = func_15F9B0;
    o->actor_48->draw_E0 = func_15FAC0;
    func_090250(&setup->attack_50, 6, 4);
    func_092660(o->actor_48, &setup->attack_50);
    Copy(&setup->attack_50.offset_10, &D_0022CDF8);
    s = o->state_58;
    memset(s, 0, sizeof(State));
    n = &s->node_B4;
    n->kind_0E = 2;
    n->owner_10 = o;
    n->prev_14 = 0;
    n->next_00 = 0;
    rec = &o->model_40->recs_04[o->idx_44];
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
    if (o->model_40->sel_3F == 1) {
        fl |= 0x800;
    }
    if ((o->flags_64 >> 3) & 1) {
        fl |= 0x400;
    }
    fl2 = fl | 0x10;
    if (func_088610(&lo, &hi, n->owner_10) != 0) {
        far = IsFar(&lo, &hi);
        n->far_0F = far;
        Register(&D_00246BF8[far], n, &lo, &hi, fl2);
    }
    D_0021C44C = (D_0021C44C & 0xF800FFFF) | (D_002AF2DC << 16);
    if (D_0021C450[0] == 0) {
        asset = FindAsset(0x46B07A3E);
        if (asset == 0) {
            return 0;
        }
        D_0021C450[0] = asset->first_0C;
        D_0021C454 = D_0021C450[0] + asset->count_30;
    }
    return 1;
}
