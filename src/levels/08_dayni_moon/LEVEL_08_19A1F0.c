/* RAC5 role
 * Symbol: func_19A1F0
 * Name: StartTetheredBeamEnemy
 * Kind: descriptive
 * Subsystem: Actors / Enemies
 * Confidence: medium
 * Behavior: Initializes an enemy whose beam box follows an owner object. It
 *   attaches the collision state, adds the owner's position to the two box
 *   corners, builds the category mask from the owner's flags and type record
 *   and registers the box in the chosen list. It then stores the handle
 *   returned by func_183368, loads a value from a table by difficulty and by
 *   func_0288B8, clears two counters and requests the next state.
 * Evidence: func_09D190 receives the entry of D_0027E978 selected by the
 *   state's list index, and the table D_00263A80 is addressed with 64 bytes
 *   per value of D_00264470 and 16 bytes per slot. That D_00264470 is a
 *   difficulty or progress level is only inferred, and the handle's exact use
 *   is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19A1F0; one complete USA placement
 */

/* LEVEL_08.REL:0x19A1F0 */
typedef struct Rec34 {
    char pad0[0xC];
    int fC;
    int f10;
    int f14;
    char pad18[0x1C];
} Rec34;

typedef struct Info {
    char pad0[4];
    Rec34 *recs;
    char pad8[0x37];
    unsigned char f3F;
} Info;

typedef struct Owner {
    char pad0[0x30];
    float pos[3];
    char pad3C[4];
    Info *info;
    unsigned char f44;
    char pad45[0x1F];
    unsigned int flags;
} Owner;

typedef struct State {
    unsigned short id;
    char pad2;
    unsigned char f3;
    Owner *owner;
    float a[3];
    float b[3];
    unsigned char f20;
    char pad21;
    unsigned short f22;
    char pad24[0x1C];
    float f40;
    unsigned short h44;
    unsigned char b46;
    unsigned char b47;
} State;

typedef struct Cfg {
    char pad0[0x2C];
    int w2C;
} Cfg;

typedef struct Obj {
    char pad00[0x45];
    unsigned char b45;
    char pad46[0xE];
    Cfg *cfg;
    State *state;
} Obj;

typedef struct Slot {
    char pad0[0x68];
} Slot;

extern Slot D_0027E978[];
extern char D_00263A80[];
extern int D_00264470;

extern void func_013450(State *st, Obj *o, int a, int b);
extern void func_09D190(Slot *s, State *st, float *a, float *b, unsigned int flags);
extern int func_183368(int a, Obj *o, Cfg *c, float f12, float f13);
extern int func_0288B8(void);
extern void func_199AB0(Obj *o, int a, int b);

static __inline__ void Vec3_Add(float *r, float *a, float *b)
{
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
    r[2] = a[2] + b[2];
}

void func_19A1F0(Obj *o)
{
    State *st;
    Cfg *cfg;
    Owner *p;
    Rec34 *rec;
    float a[3];
    float b[3];
    unsigned int base;
    unsigned int alt;
    unsigned int f;
    unsigned int style;
    unsigned int slot;
    char *table;
    int row;

    st = o->state;
    cfg = o->cfg;
    func_013450(st, o, 1, 0x10);
    p = st->owner;
    Vec3_Add(a, st->a, p->pos);
    Vec3_Add(b, st->b, p->pos);
    rec = p->info->recs + p->f44;
    base = p->flags & 0x1420;
    alt = base | 1;
    f = base | 0x81;
    if (rec->fC == 0)
        f = alt;
    if (rec->f10 != 0)
        f |= 0x100;
    if (rec->f14 != 0)
        f |= 0x200;
    if (p->info->f3F == 1)
        f |= 0x800;
    if ((p->flags >> 3) & 1)
        f |= 0x400;
    slot = st->f20;
    style = f | st->f22;
    st->f3 = slot;
    func_09D190(&D_0027E978[slot], st, a, b, style);
    st->b46 = func_183368(cfg->w2C, o, cfg, 0.6f, 0.6f);
    table = D_00263A80;
    row = func_0288B8() << 4;
    st->f40 = *(float *)&table[row + ((D_00264470 - 1) << 6)];
    st->h44 = 0;
    st->b47 = 0;
    func_199AB0(o, 0xFF, o->b45);
}
