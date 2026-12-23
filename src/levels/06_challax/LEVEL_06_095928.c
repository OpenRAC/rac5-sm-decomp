/* RAC5 role
 * Symbol: func_095928
 * Name: QueueTexturedQuad
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a textured quad for drawing in every enabled view. For
 *   each view it takes a 40-byte record from the memory of that view, stores
 *   the position, four floats, two words and the render flags with their layer
 *   and type bits set, and registers the record. It stops when a view has no
 *   memory left.
 * Evidence: func_0958E0 is the draw callback and passes the fields of the
 *   record on. D_001E5374 is a mask with one bit per view, D_002893C0 holds
 *   the free bytes and D_002893C8 the next free address. func_0921E8 appends
 *   the callback, the record and the flags to the list of a view.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x095928; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x095928 */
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

extern unsigned int D_001E5374;
extern unsigned int D_002893C0[2];
extern Rec *D_002893C8[2];

extern void func_0958E0(const void *view, const Rec *record);
extern void func_0921E8(void (*cb)(const void *view, const Rec *record), Rec *rec, unsigned int flags, unsigned int slot);

static __inline__ Rec *PoolTake(unsigned int i)
{
    Rec *r;

    if (D_002893C0[i] < 0x28) {
        return 0;
    }
    D_002893C0[i] -= 0x28;
    r = D_002893C8[i];
    D_002893C8[i] = r + 1;
    return r;
}

void func_095928(Vec3 *pos, unsigned int flags, int a, int b, float f18, float f1C, float f10, float f14)
{
    unsigned int i;
    unsigned int bit;
    Rec *rec;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if ((D_001E5374 & bit) == 0) {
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
        func_0921E8(func_0958E0, rec, flags, i);
    }
}
