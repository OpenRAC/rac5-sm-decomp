/* RAC5 role
 * Symbol: func_1F3F38
 * Name: ThresherA_activate
 * Kind: descriptive
 * Subsystem: Moby / ThresherA
 * Confidence: high
 * Behavior: Converts the period setting from seconds to whole frames and the
 *   blade speed from degrees per second to radians per frame, sets the
 *   object's scale to 1 and two byte fields to 50. It turns the stored offset
 *   of a linked record into a pointer and returns 0 when that record has no
 *   model. It spawns the blade object and returns 0 when that fails; otherwise
 *   it places the blade at an offset relative to the object, builds a
 *   collision proxy with two bounds around the proxy's owner, registers it in
 *   the pool chosen by its kind, clears three counters and returns 1.
 * Evidence: The class callback table names this function as
 *   ThresherA::activate. func_0844E0 creates the blade from the table entry
 *   found by hash, func_013450 initializes the proxy and func_09D190 registers
 *   it. The meaning of the two bytes at 0x76 and 0x77 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1F3F38; one complete USA placement
 */

/* LEVEL_08.REL:0x1F3F38 */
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
    float off0_08[3];
    float off1_14[3];
    unsigned char kind_20;
    unsigned char pad_21;
    unsigned short extra_22;
} Sub;

typedef struct {
    Obj *blade_00;
    int w_04;
    Sub sub_08;
    int w_2C;
    int w_30;
} Info;

typedef struct {
    float period_00;
    unsigned int link_04;
    float speed_08;
} Settings;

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
    unsigned char state_45;
    char pad_46[0x54 - 0x46];
    Settings *settings_54;
    Info *info_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
    char pad_68[8];
    float scale_70;
    char pad_74[2];
    unsigned char b_76;
    unsigned char b_77;
};

extern Table *D_0024FC50;
extern Pool D_0027E978[];
extern char *D_0024FC54;
extern float D_00276CE0[];

extern Obj *func_0844E0(Item *e, unsigned int key, Obj *o, int flags);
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
    return func_0844E0(e, 0x01AA0D76u, o, 0xFF);
}

static __inline__ int Resolve(unsigned int *link)
{
    unsigned int offset;
    Obj *object;

    offset = *link;
    if (offset == 0) {
        return 0;
    }
    object = (Obj *)(D_0024FC54 + offset);
    if (object->cfg_40 == 0) {
        *link = 0;
        return 0;
    }
    *link = (unsigned int)object;
    return 1;
}

int func_1F3F38(Obj *o)
{
    Settings *settings;
    Info *in;
    Sub *sub;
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

    settings = o->settings_54;
    in = o->info_58;
    settings->period_00 = (float)(int)(settings->period_00 * 30.0f);
    o->scale_70 = 1.0f;
    in->w_04 = 0;
    o->b_76 = 0x32;
    o->b_77 = 0x32;
    settings->speed_08 = settings->speed_08 * 3.1415927410125732f / 180.0f * 0.03333333507180214f;
    if (!Resolve(&settings->link_04)) {
        return 0;
    }
    in->blade_00 = Spawn(o);
    if (in->blade_00 != 0) {
        in->blade_00->b_76 = 0x32;
        in->blade_00->b_77 = 0x32;
        if (in->blade_00 != 0) {
            func_137108(in->blade_00->pos, o, D_00276CE0);
            sub = &in->sub_08;
            func_013450(sub, o, 2, 0x10);
            p = sub->owner_04;
            Add3(a, in->sub_08.off0_08, p->pos);
            Add3(b, in->sub_08.off1_14, p->pos);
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
            o->state_45 = 0;
            in->w_2C = 0;
            in->w_30 = 0;
            return 1;
        }
    }
    return 0;
}
