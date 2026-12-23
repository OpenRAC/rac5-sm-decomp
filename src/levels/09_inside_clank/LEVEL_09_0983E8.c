/* RAC5 role
 * Symbol: func_0983E8
 * Name: QueueBillboard
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a billboard for drawing in every enabled view. For each
 *   view it takes a 32-byte record from the memory of that view, stores the
 *   position, the two sizes, the color, the mode and the render flags with the
 *   layer bits set to 1 and the type bits cleared, and registers the record.
 *   It stops when a view has no memory left.
 * Evidence: func_0983A8 is the draw callback and reads the same record.
 *   D_001E0274 is a mask with one bit per view, D_00283DC0 holds the free
 *   bytes and D_00283DC8 the next free address. func_095D88 appends the
 *   callback, the record and the flags to the list of a view.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0983E8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0983E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos_00;
    unsigned int flags_0C;
    float f_10;
    float f_14;
    int w_18;
    int w_1C;
} Rec;

extern unsigned int D_001E0274;
extern unsigned int D_00283DC0[];
extern Rec *D_00283DC8[];

extern void func_0983A8(void *context, const Rec *record);
extern void func_095D88(void (*fn)(void *context, const Rec *record), Rec *r, unsigned int flags, unsigned int i);

static __inline__ Rec *allocRec(unsigned int i)
{
    Rec *r;

    if (D_00283DC0[i] < 0x20) {
        return 0;
    }
    D_00283DC0[i] -= 0x20;
    r = D_00283DC8[i];
    D_00283DC8[i] = r + 1;
    return r;
}

void func_0983E8(Vec3 *pos, unsigned int flags, int a, int b, float f1, float f2)
{
    unsigned int i;
    Rec *rec;
    unsigned int bits;
    unsigned int bit;

    for (i = 0; i < 1; i++) {
        bits = D_001E0274;
        bit = 1 << i;
        if (bits & bit) {
            rec = allocRec(i);
            if (rec == 0) {
                return;
            }
            rec->pos_00 = *pos;
            flags = (flags & ~0x3C) | 4;
            flags &= ~3;
            rec->flags_0C = flags;
            rec->f_10 = f1;
            rec->f_14 = f2;
            rec->w_18 = a;
            rec->w_1C = b;
            func_095D88(func_0983A8, rec, flags, i);
        }
    }
}
