/* RAC5 role
 * Symbol: func_16FC48
 * Name: ChooseStateAndMoveProxy
 * Kind: descriptive
 * Subsystem: Actors / State selection
 * Confidence: medium
 * Behavior: Per-frame state choice of an actor. When func_170488 fails the
 *   actor enters state 3; when func_16ECE0 proposes a state other than 8 or 11
 *   that state is entered if func_070188 allows it. For 8 and 11 the movement
 *   helper func_02E758 runs, the collision proxy is removed and registered
 *   again with bounds moved to the target position and flags rebuilt from the
 *   target record, then the actor enters the proposed state when the helper
 *   reported success, or state 13.
 * Evidence: The proxy steps use the same func_086E80 and func_086898 calls
 *   on the pool table D_001CF6F8 as the accepted sibling states in this
 *   module. The names of the states and the purpose of the table D_001C9FE8
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16FC48; one complete USA placement
 */

/* LEVEL_17.REL:0x16FC48 */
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

extern float D_001C9FE8[];
extern Obj D_001CF6F8[];

extern int func_170488(Owner *o);
extern int func_16ECE0(Owner *o);
extern int func_02E758(float f, char *link, Owner *o, float *tbl);
extern void func_086E80(Obj *o, unsigned int index);
extern void func_086898(Obj *entry, Sub *sub, float *a, float *b, unsigned int flags);
extern int func_070188(Owner *o, int z);
extern void func_16E838(Owner *o, int state, int next);

static __inline__ void Release(Obj *pool, unsigned short *h)
{
    if (*h != 0xFFFF) {
        func_086E80(pool, *h);
        *h = 0xFFFF;
    }
}

static __inline__ void Add3(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

static __inline__ void SetState(Owner *o, unsigned char next)
{
    func_16E838(o, o->state, next);
}

void func_16FC48(Owner *self)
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

    part = self->part;
    if (func_170488(self) == 0) {
        SetState(self, 3);
    } else {
        k = func_16ECE0(self);
        if (k == 0xB || k == 8) {
            hit = func_02E758(0.9f, self->link, self, D_001C9FE8);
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
            Release(&D_001CF6F8[sub->b3], &part->handle);
            sub->b3 = kind;
            func_086898(&D_001CF6F8[kind], sub, a, b, all);
            if (func_070188(self, 0) != 0) {
                if (hit != 0) {
                    SetState(self, k == 0xB ? 0xB : 8);
                } else {
                    SetState(self, 0xD);
                }
            }
        } else if (func_070188(self, 0) != 0) {
            SetState(self, k);
        }
    }
}
