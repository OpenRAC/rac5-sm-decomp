/* RAC5 role
 * Symbol: func_1A43E8
 * Name: ActivateSlideController
 * Kind: descriptive
 * Subsystem: Level 01 / SlideController
 * Confidence: high
 * Behavior: Activates a slide controller. It turns the two stored offsets of
 *   its record into addresses and returns 0 when one is missing or the point
 *   list is empty. It stores the normalised horizontal direction from the
 *   first point to the second and the wrapped heading of the object's third
 *   axis row. It then clears the current state byte after saving it, loads a
 *   shared asset and sound when the saved state is 1 and nothing is loaded
 *   yet, loads another sound when it is 2, and returns 1.
 * Evidence: The class callback table names this body
 *   SlideController::activate. func_1206C0 resolves a GDE_Sound from a
 *   signature. Heading uses atan2f and a wrap to plus or minus pi. The exact
 *   meaning of the state values 1 and 2 is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1A43E8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x1A43E8 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Pt {
    float x;
    char pad04[4];
    float z;
    char pad0C[4];
    float x2;
    char pad14[4];
    float z2;
} Pt;

typedef struct Seg {
    char pad00[4];
    Pt *pts;
    int f08;
} Seg;

typedef struct Path {
    float dir[3];
    char pad0C[4];
    int f10;
    int f14;
    float angle;
} Path;

typedef struct Obj {
    char pad00[0x20];
    Vec4 aim;
    char pad30[0x15];
    unsigned char b45;
    unsigned char b46;
    char pad47[0xD];
    Path *path;
} Obj;

extern int D_001F5994;
extern int D_001E36BC;
extern struct GDE_Sound *D_001E36C0;
extern int D_00284BF8;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float fmodf(float x, float y);
extern int func_0FB740(unsigned int v);
extern struct GDE_Sound *func_1206C0(unsigned int signature);

static __inline__ int Fix(int *field)
{
    int v = *field;

    if (v == 0)
        return 0;
    *field = D_001F5994 + v;
    return 1;
}

static __inline__ void Scale3(float *d, float k)
{
    d[0] *= k;
    d[1] *= k;
    d[2] *= k;
}

static __inline__ void Normalize(float *d)
{
    float len = d[0] * d[0] + d[1] + d[2] * d[2];

    if (!(len < 2.3841858e-07f))
        Scale3(d, 1.0f / sqrtf(len));
}

static __inline__ void Copy4(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ float WrapAngle(float a)
{
    a = fmodf(a + 3.1415927f, 6.2831855f);
    if (a < -3.1415927f)
        a += 6.2831855f;
    else if (a >= 3.1415927f)
        a -= 6.2831855f;
    return a;
}

int func_1A43E8(Obj *o)
{
    Path *p = o->path;
    Vec4 v;

    if (!Fix(&p->f14))
        return 0;
    if (((Seg *)p->f14)->f08 == 0)
        return 0;
    if (!Fix(&p->f10))
        return 0;
    p->dir[0] = ((Seg *)p->f14)->pts->x2 - ((Seg *)p->f14)->pts->x;
    p->dir[1] = 0.0f;
    p->dir[2] = ((Seg *)p->f14)->pts->z2 - ((Seg *)p->f14)->pts->z;
    Normalize(p->dir);
    Copy4(&v, &o->aim);
    v.y = 0.0f;
    p->angle = WrapAngle(atan2f(v.z, v.x));
    o->b46 = o->b45;
    o->b45 = 0;
    if (D_001E36BC == -1 && o->b46 == 1) {
        D_001E36BC = func_0FB740((D_00284BF8 << 16) | 0xC00010C1);
        D_001E36C0 = func_1206C0(0x56A4062E);
    }
    if (o->b46 == 2)
        D_001E36C0 = func_1206C0(0x27D0AB9E);
    return 1;
}
