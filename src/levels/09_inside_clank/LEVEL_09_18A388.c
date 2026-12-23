/* RAC5 role
 * Symbol: func_18A388
 * Name: NanoBotActivate
 * Kind: descriptive
 * Subsystem: World objects / Nano Bot
 * Confidence: high
 * Behavior: Checks the bot's mode and the resources of its setup block and
 *   returns 0 when one is missing; when a parent is given the bot is attached
 *   to it with a callback. Otherwise installs a handler, remembers the start
 *   position, reads a speed from the table of the current level, seeds the
 *   bot's constants and registers its two-point collision record with flags
 *   from the model and the object. Returns 1.
 * Evidence: The body is the activate method of NanoBot. The table D_00203A00
 *   is indexed by D_002043F0 and func_027298, func_0133E8 initializes the
 *   two-point record and func_0919C8 registers it in the entry of D_00216E78
 *   named by the record. The handlers func_18B488 and func_18B980 and the
 *   packed word D_001F2730 were not analyzed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x18A388; one complete USA placement
 */

/* LEVEL_09.REL:0x18A388 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xC];
    int a_0C;
    int b_10;
    int c_14;
    char pad_18[0x10];
    float f_28;
    char pad_2C[8];
} Rec;

typedef struct {
    char pad_00[4];
    Rec *recs_04;
    char pad_08[0x37];
    unsigned char sel_3F;
} Model;

typedef struct {
    char pad_00[0xDC];
    void (*callback_DC)(void *object);
} Handlers;

typedef struct Obj Obj;

typedef struct {
    unsigned short id_00;
    unsigned char kind_02;
    unsigned char entry_03;
    Obj *owner_04;
    Vec3 lo_08;
    Vec3 hi_14;
    unsigned char next_20;
    char pad_21;
    unsigned short flags_22;
} Segment;

typedef struct {
    char pad_00[0x2C];
    int w_2C;
    char pad_30[0x1C];
    char *parent_4C;
    int w_50;
    int w_54;
    Vec3 home_58;
    unsigned char b_64;
    unsigned char mode_65;
    unsigned char b_66;
    char pad_67;
    float speed_68;
} Setup;

struct Obj {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[4];
    Model *model_40;
    unsigned char idx_44;
    unsigned char mode_45;
    char pad_46[2];
    Handlers *handlers_48;
    char pad_4C[8];
    Setup *setup_54;
    Segment *segment_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0xE];
    unsigned char b_76;
    unsigned char b_77;
    unsigned int w_78;
};

typedef struct {
    char pad_00[0x68];
} Entry;

typedef struct {
    float speed_00;
    float f_04[3];
} Tuning;

extern int D_002043F0;
extern Tuning D_00203A00[][4];
extern Entry D_00216E78[];
extern unsigned int D_001F2730;
extern int D_0027F55C;

extern void func_163230(char *object, char *member, int value);
extern int func_027298(void);
extern void func_0133E8(Segment *seg, Obj *o, int mode, int val);
extern void func_0919C8(Entry *e, Segment *seg, Vec3 *a, Vec3 *b, unsigned int flags);
extern int func_02E790(unsigned char *object, void *owner);
extern void func_18B488(char *member);
extern void func_18B980(void *object);

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ Tuning *CurrentTuning(Tuning *table)
{
    int col = func_027298() * sizeof(Tuning);
    int row = (D_002043F0 - 1) * (4 * sizeof(Tuning));

    return (Tuning *)(col + row + (int)table);
}

static __inline__ void Register(Segment *seg)
{
    Vec3 a;
    Vec3 b;
    Obj *o = seg->owner_04;
    Rec *rec;
    unsigned int base;
    unsigned int alt;
    unsigned int fl;
    unsigned int next;

    Add(&a, &seg->lo_08, &o->pos_30);
    Add(&b, &seg->hi_14, &o->pos_30);
    base = o->flags_64 & 0x1420;
    rec = o->model_40->recs_04 + o->idx_44;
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
    fl |= seg->flags_22;
    next = seg->next_20;
    seg->entry_03 = next;
    func_0919C8(&D_00216E78[next], seg, &a, &b, fl);
}

int func_18A388(Obj *o)
{
    Setup *setup = o->setup_54;
    Segment *seg = o->segment_58;

    o->w_78 = (o->w_78 & 0xFFF0FFFF) | 0x10000;
    if (o->mode_45 > 2) {
        return 0;
    }
    if (setup->w_2C == 0) {
        return 0;
    }
    if (setup->parent_4C != 0) {
        func_163230(setup->parent_4C, (char *)o, (int)func_18B488);
    }
    if (setup->w_54 == 0) {
        return 0;
    }
    if (o->mode_45 == 2) {
        if (setup->w_50 == 0) {
            return 0;
        }
        setup->mode_65 = 1;
    } else {
        setup->mode_65 = 0;
    }
    o->handlers_48->callback_DC = func_18B980;
    Copy(&setup->home_58, &o->pos_30);
    setup->b_66 = 0;
    setup->b_64 = 0xFF;
    setup->speed_68 = CurrentTuning(D_00203A00[0])->speed_00;
    o->b_77 = 0x40;
    o->b_76 = 0x40;
    o->model_40->recs_04[o->idx_44].f_28 = 0.9f;
    func_0133E8(seg, o, 1, 0x1010);
    Register(seg);
    func_02E790((unsigned char *)setup, o);
    D_001F2730 = (D_001F2730 & 0xF800FFFF) | (D_0027F55C << 16);
    return 1;
}
