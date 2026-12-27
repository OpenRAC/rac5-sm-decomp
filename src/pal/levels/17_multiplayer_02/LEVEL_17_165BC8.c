/* RAC5 role
 * Symbol: func_165BC8
 * Name: MoveRazorbackSpike
 * Kind: descriptive
 * Subsystem: Level objects / Projectiles
 * Confidence: high
 * Behavior: Moves the spike and sweeps between the old and new positions. On a clear
 *   path, subtracts 0.6 from its timer and refreshes collision bounds.
 * Evidence: RazorbackSpikeUpdate calls this step. A hit from SweepProjectileMove skips
 *   the timer and the grid update.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x166F98
 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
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
} Cfg;

typedef struct Node Node;

struct Node {
    Node *next_00;
    char pad_04[0xB];
    unsigned char far_0F;
    void *link_10;
    Node *prev_14;
};

typedef struct {
    float v_00[3];
    float pad_0C;
    float t_10;
} Step;

typedef struct {
    char pad_00[0x10];
    float vel_10[3];
    char pad_1C[0x14];
    float pos_30[4];
    Cfg *cfg_40;
    unsigned char idx_44;
    unsigned char state_45;
    unsigned char kind_46;
    char pad_47[0xD];
    Step *step_54;
    Node *node_58;
    char pad_5C[8];
    unsigned int flags_64;
} Obj;

typedef struct {
    char pad_00[0x68];
} Entry;

extern Entry D_001CF6F8[];
extern int func_166510(Obj *o, Vec4 *a, Vec4 *b);
extern int func_074FD0(Vec4 *a, Vec4 *b, void *link);
extern void func_086B98(Entry *e, Node *n, Vec4 *a, Vec4 *b, unsigned int fl);

static __inline__ int isFar(Vec4 *a, Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ void Add3(float *d, float *a)
{
    d[0] = d[0] + a[0];
    d[1] = d[1] + a[1];
    d[2] = d[2] + a[2];
}

static __inline__ void Seg(float *a, float *b, float *pos, float *vel)
{
    a[0] = a[0] + vel[0] * 0.1f;
    a[1] = a[1] + vel[1] * 0.1f;
    a[2] = a[2] + vel[2] * 0.1f;
    b[0] = pos[0] + vel[0] * 0.1f;
    b[1] = pos[1] + vel[1] * 0.1f;
    b[2] = pos[2] + vel[2] * 0.1f;
}

static __inline__ void Unlink(Node *n)
{
    Node *p;

    p = n->prev_14;
    if (p != 0) {
        p->next_00 = n->next_00;
        if (n->next_00 == 0) {
            n->prev_14 = 0;
        } else {
            n->next_00->prev_14 = n->prev_14;
            n->prev_14 = 0;
        }
    }
}

void func_165BC8(Obj *o)
{
    Vec4 p0;
    Vec4 p1;
    Vec4 q0;
    Vec4 q1;
    Vec4 *u0;
    Entry *e;
    int k;
    Step *st;
    Node *n;
    Rec *rec;
    unsigned int fl;
    int idx;
    int bit;

    st = o->step_54;
    n = o->node_58;
    Copy4(&p0.x, o->pos_30);
    Add3(o->pos_30, st->v_00);
    Seg(&p0.x, &p1.x, o->pos_30, o->vel_10);
    if (func_166510(o, &p0, &p1) != 0) {
        return;
    }
    st->t_10 = st->t_10 - (0.5f * STEP);
    if (st->t_10 <= 0.0f) {
        if (o->kind_46 == 1) {
            o->state_45 = 2;
            o->flags_64 |= 0x400;
        } else {
            o->state_45 = 1;
        }
    }
    rec = &o->cfg_40->recs_04[o->idx_44];
    fl = (o->flags_64 & 0x1420) | 1;
    if (rec->a_0C != 0) {
        fl |= 0x80;
    }
    if (rec->b_10 != 0) {
        fl |= 0x100;
    }
    if (rec->c_14 != 0) {
        fl |= 0x200;
    }
    if (o->cfg_40->sel_3F == 1) {
        fl |= 0x800;
    }
    bit = (o->flags_64 >> 3) & 1;
    if (bit != 0) {
        fl |= 0x400;
    }
    if (func_074FD0(&q0, &q1, n->link_10)) {
        k = isFar(&q0, &q1);
        u0 = &q0;
        idx = k;
        Unlink(n);
        n->far_0F = k;
        func_086B98(&D_001CF6F8[idx], n, u0, &q1, fl);
    } else {
        Unlink(n);
    }
}
