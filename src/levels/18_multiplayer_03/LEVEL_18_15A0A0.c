/* RAC5 role
 * Symbol: func_15A0A0
 * Name: UpdateAttachPoint
 * Kind: inferred
 * Subsystem: Multiplayer / Attachment
 * Confidence: medium
 * Behavior: Per-frame update of an object that a player can be attached to.
 *   In state 0, once its timer has reached 0.5, it looks at the first two
 *   players, records each one that func_159F78 accepts and attaches it when an
 *   input bit is set. In state 1 it drives the attached player, may start a
 *   use action, and registers its collision box again in the near or far pool,
 *   or releases it. Both states end with two timed updates that receive the
 *   frame time.
 * Evidence: func_111AA0 returns a player by index, func_15B670 attaches one
 *   to the object and func_0857A0 and func_085D88 register and release a
 *   collision entry in D_001DE778. The kind of object and the original name
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x15A0A0; one complete USA placement
 */

/* LEVEL_18.REL:0x15A0A0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 lo;
    Vec4 hi;
} Box;

typedef struct {
    int kind;
    int b;
    int c;
} Record;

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

typedef struct {
    char pad_00[0x2C];
    int kind_2C;
} Sub;

struct Obj {
    char pad_00[0xC0];
    Sub sub_C0;
};

typedef struct {
    char pad_00[0x68];
} Entry;

typedef struct {
    unsigned short handle;
    unsigned char pad_02;
    unsigned char sel;
    void *arg;
} Slot;

typedef struct {
    struct Obj *t_00;
    char pad_04[0x15C];
    Slot slot_160;
    char pad_168[0xC];
    float timer_174;
    char pad_178[0x78];
    unsigned int flags_1F0;
    struct Obj *list_1F4[2];
    unsigned char count_1FC;
} Ctrl;

typedef struct {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char state_45;
    char pad_46[0x12];
    Ctrl *ctl_58;
    char pad_5C[8];
    unsigned int flags_64;
} Owner;

extern Entry D_001DE778[];

extern struct Obj *func_111AA0(int i);
extern int func_159F78(Owner *a, struct Obj *s);
extern void func_036608(struct Obj *o);
extern int func_078E48(int v);
extern void func_078CA8(unsigned int value);
extern int func_15BA28(Owner *a0);
extern void func_15B670(Owner *a, struct Obj *p);
extern Record *func_0181B8(Record *dst);
extern void func_15BAB0(Owner *o, Sub *s, float dt);
extern void func_15C1D8(void);
extern int func_073F50(Vec4 *a, Vec4 *b, void *c);
extern void func_085D88(Entry *e, unsigned int index);
extern void func_0857A0(Entry *e, unsigned short *h, Vec4 *a, Vec4 *b, unsigned int fl);
extern void func_15A3B8(Owner *o, float dt);
extern void func_15B3C8(Owner *o, float dt);

static __inline__ int IsFar(Box *box)
{
    float dx = box->hi.x - box->lo.x;
    float dz = box->hi.z - box->lo.z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Release(Entry *pool, unsigned short *handle)
{
    if (*handle != 0xFFFF) {
        func_085D88(pool, *handle);
        *handle = 0xFFFF;
    }
}

static __inline__ unsigned int CollisionFlags(Owner *o)
{
    unsigned int flags = o->flags_64;
    Cfg *cfg = o->cfg_40;
    unsigned int base = flags & 0x1420;
    Rec *rec = cfg->recs_04 + o->idx_44;
    unsigned int alt = base | 1;
    unsigned int f = base | 0x81;

    if (rec->a_0C == 0) {
        f = alt;
    }
    if (rec->b_10 != 0) {
        f |= 0x100;
    }
    if (rec->c_14 != 0) {
        f |= 0x200;
    }
    if (cfg->sel_3F == 1) {
        f |= 0x800;
    }
    if ((flags >> 3) & 1) {
        f |= 0x400;
    }
    return f;
}

static __inline__ void Refresh(Owner *o, Slot *q)
{
    Box box;
    unsigned int fl = CollisionFlags(o) | 0x1000;

    if (func_073F50(&box.lo, &box.hi, q->arg)) {
        int far = IsFar(&box);
        Box *b = &box;

        Release(&D_001DE778[q->sel], &q->handle);
        q->sel = far;
        func_0857A0(&D_001DE778[far], &q->handle, &b->lo, &b->hi, fl);
    } else {
        Release(&D_001DE778[q->sel], &q->handle);
    }
}

void func_15A0A0(Owner *o, float dt)
{
    Ctrl *m = o->ctl_58;
    Record r;
    unsigned int i;

    if (o->state_45 == 0) {
        if (0.5f <= m->timer_174) {
            i = 0;
            do {
                struct Obj *p = func_111AA0(i);

                if (p != 0 && func_159F78(o, p) != 0) {
                    m->list_1F4[m->count_1FC++] = p;
                    m->flags_1F0 |= 1;
                    func_036608(p);
                    if ((func_078E48(2) & 0x1000) != 0) {
                        func_15B670(o, p);
                        break;
                    }
                }
                i++;
            } while (i < 2);
        }
    } else if (o->state_45 == 1) {
        struct Obj *t = m->t_00;
        Sub *sub = &t->sub_C0;

        func_036608(t);
        func_078CA8(0x10);
        if (func_15BA28(o) == 0) {
            if (0.5f <= m->timer_174 && sub->kind_2C == 0x10) {
                func_0181B8(&r);
                if (r.kind == 4) {
                    func_15BAB0(o, sub, dt);
                }
            }
            ((void (*)(Owner *o))func_15C1D8)(o);
            Refresh(o, &m->slot_160);
        }
    }
    func_15A3B8(o, dt);
    func_15B3C8(o, dt);
}
