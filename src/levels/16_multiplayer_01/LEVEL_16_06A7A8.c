/* RAC5 role
 * Symbol: func_06A7A8
 * Name: TintObject
 * Kind: descriptive
 * Subsystem: Rendering / Object tint
 * Confidence: medium
 * Behavior: Applies a colour to an object. If the object has no record in
 *   the tint queue, it stores the colour and two flag bits and appends a
 *   record. If it has one, the colour is added to the current one with each
 *   channel limited to 255, unless the record is marked fixed or only the
 *   third argument is set; in that case the record is marked fixed and the
 *   colour replaces the old one.
 * Evidence: func_06B358 searches the queue D_001ECB00 of D_001A3B64 records
 *   for the object. The sums are taken per byte of the 32-bit colour at offset
 *   0x68 and compared with 255. The meaning of the flag bits at 0x64 and of
 *   the last two arguments is unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x06A7A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x06A7A8 */
typedef struct {
    unsigned int pad : 6;
    unsigned int dim : 1;
    unsigned int lit : 1;
    unsigned int rest : 24;
} Bits;

typedef struct {
    char pad00[0x64];
    Bits bits;
    unsigned int color;
} Obj;

typedef struct {
    Obj *obj;
    unsigned char fixed;
    char pad05[3];
} Queued;

extern unsigned int D_001A3B64[1];
extern Queued D_001ECB00[];
extern Queued *func_06B358(Obj *wanted);

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return *((a >= b) ? &b : &a);
}

void func_06A7A8(Obj *o, unsigned int col, int a, int b)
{
    Queued *q;
    Queued *added;
    unsigned int old;
    unsigned int c0;
    unsigned int c1;
    unsigned int c2;
    unsigned int c3;
    unsigned int sum;

    q = func_06B358(o);
    if (q != 0) {
        if (q->fixed == 0 && (a == 0 || b != 0)) {
            old = o->color;
            c0 = Min((old & 0xFF) + (col & 0xFF), 0xFF);
            c1 = Min(((old >> 8) & 0xFF) + ((col >> 8) & 0xFF), 0xFF);
            c2 = Min(((old >> 16) & 0xFF) + ((col >> 16) & 0xFF), 0xFF);
            c3 = Min((old >> 24) + (col >> 24), 0xFF);
            sum = (c3 << 24) | (c2 << 16) | (c1 << 8);
            sum |= c0;
            o->bits.dim = b ^ 1;
            o->bits.lit = b;
            o->color = sum;
        } else {
            q->fixed = 1;
            o->color = col;
            o->bits.dim = b ^ 1;
            o->bits.lit = b;
        }
    } else {
        o->color = col;
        o->bits.dim = b ^ 1;
        o->bits.lit = b;
        added = &D_001ECB00[D_001A3B64[0]++];
        added->obj = o;
        added->fixed = (a != 0) | (b != 0);
    }
}
