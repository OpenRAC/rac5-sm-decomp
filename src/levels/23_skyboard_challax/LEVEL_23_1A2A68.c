/* RAC5 role
 * Symbol: func_1A2A68
 * Name: StartRandomPairEffect
 * Kind: descriptive
 * Subsystem: Effects / Random placement
 * Confidence: medium
 * Behavior: Chooses two different entries of the caller's table at random
 *   and stores them in the object, then has func_1A2A18 compute the two
 *   matching positions. It copies the source's direction vector or its
 *   negation with equal chance and starts the effect record with the two
 *   positions and that vector. It returns nothing.
 * Evidence: func_1A2A18 resolves each stored entry into one of the two
 *   vectors, and func_067680 initializes a record header from the three vector
 *   addresses. The entries look like joint numbers of the source object, but
 *   that and the kind of effect are not confirmed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1A2A68; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1A2A68 */
typedef unsigned char bool8;

struct Obj1D10D0 {
    char pad00[0x3C];
    float v3C[3];
    float v48[3];
    float v54[3];
    int w60;
    int w64;
};

struct Src1D10D0 {
    char pad00[0x20];
    float v20[3];
};

extern int rand(void);
extern void func_1A2A18(struct Obj1D10D0 *o, struct Src1D10D0 *src);
extern void func_067680(struct Obj1D10D0 *o, int kind, float *a, float *b, float *c);

static __inline__ int RandomIndex(int n)
{
    return n ? rand() % n : 0;
}

static __inline__ bool8 RandomBit(void)
{
    return (rand() >> 30) != 0;
}

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Negate3(float *dst, float *src)
{
    dst[0] = -src[0];
    dst[1] = -src[1];
    dst[2] = -src[2];
}

void func_1A2A68(struct Obj1D10D0 *o, int kind, struct Src1D10D0 *src, int *table, int n)
{
    o->w60 = table[RandomIndex(n)];
    do {
        o->w64 = table[RandomIndex(n)];
    } while (o->w64 == o->w60);
    func_1A2A18(o, src);
    if (RandomBit()) {
        Copy3(o->v54, src->v20);
    } else {
        Negate3(o->v54, src->v20);
    }
    func_067680(o, kind, o->v3C, o->v48, o->v54);
}
