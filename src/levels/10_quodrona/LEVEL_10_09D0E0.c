/* RAC5 role
 * Symbol: func_09D0E0
 * Name: QueueTexturedQuad
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a textured quad for drawing in every enabled view. For
 *   each view it takes a 40-byte record from the memory of that view, stores
 *   the position, four floats, two words and the render flags with their layer
 *   and type bits set, and registers the record. It stops when a view has no
 *   memory left.
 * Evidence: func_09D098 is the draw callback and passes the fields of the
 *   record on. D_001FF474 is a mask with one bit per view, D_002A5A40 holds
 *   the free bytes and D_002A5A48 the next free address. func_0999A0 appends
 *   the callback, the record and the flags to the list of a view.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x09D0E0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x09D0E0 */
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
    float f_18;
    float f_1C;
    int w_20;
    int w_24;
} Rec;

extern unsigned int D_001FF474;
extern unsigned int D_002A5A40[2];
extern Rec *D_002A5A48[2];

extern void func_09D098(const void *view, const Rec *record);
extern void func_0999A0(void (*cb)(const void *view, const Rec *record), Rec *rec, unsigned int flags, unsigned int slot);

static __inline__ Rec *PoolTake(unsigned int i)
{
    Rec *r;

    if (D_002A5A40[i] < 0x28) {
        return 0;
    }
    D_002A5A40[i] -= 0x28;
    r = D_002A5A48[i];
    D_002A5A48[i] = r + 1;
    return r;
}

void func_09D0E0(Vec3 *pos, unsigned int flags, int a, int b, float f18, float f1C, float f10, float f14)
{
    unsigned int i;
    unsigned int bit;
    Rec *rec;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if ((D_001FF474 & bit) == 0) {
            continue;
        }
        rec = PoolTake(i);
        if (rec == 0) {
            return;
        }
        rec->pos = *pos;
        flags = (flags & ~0x3Cu) | 4;
        flags = (flags & ~3u) | 1;
        rec->f_10 = f10;
        rec->f_14 = f14;
        rec->flags = flags;
        rec->f_18 = f18;
        rec->f_1C = f1C;
        rec->w_20 = a;
        rec->w_24 = b;
        func_0999A0(func_09D098, rec, flags, i);
    }
}
