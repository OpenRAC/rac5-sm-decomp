/* RAC5 role
 * Symbol: func_1FCCC8
 * Name: SlideHuskToRest
 * Kind: descriptive
 * Subsystem: Vehicle husk / Movement
 * Confidence: medium
 * Behavior: On the first frame it attaches the object to its owner's table
 *   with the hook record D_00277CF8. While the step length is not close to
 *   zero it moves the object in the horizontal plane along the stored
 *   direction by that step, then reduces the step by about 0.0056 per call
 *   without letting it go below zero.
 * Evidence: The body is the update callback of VehicleHusk and
 *   VehicleHuskSmasher. func_1F9D08 appends the object and the hook record to
 *   a table of the owner. The purpose of the hook record is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1FE220
 */

/* LEVEL_08.REL:0x1FE220 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    void *w0;
    float step;
    float dx;
    float dz;
} Mover;

typedef struct {
    char pad0[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char b45;
    char pad46[0x12];
    Mover *mover;
} Obj;

extern char D_00277CF8[];

extern void func_1F9D08(void *a, Obj *o, void *b, int c);
extern float fabsf(float x);

static __inline__ int IsNearZero(float a)
{
    return fabsf(a) <= 9.999999747378752e-06f;
}

static __inline__ float *MaxPtr(float *a, float *b)
{
    if (*b < *a)
        return a;
    return b;
}

static __inline__ float Max(float a, float b)
{
    return *MaxPtr(&a, &b);
}

static __inline__ void Move(Vec3 *pos, const Mover *m, float step)
{
    pos->x += m->dx * step;
    pos->z += m->dz * step;
}

void func_1FCCC8(Obj *o)
{
    Mover *m;
    float step;

    m = o->mover;
    if (o->b45 == 1) {
        func_1F9D08(m->w0, o, D_00277CF8, 0);
        o->b45 = 0;
    }
    step = m->step;
    if ((unsigned char)IsNearZero(step)) {
        return;
    }
    Move(&o->pos, m, step);
    m->step = Max(0.0f, m->step - (0.005555556155741215f * STEP * STEP));
}
