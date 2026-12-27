/* RAC5 role
 * Symbol: func_1CA0A0
 * Name: SpawnRingEffect
 * Kind: descriptive
 * Subsystem: Effects / Object pool
 * Confidence: medium
 * Behavior: Finds the class record with tag 0x69657FF4 in the global record
 *   table, creates an object from it and attaches the configured effect when a
 *   configuration exists. It then sets flag 0x400000 on the object, copies the
 *   owner's position to it lowered by 27 units, sets the caller's timer to
 *   162, stores the object in the current slot of a ten-entry ring and
 *   advances the ring index.
 * Evidence: The table walk at D_0020F9F0 and the creation call func_07CB88
 *   are the same as in the other spawn helpers of this level; func_081000
 *   receives the four parameters at 0x14-0x20 of D_003A1E90. When no record
 *   matches, the object pointer is null and still written through. The
 *   gameplay role of the object is not known.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x1CB570
 */

/* LEVEL_10.REL:0x1CB570 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Rec1CA0A0 {
    char pad_00[0x24];
    unsigned int tag;
    char pad_28[0x1C];
} Rec1CA0A0;

typedef struct Table1CA0A0 {
    char pad_00[0x34];
    Rec1CA0A0 *p_34;
    unsigned int w_38;
} Table1CA0A0;

typedef struct Cfg1CA0A0 {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Cfg1CA0A0;

typedef struct Fx1CA0A0 {
    char pad_00[0x30];
    float v_30[3];
    char pad_3C[0x0A];
    unsigned char b_46;
    char pad_47[0x64 - 0x47];
    unsigned int w_64;
} Fx1CA0A0;

typedef struct Ring1CA0A0 {
    Fx1CA0A0 *p_00[10];
    int slot_28[10];
    char pad_50[4];
    int w_54;
} Ring1CA0A0;

typedef struct Inner1CA0A0 {
    char pad_00[4];
    float *p_04;
} Inner1CA0A0;

typedef struct Owner1CA0A0 {
    Inner1CA0A0 *p_00;
} Owner1CA0A0;

typedef struct Obj1CA0A0 {
    char pad_00[0x54];
    Owner1CA0A0 *p_54;
    Ring1CA0A0 *p_58;
    char pad_5C[0x14];
    float f_70;
} Obj1CA0A0;

extern Table1CA0A0 *D_0020F9F0;
extern Cfg1CA0A0 *D_003A1E90;
extern char D_00220D40[];

Fx1CA0A0 *func_07CB88(Rec1CA0A0 *r, unsigned int a, char *b, int c);
void func_081000(Fx1CA0A0 *fx, Cfg1CA0A0 *cfg, int *slot, int a, int b, int c, int d, int e, float x, float y, float z, float w);

static inline Rec1CA0A0 *FindRec(Table1CA0A0 *t, unsigned int tag)
{
    unsigned int i;

    for (i = 0; i < t->w_38; i++) {
        if (t->p_34[i].tag == tag) {
            return &t->p_34[i];
        }
    }
    return 0;
}

static inline void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void func_1CA0A0(Obj1CA0A0 *o)
{
    Owner1CA0A0 *owner;
    Ring1CA0A0 *ring;
    Fx1CA0A0 *fx;
    Rec1CA0A0 *rec;
    Cfg1CA0A0 *cfg;
    Table1CA0A0 *tbl;
    unsigned int tag;
    char *name;
    int *slot;

    owner = o->p_54;
    ring = o->p_58;
    tag = 0x69657FF4;
    name = D_00220D40;
    tbl = D_0020F9F0;
    rec = FindRec(tbl, tag);
    if (rec == 0) {
        fx = 0;
    } else {
        fx = func_07CB88(rec, 0x33405874, name, 1);
    }
    slot = (int *)(ring->w_54 * 4 + (int)ring);
    slot += 10;
    cfg = D_003A1E90;
    if (cfg != 0) {
        func_081000(fx, cfg, slot, 0, 0, 0, 0, 1, cfg->f_14, cfg->f_18, cfg->f_1C, cfg->f_20);
    }
    fx->w_64 |= 0x400000;
    fx->b_46 = 0;
    Copy3(fx->v_30, owner->p_00->p_04);
    fx->v_30[2] = fx->v_30[2] - 27.0f;
    o->f_70 = (162.0f / STEP);
    ring->p_00[ring->w_54] = fx;
    ring->w_54 = (ring->w_54 + 1) % 10;
}
