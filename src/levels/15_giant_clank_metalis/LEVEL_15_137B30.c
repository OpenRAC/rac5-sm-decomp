/* RAC5 role
 * Symbol: func_137B30
 * Name: StepRandomSpotEmitter
 * Kind: descriptive
 * Subsystem: Particles / Emitters
 * Confidence: medium
 * Behavior: Adds a rate-dependent step to two accumulators of the emitter.
 *   For each whole unit in the first one it picks a random list index, asks
 *   func_061D40 and func_0E6860 for two positions, adds them and spawns effect
 *   11 there with func_114BB0. When the second accumulator reaches 1 it plays
 *   one randomly chosen positional sound at the last position if the camera is
 *   in range, and subtracts 1.
 * Evidence: func_12B2C0 is the routine that creates a positional sound from
 *   the sound table D_0015D5C8, and the range comes from D_002F2FE0. That
 *   D_00177D78 holds the listener or camera position is inferred from the
 *   distance test. func_061D40 writes the position of a numbered joint of an
 *   object, so the random index selects a joint.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x137B30, LEVEL_21.REL + 0x137B30; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x137B30 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad00[0x10];
    float near2;
    } Near;

typedef struct {
    char pad00[8];
    float f08;
    float f0C;
    float f10;
    char pad14[0x28 - 0x14];
    float f28;
} Tab3;

typedef struct {
    char pad00[4];
    float rate_04;
    float acc_08;
    float tim_0C;
} Obj;

extern int D_002F4F88;
extern unsigned int D_00170E78;
extern int D_0015DE08[];
typedef struct {
    char pad00[0x30];
    Vec3 pos;
} Cam;

extern Cam D_00177D78;
extern Near D_002F2FE0[];
extern Tab3 D_0015D5C8[];
extern int rand(void);

extern unsigned int func_070360(void);
extern void func_061D40(int owner, Vec3 *out, int index);
extern void func_0E6860(Vec3 *out);
extern void func_114BB0(unsigned int kind, Vec3 *pos);
extern void *func_12B2C0(int id, Near *n, Vec3 *pos, void **out, float a, float b, float c, float d);

static __inline__ void Add3(Vec3 *o, Vec3 *a, Vec3 *b)
{
    float bx, by, bz;
    float ax, ay, az;

    bx = b->x;
    ax = a->x;
    by = b->y;
    ay = a->y;
    bz = b->z;
    az = a->z;
    o->x = ax + bx;
    o->y = ay + by;
    o->z = az + bz;
}

static __inline__ float Dist2(Vec3 *a, Vec3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ unsigned int RandModU(unsigned int n)
{
    return (unsigned int)rand() % n;
}

void func_137B30(Obj *o)
{
    Vec3 p;
    Vec3 a;
    Vec3 b;
    float k;
    float acc;
    int n;
    int cnt;
    int r;
    int id;
    Cam *cam;
    Near *near;
    Tab3 *t;

    k = o->rate_04 * 0.017543859779834747f * 3.0f + 1.0f;
    acc = o->acc_08 + k;
    n = (int)acc;
    o->acc_08 = acc;
    o->tim_0C = o->tim_0C + k * 0.1f;
    if (n != 0) {
        o->acc_08 = acc - (float)n;
        cnt = func_070360();
        do {
            if (cnt != 0) {
                r = rand() % cnt;
            } else {
                r = 0;
            }
            func_061D40(D_002F4F88, &a, r);
            n--;
            func_0E6860(&b);
            Add3(&p, &a, &b);
            func_114BB0(0xB, &p);
        } while (n != 0);
        if (1.0f <= o->tim_0C) {
            id = D_0015DE08[RandModU(D_00170E78)];
            cam = &D_00177D78;
            near = &D_002F2FE0[id];
            if (!(near->near2 < Dist2(&cam->pos, &p))) {
                t = &D_0015D5C8[id];
                func_12B2C0(id, near, &p, 0, t->f0C, t->f10, t->f28, t->f08);
            }
            o->tim_0C = o->tim_0C - 1.0f;
        }
    }
}
