/* RAC5 role
 * Symbol: func_15FD78
 * Name: FindThrowTarget
 * Kind: inferred
 * Subsystem: Weapons / Charged throw
 * Confidence: medium
 * Behavior: Finds where a charged throw would land. It follows the arc from
 *   the holder in two straight pieces, up to the end of the rise and then the
 *   long fall, and tests each piece against the world. On a hit it stores the
 *   point, draws the landing mark on the surface and sets the found flag, with
 *   a second flag for a hit in the first piece. When the arc hit something
 *   before and does not any more, it compares the angle to the last target
 *   with the stored one and lowers the charge to its next value when the angle
 *   is unchanged.
 * Evidence: func_021E18 tests a segment and returns a fraction and a surface
 *   normal, func_07F070 draws a mark at a point with a normal and an offset,
 *   and func_129CE8 returns the angle between two vectors. func_160800 and
 *   func_037710 switch the own collision off before the tests and on again
 *   after them. The class of the object and the use of the stored angle are
 *   not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15FD78; one complete USA placement
 */

/* LEVEL_02.REL:0x15FD78 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Actor;

typedef struct {
    Actor *actor;
    char pad04[0xC8];
    char marker[4];
} Weapon;

typedef struct {
    char pad00[8];
    float power;
    char pad0C[0xA4];
    Vec3 target;
    float charge;
    char padC0[4];
    unsigned char found;
    unsigned char direct;
    char padC6[2];
    float slope;
    char padCC[4];
    float nextCharge;
    float angle;
} Launch;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x14];
    Launch *launch;
    Weapon *weapon;
} Object;

typedef struct {
    Vec3 from;
    Vec3 to;
    Vec3 delta;
    Vec3 unit;
} Segment;

typedef struct {
    Vec3 normal;
    char pad0C[8];
    int kind;
    char pad18[8];
} SurfaceHit;

extern const float D_00224528;

extern int func_021E18(Segment *segment, float *fraction, SurfaceHit *hit);
extern void func_037710(Actor *actor, int enabled);
extern void func_07F070(float offset, void *marker, Vec3 *point, Vec3 *normal, int mode);
extern float func_129CE8(Vec4 *forward, Vec4 *direction, int mode);
extern void func_160800(Object *object, int enabled);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(Vec3 *d, const Vec3 *s, float scale)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float scale)
{
    d->x = a->x + b->x * scale;
    d->y = a->y + b->y * scale;
    d->z = a->z + b->z * scale;
}

static __inline__ int IsNear(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.0001f;
}

void func_15FD78(Object *object)
{
    Launch *launch = object->launch;
    Weapon *weapon = object->weapon;
    float reach = launch->charge * launch->power * 0.6f;
    int wasFound = launch->found != 0;
    Vec3 next;
    Segment path;
    SurfaceHit hit;
    Vec3 point;
    Vec4 direction;
    float fraction;
    float rise;
    float time;

    launch->found = 0;
    func_160800(object, 0);
    func_037710(weapon->actor, 0);
    rise = launch->slope * launch->charge * launch->power;
    time = -rise / -0.010888890363276005f;
    Copy(&path.from, (Vec3 *)&weapon->actor->position);
    Scale(&path.delta, (Vec3 *)&object->forward, time * reach);
    AddScaled(&path.delta, &path.delta, (Vec3 *)&object->up, rise * time + time * time * -0.005444445181638002f);
    Add(&path.to, &path.from, &path.delta);
    if (func_021E18(&path, &fraction, &hit)) {
        AddScaled(&point, &path.from, &path.delta, fraction);
        Copy(&launch->target, &point);
        AddScaled(&point, &point, &hit.normal, 0.04f);
        func_07F070(D_00224528, object->weapon->marker, &point, &hit.normal, 2);
        launch->found = 1;
        launch->direct = 1;
    } else {
        float later = time * 10.0f;

        Copy(&path.from, &path.to);
        AddScaled(&next, &path.from, (Vec3 *)&object->up, later * later * -0.005444445181638002f);
        AddScaled(&next, &next, (Vec3 *)&object->forward, reach * later);
        Copy(&path.to, &next);
        Subtract(&path.delta, &path.to, &path.from);
        if (func_021E18(&path, &fraction, &hit)) {
            AddScaled(&point, &path.from, &path.delta, fraction);
            Copy(&launch->target, &point);
            AddScaled(&point, &point, &hit.normal, 0.04f);
            func_07F070(D_00224528, object->weapon->marker, &point, &hit.normal, 2);
            launch->found = 1;
            launch->direct = 0;
        }
    }
    if (wasFound && !launch->found) {
        float angle;
        unsigned char settled;

        direction.w = 0.0f;
        Subtract((Vec3 *)&direction, &launch->target, (Vec3 *)&weapon->actor->position);
        angle = func_129CE8(&object->forward, &direction, 0);
        if (launch->charge > launch->nextCharge) {
            settled = IsNear(angle, launch->angle);
            if (settled)
                launch->charge = launch->nextCharge;
        }
        launch->angle = angle;
    }
    func_160800(object, 1);
    func_037710(weapon->actor, 1);
}
