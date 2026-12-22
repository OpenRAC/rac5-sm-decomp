/* RAC5 role
 * Symbol: func_180E60
 * Name: MagnaPlatformActivate
 * Kind: descriptive
 * Subsystem: World objects / Magna Platform
 * Confidence: high
 * Behavior: Relocates the five data pointers of the platform's setup block
 *   and returns 0 when a pointer is empty or either of the two resources is
 *   not loaded. Otherwise clears and tags the platform's state record,
 *   registers its bounding box in the near or the far entry of D_0021B3F8 with
 *   flags taken from the model and the object, and copies the first path point
 *   into the state. Returns 1.
 * Evidence: The body is the activate method of Lvl05MagnaPlatform.
 *   func_07F460 gives the two corners of the bounding box and func_092968
 *   receives the entry, the record, both corners and the flags; boxes wider
 *   than 8 units in x or z go to entry 1. The meaning of the last two
 *   relocated pointers is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x180E60; one complete USA placement
 */

/* LEVEL_05.REL:0x180E60 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x40];
    int loaded_40;
} Resource;

typedef struct {
    char pad_00[4];
    struct {
        char pad_00[0x10];
        Vec3 pos_10;
    } *points_04;
} Path;

typedef struct {
    Path *path_00;
    Resource *res_04;
    Resource *res_08;
    void *data_0C;
    void *data_10;
} Setup;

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

typedef struct Obj Obj;

typedef struct {
    unsigned short h_00;
    unsigned char kind_02;
    unsigned char far_03;
    Obj *owner_04;
    Vec3 target_08;
    unsigned char active_14;
    char pad_15[3];
} State;

struct Obj {
    char pad_00[0x40];
    Model *model_40;
    unsigned char idx_44;
    char pad_45[0xF];
    Setup *setup_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
};

typedef struct {
    char pad_00[0x68];
} Entry;

extern int D_001F5E14;
extern Entry D_0021B3F8[];

extern void *memset(void *dst, int val, unsigned int n);
extern int func_07F460(Vec4 *p0, Vec4 *p1, Obj *o);
extern void func_092968(Entry *e, State *s, Vec4 *p0, Vec4 *p1, unsigned int fl);

static __inline__ int Relocate(int *p)
{
    if (*p == 0) {
        return 0;
    }
    *p = D_001F5E14 + *p;
    return 1;
}

static __inline__ int RelocateLoaded(int *p)
{
    int v = *p;
    Resource *r;

    if (v == 0) {
        return 0;
    }
    r = (Resource *)(D_001F5E14 + v);
    if (r->loaded_40 == 0) {
        *p = 0;
        return 0;
    }
    *p = (int)r;
    return 1;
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

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Register(Entry *e, State *s, Vec4 *p0, Vec4 *p1, unsigned int fl)
{
    func_092968(e, s, p0, p1, fl);
}

int func_180E60(Obj *o)
{
    Setup *setup;
    State *s;
    Rec *rec;
    Vec4 p0;
    Vec4 p1;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int fl2;
    int far;

    setup = o->setup_54;
    s = o->state_58;
    if (!Relocate((int *)&setup->path_00)) {
        return 0;
    }
    if (!RelocateLoaded((int *)&setup->res_04)) {
        return 0;
    }
    if (!RelocateLoaded((int *)&setup->res_08)) {
        return 0;
    }
    if (!Relocate((int *)&setup->data_0C)) {
        return 0;
    }
    if (!Relocate((int *)&setup->data_10)) {
        return 0;
    }
    memset(s, 0, 0x18);
    s->kind_02 = 2;
    s->h_00 = 0xFFFF;
    s->owner_04 = o;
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
    fl2 = fl | 0x1000;
    if (func_07F460(&p0, &p1, o) != 0) {
        far = IsFar(&p0, &p1);
        s->far_03 = far;
        Register(&D_0021B3F8[far], s, &p0, &p1, fl2);
    }
    Copy(&s->target_08, &setup->path_00->points_04->pos_10);
    s->active_14 = 1;
    return 1;
}
