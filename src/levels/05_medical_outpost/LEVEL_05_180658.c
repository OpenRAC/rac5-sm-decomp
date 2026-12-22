/* RAC5 role
 * Symbol: func_180658
 * Name: LightTrailActivate
 * Kind: inferred
 * Subsystem: Light trail
 * Confidence: high
 * Behavior: Adds the loaded data base D_001F5E14 to the three resource
 *   references of the trail; the second and third are cleared when the
 *   resource is not ready. It stops with 0 if one of them is missing or the
 *   path does not have 20 points. Otherwise it sets a byte at +0x76 to 50 and,
 *   for each of the 19 segments, normalizes the direction, takes its cross
 *   product with D_00206D88 and stores twice the x and z of the result in
 *   D_00383630 and the negated pair in D_003836C8.
 * Evidence: The class table names this method Lvl05LightTrail::activate. The
 *   path count is read at +0x14 and the points have a stride of 16 bytes.
 *   D_00383630 and D_003836C8 are 0x98 bytes apart, which is 19 pairs of 8
 *   bytes.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x180658; one complete USA placement
 */

/* LEVEL_05.REL:0x180658 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float w;
} Point;

typedef struct {
    char pad_00[4];
    Point *points;
    char pad_08[0xC];
    unsigned short count;
    char pad_16[0x2A];
    int ready;
} Resource;

typedef struct {
    Resource *path;
    Resource *second;
    Resource *third;
} Resources;

typedef struct {
    char pad_00[0x54];
    Resources *resources;
    char pad_58[0x1E];
    unsigned char life;
} Trail;

typedef struct {
    float x;
    float z;
} Border;

extern char *D_001F5E14;
extern Vec3 D_00206D88;
extern Border D_00383630[];
extern Border D_003836C8[];
extern float sqrtf(float x);

static __inline__ int Relocate(Resource **ref)
{
    if (*ref == 0) {
        return 0;
    }
    *ref = (Resource *)(D_001F5E14 + (int)*ref);
    return 1;
}

static __inline__ int RelocateReady(Resource **ref)
{
    Resource *resource;

    if (*ref == 0) {
        return 0;
    }
    resource = (Resource *)(D_001F5E14 + (int)*ref);
    if (resource->ready == 0) {
        *ref = 0;
        return 0;
    }
    *ref = resource;
    return 1;
}

static __inline__ void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Normalize3(Vec3 *v)
{
    float length2;
    float scale;

    length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (length2 < 2.384185791015625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(length2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void Cross3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetBorder(Border *border, float x, float z)
{
    border->x = x;
    border->z = z;
}

int func_180658(Trail *trail)
{
    Vec3 direction;
    Vec3 side;
    Resources *resources;
    Resource *path;
    const Point *from;
    const Point *to;
    unsigned int i;

    resources = trail->resources;
    if (!Relocate(&resources->path)) {
        return 0;
    }
    if (!RelocateReady(&resources->second)) {
        return 0;
    }
    if (!RelocateReady(&resources->third)) {
        return 0;
    }
    if (resources->path->count != 20) {
        return 0;
    }
    trail->life = 50;
    path = resources->path;
    for (i = 0; i < 19; i++) {
        from = &path->points[i];
        to = &path->points[i + 1];
        Sub3(&direction, &to->pos, &from->pos);
        Normalize3(&direction);
        Cross3(&side, &D_00206D88, &direction);
        SetBorder(&D_00383630[i], side.x * 2.0f, side.z * 2.0f);
        SetBorder(&D_003836C8[i], -(side.x * 2.0f), -(side.z * 2.0f));
    }
    return 1;
}
