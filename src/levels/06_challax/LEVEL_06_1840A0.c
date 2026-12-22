/* RAC5 role
 * Symbol: func_1840A0
 * Name: ActivateMedicBot
 * Kind: descriptive
 * Subsystem: Actors / Medic bot
 * Confidence: high
 * Behavior: Runs when a medic bot is activated. It clears the 0xDC-byte
 *   state, turns stored level offsets of the bot's data into addresses,
 *   registers the bot with its linked owner or claims a slot in a second
 *   linked table, installs two model hooks and reads a tuning value for the
 *   current progress. It returns 1, or 0 when the bot kind is above 4 or a
 *   required reference is missing.
 * Evidence: The class table names this slot MedicBot::activate; func_15EB70
 *   and func_15BD78 are the registration routines and func_02DCB0 rebases the
 *   sub-record. The meaning of the tuning value from D_00208C80 is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1840A0; one complete USA placement
 */

/* LEVEL_06.REL:0x1840A0 */
struct Obj;

typedef struct {
    char pad_00[4];
    struct Rec *recs_04;
} Cfg;

typedef struct Rec {
    char pad_00[0x28];
    float f_28;
    char pad_2C[8];
} Rec;

typedef struct {
    char pad_00[0x58];
    struct Sub *sub_58;
} Peer;

typedef struct Sub {
    char pad_00[0x60];
    unsigned char kind_60;
} Sub;

typedef struct {
    char pad_00[0xDC];
    void (*h_DC)(struct Obj *);
    void (*h_E0)(struct Obj *);
} Hooks;

typedef struct {
    char pad_00[0x2C];
    int w_2C;
    int w_30;
    int w_34;
    int w_38;
    int w_3C;
    int w_40;
    int w_44;
    int w_48;
    int w_4C;
} Holder;

typedef struct {
    int w_00;
    char pad_04[0xA];
    unsigned char mode_0E;
    char pad_0F;
    void *owner_10;
    int w_14;
    char pad_18[0x78];
    float gauge_90;
    char pad_94[0x42];
    unsigned char b_D6;
    char pad_D7;
    unsigned char b_D8;
} State;

typedef struct Obj {
    char pad_00[0x40];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char kind_45;
    char pad_46[2];
    Hooks *hooks_48;
    char pad_4C[8];
    Holder *holder_54;
    State *state_58;
    char pad_5C[8];
    unsigned int flags_64;
    char pad_68[0x10];
    unsigned int mask_78;
    char pad_7C;
} Obj;

extern char *D_001F5994;
typedef struct {
    float f_00;
    float f_04;
    float f_08;
    float f_0C;
} Tune;

extern Tune D_00208C80[][4];

extern int D_00209670;
extern void func_1864F0(Obj *o);
extern void func_186740(Obj *o);

extern void *memset(void *p, int c, unsigned int n);
extern int func_02DCB0(Holder *h);
extern void func_15EB70(Peer *p, Obj *o, void (*cb)(Obj *));
extern void func_187A78(Obj *o);
extern int func_15BD78(int a, Obj *o, Holder *h, float x, float y);
extern int func_026840(void);
extern void func_186948(Obj *o);

static __inline__ int Relocate(int *slot)
{
    int v;

    v = *slot;
    if (v == 0) {
        return 0;
    }
    *slot = (int)D_001F5994 + v;
    return 1;
}

static __inline__ int Resolve(int *slot)
{
    int v;
    char *p;

    v = *slot;
    if (v == 0) {
        return 0;
    }
    p = D_001F5994 + v;
    if (*(int *)(p + 0x40) == 0) {
        *slot = 0;
        return 0;
    }
    *slot = (int)p;
    return 1;
}

static __inline__ void BindPeer(Obj *o, int *slot, void (*cb)(Obj *))
{
    Peer *p;

    if (Resolve(slot)) {
        p = (Peer *)*slot;
        if (p->sub_58->kind_60 < 12) {
            func_15EB70(p, o, cb);
        }
    } else if (cb != 0) {
        cb(o);
    }
    o->flags_64 = o->flags_64 | 0x30;
}

int func_1840A0(Obj *o)
{
    State *st;
    Holder *h;
    char *tune;
    int offset;

    st = o->state_58;
    h = o->holder_54;
    o->mask_78 = (o->mask_78 & 0xFFF0FFFF) | 0x20000;
    memset(st, 0, 0xDC);
    if (o->kind_45 >= 5) {
        return 0;
    }
    if (!Relocate(&h->w_30)) {
        return 0;
    }
    ((int (*)(Holder *h, Obj *o))func_02DCB0)(h, o);
    if (h->w_48 != 0) {
        BindPeer(o, &h->w_48, func_187A78);
    }
    if (!Resolve(&h->w_2C)) {
        return 0;
    }
    if (h->w_48 == 0) {
        st->b_D6 = func_15BD78(h->w_2C, o, h, 0.75f, 1.0f);
    }
    Resolve(&h->w_44);
    Relocate(&h->w_3C);
    Relocate(&h->w_4C);
    st->b_D8 = 0;
    tune = (char *)D_00208C80;
    offset = func_026840() * sizeof(Tune) + 4;
    offset += (D_00209670 - 1) * sizeof(D_00208C80[0]);
    st->gauge_90 = *(float *)(tune + offset);
    o->hooks_48->h_E0 = func_1864F0;
    o->hooks_48->h_DC = func_186740;
    o->cfg_40->recs_04[o->idx_44].f_28 = 1.0f;
    *((unsigned char *)o + 0x77) = 0x40;
    *((unsigned char *)o + 0x76) = 0x40;
    func_186948(o);
    st->owner_10 = o;
    st->mode_0E = 2;
    st->w_14 = 0;
    st->w_00 = 0;
    return 1;
}
