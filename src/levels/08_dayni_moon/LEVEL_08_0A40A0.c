/* RAC5 role
 * Symbol: func_0A40A0
 * Name: QueueTexturedQuad
 * Kind: descriptive
 * Subsystem: Graphics / Draw queue
 * Confidence: high
 * Behavior: Queues a textured quad for drawing in every enabled view. For
 *   each view it takes a 40-byte record from the memory of that view, stores
 *   the position, four floats, two words and the render flags with their layer
 *   and type bits set, and registers the record. It stops when a view has no
 *   memory left.
 * Evidence: func_0A4058 is the draw callback and passes the fields of the
 *   record on. D_0023F334 is a mask with one bit per view, D_002EB8C0 holds
 *   the free bytes and D_002EB8C8 the next free address. func_0A1578 appends
 *   the callback, the record and the flags to the list of a view.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0A40A0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0A40A0 */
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

extern unsigned int D_0023F334;
extern unsigned int D_002EB8C0[2];
extern Rec *D_002EB8C8[2];

extern void func_0A4058(const void *view, const Rec *record);
extern void func_0A1578(void (*cb)(const void *view, const Rec *record), Rec *rec, unsigned int flags, unsigned int slot);

static __inline__ Rec *PoolTake(unsigned int i)
{
    Rec *r;

    if (D_002EB8C0[i] < 0x28) {
        return 0;
    }
    D_002EB8C0[i] -= 0x28;
    r = D_002EB8C8[i];
    D_002EB8C8[i] = r + 1;
    return r;
}

void func_0A40A0(Vec3 *pos, unsigned int flags, int a, int b, float f18, float f1C, float f10, float f14)
{
    unsigned int i;
    unsigned int bit;
    Rec *rec;

    for (i = 0; i < 1; i++) {
        bit = 1 << i;
        if ((D_0023F334 & bit) == 0) {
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
        func_0A1578(func_0A4058, rec, flags, i);
    }
}
