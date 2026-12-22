/* RAC5 role
 * Symbol: func_19EA00
 * Name: ShockSoldier01_Activate
 * Kind: inferred
 * Subsystem: Enemies / Shock Soldier
 * Confidence: high
 * Behavior: Activates the enemy: clears its private record, resolves its
 *   placement settings and stops when they are missing. It registers with the
 *   parent object with one of two notify callbacks, registers its two-point
 *   collision record unless the settings forbid it, relocates two linked data
 *   offsets, looks up a value by difficulty and column, and installs its
 *   damage-table handler, colour byte and path record.
 * Evidence: Installed as the activate callback of the class named
 *   ShockSoldier01. func_02E790, func_0133E8 and func_163230 are used as in
 *   the Nano Bot activation of the same module; D_002043F0 is the difficulty
 *   row and D_001F0894 the relocation base. What the byte settings at +0x46 to
 *   +0x48 are called is not known.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x19EA00; one complete USA placement
 */

/* LEVEL_09.REL:0x19EA00 */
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

typedef struct Obj Obj;

typedef struct {
    char pad_00[0xDC];
    void (*callback_DC)(Obj *);
} Handlers;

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
    char pad_24[8];
    float speed_2C;
    char pad_30[0x9C - 0x30];
    char path_9C[0xD];
    unsigned char b_A9;
    unsigned char b_AA;
    char pad_AB[2];
    unsigned char b_AD;
    unsigned char b_AE;
    char pad_AF[5];
} Segment;

typedef struct {
    char pad_00[0x29];
    unsigned char state_29;
    char pad_2A[6];
    char *parent_30;
    int w_34;
    char pad_38[4];
    int link_3C;
    int link_40;
    char pad_44[2];
    unsigned char b_46;
    unsigned char fixed_47;
    unsigned char linked_48;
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

extern int D_002043F0;
extern float D_00203A00[][4][4];
extern Entry D_00216E78[];
extern int D_001F0894;

extern void *memset(void *d, int c, unsigned int n);
extern void func_163230(char *object, char *member, int value);
extern int func_027298(void);
extern void func_0133E8(Segment *seg, Obj *o, int mode, int val);
extern void func_0919C8(Entry *e, Segment *seg, Vec3 *a, Vec3 *b, unsigned int flags);
extern int func_02E790(unsigned char *object, void *owner);
extern void func_1B6948(Obj *o, char *path);
extern void func_1A0140(Obj *o);
extern void func_1A0468(Obj *o);
extern void func_1A0700(Obj *o);

static __inline__ void Add(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ float CurrentTuning(int field)
{
    return D_00203A00[D_002043F0 - 1][func_027298()][field];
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

static __inline__ int Relocate(int *link)
{
    if (*link == 0) {
        return 0;
    }
    *link = D_001F0894 + *link;
    return 1;
}

int func_19EA00(Obj *o)
{
    Segment *seg = o->segment_58;
    Setup *setup = o->setup_54;

    o->w_78 = (o->w_78 & 0xFFF0FFFF) | 0x20000;
    memset(seg, 0, sizeof(Segment));
    if (o->mode_45 > 3) {
        return 0;
    }
    if (func_02E790((unsigned char *)setup, o) == 0) {
        return 0;
    }
    if (setup->w_34 == 0) {
        return 0;
    }
    func_0133E8(seg, o, 1, 0x1010);
    if (o->mode_45 == 2) {
        if (setup->parent_30 != 0) {
            func_163230(setup->parent_30, (char *)o, (int)func_1A0700);
        }
    } else {
        if (setup->parent_30 != 0) {
            func_163230(setup->parent_30, (char *)o, (int)func_1A0140);
        }
    }
    if (setup->fixed_47 == 0) {
        Register(seg);
    }
    if (setup->linked_48 != 0) {
        if (Relocate(&setup->link_3C) == 0) {
            return 0;
        }
        if (Relocate(&setup->link_40) == 0) {
            return 0;
        }
    }
    o->b_77 = 0x28;
    seg->speed_2C = CurrentTuning(1);
    o->model_40->recs_04[o->idx_44].f_28 = 0.6f;
    seg->b_AD = 0;
    seg->b_A9 = 0;
    o->handlers_48->callback_DC = func_1A0468;
    if (setup->b_46 != 0) {
        setup->state_29 = 3;
    }
    seg->b_AE = 0;
    seg->b_AA = 0xFF;
    func_1B6948(o, seg->path_9C);
    return 1;
}
