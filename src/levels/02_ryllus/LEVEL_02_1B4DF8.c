/* RAC5 role
 * Symbol: func_1B4DF8
 * Name: UpdateGuardedMoveState
 * Kind: inferred
 * Subsystem: Object behavior / State update
 * Confidence: medium
 * Behavior: Asks func_1B4470 for the next behavior state. For states 8 and
 *   11 it advances the movement, rebuilds the two world points of the tracked
 *   sweep from the target position, recomputes its flags and registers it
 *   again, releasing the old handle first. When func_0833A0 reports the
 *   current step finished it switches to state 11 or 8 while the movement was
 *   successful and to state 13 otherwise. For any other choice it switches to
 *   that state directly once the step is finished.
 * Evidence: func_031758 performs the movement and returns whether it
 *   succeeded, func_09BF28 releases a handle and func_09B940 registers a sweep
 *   in the pools at D_00246BF8, and func_1B3F68 receives the old and new
 *   states. The names of the states are not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B4DF8; one complete USA placement
 */

/* LEVEL_02.REL:0x1B4DF8 */
typedef struct {
    float v[2];
    unsigned short pad8;
    unsigned short fA;
    unsigned short *next;
} Node;

typedef struct {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    unsigned short f6;
} Entry;

typedef struct {
    char pad60[0x60];
    Entry *entries;
    Node *nodes;
} Obj;

typedef struct Rec {
    char pad_00[0x0C];
    int a;
    int b;
    int c;
    char pad_18[0x1C];
} Rec;

typedef struct Desc {
    char pad_00[4];
    Rec *recs;
    char pad_08[0x37];
    unsigned char big;
} Desc;

typedef struct Target {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[4];
    Desc *desc;
    unsigned char idx;
    char pad_45[0x1F];
    unsigned int flags;
} Target;

typedef struct Sub {
    char pad_00[3];
    unsigned char b3;
    Target *target;
    char pad_08[0x18];
    unsigned char kind;
    char pad_21;
    unsigned short extra;
} Sub;

typedef struct Part {
    char pad_00[0x1C];
    unsigned short handle;
    char pad_1E[6];
    float p24[3];
    float p30[3];
} Part;

typedef struct Owner {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x0E];
    char *link;
    Part *part;
} Owner;

extern float D_0023D5D0[];
extern Obj D_00246BF8[];

extern int func_1B4470(char *a0);
extern int func_031758(float f, char *link, Owner *o, float *tbl);
extern void func_09BF28(Obj *o, unsigned int index);
extern void func_09B940(Obj *entry, Sub *sub, float *a, float *b, unsigned int flags);
extern int func_0833A0(char *o, int z);
extern void func_1B3F68(Owner *o, unsigned char state, unsigned char next);

static __inline__ unsigned char NextState(int k)
{
    if (k == 0xB)
        return 0xB;
    return 8;
}

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_09BF28(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

void func_1B4DF8(Owner *self)
{
    Part *part;
    Sub *sub;
    Target *tgt;
    Desc *desc;
    Rec *rec;
    float a[3];
    float b[3];
    unsigned int f;
    unsigned int base;
    unsigned int flags;
    unsigned int kind;
    unsigned int alt;
    unsigned int all;
    int k;
    int hit;
    int next;

    k = func_1B4470((char *)self);
    part = self->part;
    if (k == 0xB || k == 8) {
        hit = func_031758(0.9f, self->link, self, D_0023D5D0);
        sub = (Sub *)((char *)part + 0x1C);
        tgt = sub->target;
        Add3(a, part->p24, tgt->pos);
        Add3(b, part->p30, tgt->pos);
        desc = tgt->desc;
        rec = desc->recs + tgt->idx;
        f = tgt->flags;
        kind = sub->kind;
        base = f & 0x1420;
        alt = base | 1;
        flags = base | 0x81;
        if (rec->a == 0) {
            flags = alt;
        }
        if (rec->b != 0) {
            flags |= 0x100;
        }
        if (rec->c != 0) {
            flags |= 0x200;
        }
        if (desc->big == 1) {
            flags |= 0x800;
        }
        if ((f >> 3) & 1) {
            flags |= 0x400;
        }
        all = flags | sub->extra;
        Release(&D_00246BF8[sub->b3], &part->handle);
        sub->b3 = kind;
        func_09B940(&D_00246BF8[kind], sub, a, b, all);
        if (func_0833A0((char *)self, 0) != 0) {
            if (hit != 0) {
                next = NextState(k);
                func_1B3F68(self, self->state, next);
            } else {
                func_1B3F68(self, self->state, 0xD);
            }
        }
    } else {
        if (func_0833A0((char *)self, 0) != 0) {
            func_1B3F68(self, self->state, k);
        }
    }
}
