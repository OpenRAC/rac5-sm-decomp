/* RAC5 role
 * Symbol: func_031510
 * Name: IsStepBlockedBySlope
 * Kind: descriptive
 * Subsystem: Movement / Collision
 * Confidence: medium
 * Behavior: Raises two points by 0.25, traces the segment between them
 *   against the level mesh and returns 0 when nothing is hit or the hit
 *   surface has a vertical normal of at least 0.7071. A steeper surface
 *   returns 1, unless the actor has a volume list and flag 2 is clear: then
 *   the hit point is computed and 1 is returned only when no volume contains
 *   it.
 * Evidence: func_10FA38 is the segment trace that gives a surface index and
 *   a fraction, func_10E9D0 returns the surface table with 0x4C-byte records
 *   and func_1D68A8 searches a list of volumes for a point. The caller
 *   LEVEL_01:0x031760 stops the movement when the result is not 0. The meaning
 *   of flag 2 is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x031510; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x031510 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Segment;

typedef struct {
    unsigned char pad00[0x18];
    void *items;
} Actor;

typedef struct {
    Vec3 data;
    float normalY;
    unsigned char pad10[0x3c];
} Surface;

typedef struct {
    unsigned char pad00[0xc];
    Surface *surfaces;
} SurfaceTable;

extern int func_10FA38(Segment *segment, float *fraction);
extern unsigned int func_10E9D0(void);
extern void *func_1D68A8(void *items, Vec3 *point);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

int func_031510(Actor *actor, const Vec3 *start, const Vec3 *end, unsigned int flags)
{
    Segment segment;
    Vec3 point;
    float fraction;
    int index;
    SurfaceTable *table;

    Copy(&segment.start, start);
    segment.start.y += 0.25f;
    Copy(&segment.end, end);
    segment.end.y += 0.25f;
    Subtract(&segment.delta, &segment.end, &segment.start);
    index = func_10FA38(&segment, &fraction);
    if (index == -1)
        return 0;

    table = (SurfaceTable *)func_10E9D0();
    if (table->surfaces[index].normalY < 0.70710677f) {
        if (actor->items != 0 && (flags & 2) == 0) {
            point.x = segment.start.x + segment.delta.x * fraction;
            point.y = segment.start.y + segment.delta.y * fraction;
            point.z = segment.start.z + segment.delta.z * fraction;
            return func_1D68A8(actor->items, &point) == 0;
        }
        return 1;
    }
    return 0;
}
