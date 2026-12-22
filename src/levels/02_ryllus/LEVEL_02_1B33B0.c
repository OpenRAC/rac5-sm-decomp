/* RAC5 role
 * Symbol: func_1B33B0
 * Name: ActivatePygmy
 * Kind: descriptive
 * Subsystem: Enemies / Pygmy
 * Confidence: medium
 * Behavior: Activates a Pygmy when its link record allows it: the record
 *   must be enabled, the initial check must succeed, and a position test must
 *   pass, otherwise it returns 0. It then writes two flag words, sets a 0.3
 *   value in the current type record, attaches the object to its linked entry
 *   or runs the fallback callback, reads a per-mode value from a table into
 *   the state, starts the follow-up step and returns 1.
 * Evidence: The class callback table names this body as Pygmy::activate.
 *   func_183A70 appends the object to a linked entry that still has room for
 *   it, and D_0022F770 with func_028A78 select the table value. The purpose of
 *   that value is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B33B0; one complete USA placement
 */

/* LEVEL_02.REL:0x1B33B0 */
typedef struct {
    char pad0[0x28];
    float f28;
    char pad2C[0x34 - 0x2C];
} Rec;

typedef struct {
    char pad0[4];
    Rec *recs;
} Type;

typedef struct {
    char pad0[0x58];
    char *w58;
} Link;

typedef struct {
    char pad0[0x2C];
    int w2C;
    int w30;
    int w34;
    int w38;
} Info;

typedef struct {
    char pad0[0x44];
    float f44;
    char pad48[0x54 - 0x48];
    unsigned char b54;
} State;

typedef struct Obj Obj;
struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad3C[4];
    Type *type;
    unsigned char idx;
    unsigned char b45;
    char pad46[0x54 - 0x46];
    Info *info;
    State *st;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[0x78 - 0x68];
    unsigned int w78;
};

extern char *D_0021BD54;
extern char D_0022ED80[];
extern int D_0022F770;

extern int func_030188(unsigned char *object, void *owner);
extern int func_014AA0(int a0, int a1, int a2, float f);
extern void func_0133D0(void *o, void *s, int mode, int val);
extern void func_1B3DB8(Obj *o);
extern void func_183A70(char *object, char *member, int value);
extern int func_028A78(void);
extern void func_1B3F68(Obj *o, int a, int b);

static __inline__ int Resolve(int *h)
{
    char *q;

    if (*h == 0) {
        return 0;
    }
    q = D_0021BD54 + *h;
    if (*(int *)(q + 0x40) == 0) {
        *h = 0;
        return 0;
    }
    *h = (int)q;
    return 1;
}

static __inline__ void Attach(int *h, Obj *o, void (*cb)(Obj *))
{
    if (Resolve(h)) {
        if (((unsigned char)((Link *)*h)->w58[0x60]) < 0xC) {
            func_183A70((char *)*h, (char *)o, (int)cb);
        }
    } else if (cb != 0) {
        cb(o);
    }
}

int func_1B33B0(Obj *o)
{
    State *st;
    Info *info;
    char *tbl;
    int idx;
    int off;
    int set;

    st = o->st;
    info = o->info;
    st->b54 = 0xFF;
    if (info->w2C == 0) {
        return 0;
    }
    if (func_030188((unsigned char *)info, o) != 1) {
        return 0;
    }
    if (info->w30 == 0) {
        return 0;
    }
    if (info->w34 == 0 && o->b45 == 1) {
        return 0;
    }
    if (func_014AA0((int)o->pos, 0, 1, 2.0f) == 0) {
        return 0;
    }
    if (o->b45 >= 2) {
        return 0;
    }
    o->w78 = (o->w78 & 0xFFF0FFFF) | 0x20000;
    o->flags |= 0x1000;
    o->type->recs[o->idx].f28 = 0.3f;
    func_0133D0((char *)st + 0x1C, o, 1, 0x10);
    Attach(&info->w38, o, func_1B3DB8);
    tbl = D_0022ED80;
    idx = func_028A78();
    off = idx * 16;
    set = (D_0022F770 - 1) * 0x40;
    st->f44 = *(float *)(off + set + (int)tbl);
    func_1B3F68(o, 0xFF, o->b45);
    return 1;
}
