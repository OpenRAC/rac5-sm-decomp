/* RAC5 role
 * Symbol: func_1C2B80
 * Name: UpdateReactionAndReindex
 * Kind: inferred
 * Subsystem: Actors / State
 * Confidence: medium
 * Behavior: Asks for the next reaction code of an object and passes any code
 *   except 6 to its state change function. For code 6 it moves the object
 *   along its link record, requests state change 7 when the move reports
 *   completion, rebuilds the two world-space bounds of the attached part from
 *   its target position and flags, and moves the part to the matching spatial
 *   index.
 * Evidence: func_1C3630 returns the code, func_030B38 performs the move with
 *   the table D_00229510, func_095858 removes the old handle from the index
 *   array D_0022F6F8 and func_095270 inserts the new bounds. The meaning of
 *   codes 6 and 7 and of the individual flag bits is still unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1C2B80; one complete USA placement
 */

/* LEVEL_01.REL:0x1C2B80 */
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
    char pad_00[0x10];
    unsigned short handle;
    char pad_12[6];
    float p18[3];
    float p24[3];
} Part;

typedef struct Colour {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} Colour;

typedef struct Owner {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x0E];
    char *link;
    Part *part;
} Owner;

struct Obj_1C3630;

extern char D_00229510[];
extern Colour D_002295C0;
extern Obj D_0022F6F8[];

extern int func_1C3630(struct Obj_1C3630 *obj);
extern int func_030B38(char *link, Owner *o, char *tbl, Colour c, int z);
extern void func_1C1E90(Owner *o, int state, int next);
extern void func_095858(Obj *o, unsigned int index);
extern void func_095270(Obj *entry, Sub *sub, float *a, float *b, unsigned int flags);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_095858(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

void func_1C2B80(Owner *o)
{
    Colour col;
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
    char *link;
    float *pa;

    k = func_1C3630((struct Obj_1C3630 *)o);
    if (k == 6) {
        link = o->link;
        part = o->part;
        col = D_002295C0;
        hit = func_030B38(link, o, D_00229510, col, 0);
        if (hit != 0) {
            func_1C1E90(o, o->state, 7);
        }
        pa = a;
        sub = (Sub *)((char *)part + 0x10);
        tgt = sub->target;
        Add3(a, part->p18, tgt->pos);
        Add3(b, part->p24, tgt->pos);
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
        Release(&D_0022F6F8[sub->b3], &part->handle);
        sub->b3 = kind;
        func_095270(&D_0022F6F8[kind], sub, pa, b, all);
    } else {
        func_1C1E90(o, o->state, k & 0xFF);
    }
}
