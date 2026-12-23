/* RAC5 role
 * Symbol: func_08C478
 * Name: QueueBillboard
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a billboard for drawing in every enabled view. For each
 *   view it takes a 32-byte record from the memory of that view, stores the
 *   position, the two sizes, the color, the mode and the render flags with the
 *   layer bits set to 1 and the type bits cleared, and registers the record.
 *   It stops when a view has no memory left.
 * Evidence: func_08C438 is the draw callback and reads the same record.
 *   D_00197A44 is a mask with one bit per view, D_00245488 holds the free
 *   bytes and D_00245490 the next free address. func_08AA98 appends the
 *   callback, the record and the flags to the list of a view.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x08C478; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x08C478 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    unsigned int flags;
    float f_10;
    float f_14;
    int w_18;
    int w_1C;
} Rec;

extern unsigned int D_00197A44;
extern unsigned int D_00245488[2];
extern Rec *D_00245490[2];

extern void func_08C438(void *context, const Rec *record);
extern void func_08AA98(void (*cb)(void *context, const Rec *record), Rec *rec, unsigned int flags, unsigned int slot);

static __inline__ Rec *PoolTake(unsigned int i)
{
    Rec *r;

    if (D_00245488[i] < 0x20) {
        return 0;
    }
    D_00245488[i] -= 0x20;
    r = D_00245490[i];
    D_00245490[i] = r + 1;
    return r;
}

void func_08C478(Vec3 *pos, unsigned int flags, int a, int b, float f0, float f1)
{
    unsigned int i;
    unsigned int bit;
    Rec *rec;

    for (i = 0; i < 2; i++) {
        bit = 1 << i;
        if ((D_00197A44 & bit) == 0) {
            continue;
        }
        rec = PoolTake(i);
        if (rec == 0) {
            return;
        }
        rec->pos = *pos;
        flags = (flags & ~0x3Cu) | 4;
        flags &= ~3u;
        rec->flags = flags;
        rec->f_10 = f0;
        rec->f_14 = f1;
        rec->w_18 = a;
        rec->w_1C = b;
        func_08AA98(func_08C438, rec, flags, i);
    }
}
