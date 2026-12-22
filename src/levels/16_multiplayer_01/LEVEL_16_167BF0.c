/* RAC5 role
 * Symbol: func_167BF0
 * Name: DrawStepMarkersForPlayers
 * Kind: inferred
 * Subsystem: Level objects / Markers
 * Confidence: medium
 * Behavior: For each of two indexed records whose position is within 64
 *   units of the object, queues six markers along the object's direction
 *   vector at the distances in D_001D66A0. A marker has size 2 when its factor
 *   in D_001D6688 times the object's step byte equals 1, otherwise size 1. The
 *   render mask is set to all pools before each call.
 * Evidence: func_08C650 takes a record from each enabled pool and fills in
 *   position, flags and two sizes; D_001A4444 is its pool mask. func_112CE8
 *   returns the indexed record, read here as a player because the positions
 *   are compared for two indexes. What the markers show is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x167BF0; one complete USA placement
 */

/* LEVEL_16.REL:0x167BF0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Self {
    char pad_00[0x10];
    Vec3 dir;
    char pad_1C[0x14];
    Vec3 pos;
    char pad_3C[9];
    unsigned char step;
} Self;

typedef struct Anchor {
    char pad_00[0x30];
    Vec3 pos;
} Anchor;

extern float D_001D6688[6];
extern float D_001D66A0[6];
extern unsigned int D_001A4444;
extern int D_001BE00C;

extern void *func_112CE8(int index);
extern void func_08C650(Vec3 *pos, unsigned int flags, int a, int b, float f0, float f1);

static __inline__ float DistSq(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void MulAdd(Vec3 *out, Vec3 *a, Vec3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

void func_167BF0(Self *self)
{
    unsigned int i;
    unsigned int n;
    unsigned int j;
    Anchor *a;
    Vec3 p;
    float s;

    for (i = 0; i < 2; i = n) {
        a = func_112CE8(i);
        n = i + 1;
        if (DistSq(&self->pos, &a->pos) < 4096.0f) {
            for (j = 0; j < 6; j++) {
                MulAdd(&p, &self->pos, &self->dir, D_001D66A0[j]);
                s = D_001D6688[j] * (float)self->step == 1.0f ? 2.0f : 1.0f;
                D_001A4444 = 0xFFFFFFFF;
                func_08C650(&p, D_001BE00C, 0x3355FF55, 0, s, s);
            }
        }
    }
}
