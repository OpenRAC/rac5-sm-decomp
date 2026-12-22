/* RAC5 role
 * Symbol: func_151358
 * Name: AimAtPlayerWithSpread
 * Kind: inferred
 * Subsystem: Actors / Aiming
 * Confidence: medium
 * Behavior: Puts an object into mode 3 and points its direction at a fixed
 *   position, raised by 0.5 and normalised again. It then turns the direction
 *   away by a random angle with a cosine between 0.5 and 0.9 around a random
 *   heading, clears two counters and picks a random variant from 0 to 2.
 * Evidence: func_11FC30 builds a unit vector at a given cosine to an axis
 *   and turned by an angle. The target is the vector at 0x30 of D_0024FFC0,
 *   and D_00230D88 is used when the offset is close to zero. That the target
 *   belongs to the player is an inference.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x151358; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x151358 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    short mode;
    char pad2[0x28 - 2];
    V3 pos;
    char pad34[4];
    int c38;
    char pad3c[0x48 - 0x3C];
    V3 dir;
    int c54;
    int c58;
    int c5c;
} Obj;

typedef struct {
    char pad[0x30];
    V3 v;
} Blk;

extern Blk D_0024FFC0;
extern V3 D_00230D88;
extern float sqrtf(float);
extern float fabsf(float);
extern int rand(void);
extern void func_11FC30(V3 *, V3 *, float, float);

static inline void vsub(V3 *o, V3 *a, V3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void vnorm(V3 *o, V3 *v, V3 *fb)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 2.384185791015625e-07f) {
        o->x = fb->x;
        o->y = fb->y;
        o->z = fb->z;
        return;
    }
    inv = 1.0f / sqrtf(len2);
    o->x = inv * v->x;
    o->y = inv * v->y;
    o->z = inv * v->z;
}

/* One step of the 16807 minimal random generator, on a float seed. */
static __inline__ float NextSeed(float seed)
{
    float q = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

/* Draws a new seed and scales it into a range. */
static __inline__ float RandomRange(float *seed, float lo, float hi)
{
    *seed = (float)rand();
    return *seed * 4.656612873077393e-10f * (hi - lo) + lo;
}

void func_151358(Obj *o)
{
    V3 d;
    V3 n;
    float seed;
    float cosine;
    float angle;
    Blk *b;

    o->mode = 3;
    o->c38 = 0;
    b = &D_0024FFC0;
    vsub(&d, &b->v, &o->pos);
    vnorm(&n, &d, &D_00230D88);
    o->dir = n;
    o->dir.y = o->dir.y + 0.5f;
    vnorm(&o->dir, &o->dir, &n);
    cosine = RandomRange(&seed, 0.5f, 0.9f);
    angle = NextSeed(seed) * 2.925836239953128e-09f - 3.1415927f;
    func_11FC30(&o->dir, &o->dir, cosine, angle);
    o->c54 = 0;
    o->c58 = 0;
    o->c5c = (unsigned int)rand() % 3;
}
