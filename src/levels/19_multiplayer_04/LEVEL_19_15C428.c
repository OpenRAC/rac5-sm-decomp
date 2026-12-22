/* RAC5 role
 * Symbol: func_15C428
 * Name: SpawnEffectNearTarget
 * Kind: descriptive
 * Subsystem: Multiplayer / Effects
 * Confidence: medium
 * Behavior: Checks whether the nearest target is within 25 units of the
 *   object. If so it enables all views and spawns one effect 3.5 units above
 *   the object, with a size and a style taken from the level byte of its
 *   record. Otherwise it does nothing.
 * Evidence: func_113038 returns the nearer of two targets and writes the
 *   squared horizontal distance, which is compared with 625. func_08DC78
 *   queues a particle record for each view enabled in D_001A55C4, and
 *   D_001D6360 is indexed by the byte at 0x0C. The name of the effect is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x15C428; one complete USA placement
 */

/* LEVEL_19.REL:0x15C428 */
typedef struct Child15C428 {
    char pad_00[0x0C];
    unsigned char b_0C;
} Child15C428;

typedef struct Obj15C428 {
    char pad_00[0x30];
    float pos[3];
    char pad_3C[0x1C];
    Child15C428 *p_58;
} Obj15C428;

typedef struct Spawn15C428 {
    float pos[3];
    char pad_0C[0x14];
} Spawn15C428;

extern unsigned int D_001A55C4;
extern unsigned int D_001BF004;
extern int D_001D6360[];

extern Obj15C428 *func_113038(float *pos, float *t);
extern void func_08DC78(Spawn15C428 *sp, unsigned int flags, int a, int b, float f0, float f1, float f2, float f3, float f4, float f5);

static inline void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static inline void SetViewMask(unsigned int mask)
{
    D_001A55C4 = mask;
}

void func_15C428(Obj15C428 *o)
{
    Spawn15C428 sp;
    float t;
    float scale;
    Child15C428 *c;
    unsigned int i;
    int found;

    c = o->p_58;
    found = 0;
    for (i = 0; i < 2; i++) {
        t = 10000.0f;
        func_113038(o->pos, &t);
        if (t <= 625.0f) {
            found = 1;
            break;
        }
    }
    if (found) {
        scale = (float)c->b_0C * 0.1f;
        Copy3(sp.pos, o->pos);
        sp.pos[1] += 3.5f;
        SetViewMask(0xFFFFFFFF);
        func_08DC78(&sp, D_001BF004, D_001D6360[c->b_0C], 0, 0.75f, 0.75f, scale, scale + 0.1f, 0.0f, 1.0f);
    }
}
