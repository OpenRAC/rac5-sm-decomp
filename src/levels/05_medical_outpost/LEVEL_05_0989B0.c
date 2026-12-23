/* RAC5 role
 * Symbol: func_0989B0
 * Name: QueueBillboard
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a billboard for drawing in every enabled view. For each
 *   view it takes a 32-byte record from the memory of that view, stores the
 *   position, the two sizes, the color, the mode and the render flags with the
 *   layer bits set to 1 and the type bits cleared, and registers the record.
 *   It stops when a view has no memory left.
 * Evidence: func_098970 is the draw callback and reads the same record.
 *   D_001E57F4 is a mask with one bit per view, D_00288500 holds the free
 *   bytes and D_00288508 the next free address. func_096B38 appends the
 *   callback, the record and the flags to the list of a view.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0989B0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0989B0 */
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

extern unsigned int D_001E57F4;
extern unsigned int D_00288500[];
extern Rec *D_00288508[];

extern void func_098970(void *context, const Rec *record);
extern void func_096B38(void (*fn)(void *context, const Rec *record), Rec *r, unsigned int flags, unsigned int i);

static __inline__ Rec *allocRec(unsigned int i)
{
    Rec *r;

    if (D_00288500[i] < 0x20) {
        return 0;
    }
    D_00288500[i] -= 0x20;
    r = D_00288508[i];
    D_00288508[i] = r + 1;
    return r;
}

void func_0989B0(Vec3 *pos, unsigned int flags, int a, int b, float f1, float f2)
{
    unsigned int i;
    Rec *rec;
    unsigned int bits;
    unsigned int bit;

    for (i = 0; i < 1; i++) {
        bits = D_001E57F4;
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
            func_096B38(func_098970, rec, flags, i);
        }
    }
}
