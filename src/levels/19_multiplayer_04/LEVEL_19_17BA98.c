/* RAC5 role
 * Symbol: func_17BA98
 * Name: CollectPackedChannels
 * Kind: inferred
 * Subsystem: Multiplayer / Pickup
 * Confidence: medium
 * Behavior: For each channel from 2 to 15 set in the object's mask, enables
 *   the channel for the context and raises two values of its cell to the
 *   larger of the stored and supplied values. It registers each of three slots
 *   that is set in the cell or in the object's packed bits. Channel 2 may also
 *   spawn and attach a linked object. At the end it plays an optional sound,
 *   links the context to the object and changes the object's state fields.
 * Evidence: func_021D08 returns the cell for a channel and column and
 *   func_021D50 returns a related record. The packed word and slot bits use
 *   the same layout that the accepted function at 0x17E878 fills when it
 *   creates the object. func_073660 starts a positional sound. Calling the
 *   channels weapons is not proven.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x17BA98; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x17BA98 */
typedef struct Cell {
    char pad0[0x3C];
    unsigned int f3C;
    unsigned int f40;
    char pad44[4];
    unsigned char slots[3];
} Cell;

typedef struct Eff {
    char pad0[0x14];
    float v[4];
} Eff;

struct Spawn {
    char pad0[0x58];
    struct Owner **slot;
};

struct Owner {
    char pad0[0xF8];
    int f_F8;
    char padFC[0x4A8];
    int f_5A4;
    char pad5A8[0x3F8];
    int f_9A0;
};

typedef struct Inner {
    struct Owner *owner;
    char pad4[0x18];
    unsigned int mask;
    unsigned int packed;
    unsigned int bits[2];
} Inner;

struct Obj {
    char pad0[0x45];
    unsigned char f45;
    char pad46[0x12];
    Inner *inner;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    int f70;
};

extern Eff *D_001BF5F0;

extern Cell *func_021D08(unsigned int row, int column);
extern int func_021D50(unsigned int a0, int a1);
extern int func_022708(unsigned int row, int a, int column, int b);
extern unsigned int func_022220(unsigned int owner, int slot);
extern int func_022070(int first, int second, int third);
extern int func_12C800(char *object);
extern struct Spawn *func_12E008(int unused, struct Owner *owner);
extern void func_12C7D0(char *object, int value);
extern void func_0210A8(char *record, int wanted);
extern void func_073660(struct Obj *o, Eff *e, int e1, int e2, int e3, int e4, int e5, int e6, float a, float b, float c, float d);
extern void func_113630(struct Owner *owner);

static __inline__ unsigned int *MaxP(unsigned int *a, unsigned int *b)
{
    return (*a < *b) ? b : a;
}

static __inline__ int Has(unsigned int v, unsigned int m)
{
    return (v & m) != 0;
}

void func_17BA98(struct Obj *o, struct Owner *ctx)
{
    Inner *in;
    Cell *cell;
    Cell *other;
    struct Spawn *sp;
    unsigned int ch;
    unsigned int j;
    unsigned int v1;
    unsigned int v2;
    unsigned int bit;
    Eff *e;

    in = o->inner;
    for (ch = 2; ch < 16; ch++) {
        bit = 1 << ch;
        if ((in->mask & bit) != 0) {
            cell = func_021D08(ch, ctx->f_F8);
            other = (Cell *)func_021D50(ch, ctx->f_F8);
            func_022708(ch, 1, ctx->f_F8, 1);
            v1 = (in->packed << ((15 - ch) * 2)) >> 30;
            cell->f3C = *MaxP(&cell->f3C, &v1);
            v2 = other->f3C;
            cell->f40 = *MaxP(&cell->f40, &v2);
            for (j = 0; j < 3; j++) {
                unsigned int bitn = ch * 3 + j;
                unsigned int w = bitn >= 32;
                bitn &= 31;
                if (cell->slots[j] != 0 || Has(in->bits[w], 1 << bitn)) {
                    func_022070(ch, func_022220(ch, j), ctx->f_F8);
                }
            }
            if (ch == 2 && cell->f3C == 2 && ctx->f_9A0 == 2 && func_12C800((char *)ctx->f_5A4) == 0) {
                sp = func_12E008(ctx->f_5A4, ctx);
                if (sp != 0) {
                    func_12C7D0((char *)ctx->f_5A4, (int)sp);
                    *sp->slot = ctx;
                }
            }
            func_0210A8((char *)ctx, ch);
        }
    }
    e = D_001BF5F0;
    if (e != 0) {
        func_073660(o, e, 0, 0, 0, 0, 0, 1, e->v[0], e->v[1], e->v[2], e->v[3]);
    }
    in->owner = ctx;
    o->f70 = 0;
    o->f45 = 3;
    o->flags |= 0x20;
    func_113630(ctx);
}
