/* RAC5 role
 * Symbol: func_031F48
 * Name: SteerAroundRegion
 * Kind: inferred
 * Subsystem: Collision / Avoidance
 * Confidence: medium
 * Behavior: Takes a region, an output direction, a 3D position and a 2D
 *   goal. When the position lies in the region it pushes both points to an
 *   edge, builds the edge axes and half extents from the region matrix, asks
 *   func_015BE8 for a corner to head for, and writes the unit horizontal
 *   direction from the position to that corner with a zero height. When the
 *   position is outside, nothing is written.
 * Evidence: func_085148 returns the edge number (0 outside) and moves the
 *   point; func_015BE8 receives the center, both axes and both half extents.
 *   The original name and the caller's purpose beyond adjusting a direction
 *   are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x031F48; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x031F48 */
typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad0[4];
    float m[16];
} Region;

extern float sqrtf(float x);
extern int func_085148(Region *region, float *px, float *pz);
extern void func_015BE8(Vec2 *out, Vec2 *p, Vec2 *q, Vec2 *c, Vec2 *da, Vec2 *db, float t, float s);

static __inline__ void Set2(Vec2 *d, float x, float y)
{
    d->x = x;
    d->y = y;
}

static __inline__ float Normalize2(Vec2 *v)
{
    float len2 = v->x * v->x + v->y * v->y;
    float len;
    float one = 1.0f;

    if (len2 < 2.3841858e-7f)
        return 0.0f;
    len = sqrtf(len2);
    len2 = one / len;
    v->x = len2 * v->x;
    v->y = len2 * v->y;
    return len;
}

static __inline__ float NormalizeFlat(Vec3 *v)
{
    float len2 = v->x * v->x + v->z * v->z;
    float len;
    float one = 1.0f;

    if (len2 < 2.3841858e-7f)
        return 0.0f;
    len = sqrtf(len2);
    len2 = one / len;
    v->x = len2 * v->x;
    v->z = len2 * v->z;
    return len;
}

void func_031F48(Region *region, Vec3 *dir, Vec3 *from, Vec2 *to)
{
    Vec2 goal;
    Vec2 across;
    Vec2 along;
    Vec2 corner;
    Vec2 center;
    Vec2 start;
    int side;
    float half_across;
    float half_along;

    side = (unsigned char)func_085148(region, &from->x, &from->z);
    if (side != 0) {
        Set2(&goal, to->x, to->y);
        func_085148(region, &goal.x, &goal.y);
        if (side == 1 || side == 2) {
            Set2(&along, region->m[8], region->m[10]);
            if (side == 1)
                Set2(&across, -region->m[0], -region->m[2]);
            else
                Set2(&across, region->m[0], region->m[2]);
        } else {
            Set2(&along, region->m[0], region->m[2]);
            if (side == 5)
                Set2(&across, -region->m[8], -region->m[10]);
            else
                Set2(&across, region->m[8], region->m[10]);
        }
        half_across = Normalize2(&across);
        half_along = Normalize2(&along);
        Set2(&center, region->m[12], region->m[14]);
        Set2(&start, from->x, from->z);
        func_015BE8(&corner, &start, &goal, &center, &across, &along, half_across, half_along);
        dir->x = corner.x - from->x;
        dir->z = corner.y - from->z;
        NormalizeFlat(dir);
        dir->y = 0.0f;
    }
}
