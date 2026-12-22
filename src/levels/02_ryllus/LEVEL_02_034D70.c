/* RAC5 role
 * Symbol: func_034D70
 * Name: SlideAcrossRungs
 * Kind: descriptive
 * Subsystem: Paths / Cursors
 * Confidence: medium
 * Behavior: Restarts the cursor at its stored start point and moves it
 *   towards the target across the segments that join two opposite point paths,
 *   from the first index to the stop index, upwards or downwards with
 *   wrap-around. For each segment func_118D00 gives the crossing fraction; the
 *   cursor lands on the crossing, or on the end point of either path when the
 *   fraction is outside 0 to 1, and in that case the remaining direction to
 *   the target is recomputed. It does nothing when the cursor already stands
 *   on the target.
 * Evidence: The segment origin and delta are passed with the current
 *   position and remaining direction to func_118D00, a ratio of two cross
 *   products. The two point arrays come from the path records at 0x18 and
 *   0x1C; what the paths border is still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x034D70; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x034D70 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned char count;
} Path;

typedef struct {
    char pad00[0x10];
    Vec2 delta;
} Rung;

typedef struct {
    Vec2 current;
    Vec2 start;
    char pad10[8];
    Path *path;
    Path *opposite;
    char pad20[8];
    Rung *rungs;
    unsigned char stop;
    unsigned char first;
} Cursor;

extern float func_118D00(Vec2 *origin, Vec2 *delta, Vec2 *point, Vec2 *direction);

static __inline__ void SetRemaining(Vec2 *out, Vec4 *target, Vec2 *current)
{
    out->x = target->x - current->x;
    out->z = target->z - current->z;
}

static __inline__ void CrossRung(Cursor *cursor, Vec4 *points, Vec4 *opposite, int index, Vec4 *target, Vec2 *remaining)
{
    Vec2 *delta;
    Vec2 origin;
    float fraction;

    origin.x = points[index].x;
    origin.z = points[index].z;
    delta = &cursor->rungs[index].delta;
    fraction = func_118D00(&origin, delta, &cursor->current, remaining);
    if (fraction > 1.0f) {
        cursor->current.x = opposite[index].x;
        cursor->current.z = opposite[index].z;
        SetRemaining(remaining, target, &cursor->current);
    } else if (fraction < 0.0f) {
        cursor->current.x = points[index].x;
        cursor->current.z = points[index].z;
        SetRemaining(remaining, target, &cursor->current);
    } else {
        cursor->current.x = points[index].x + delta->x * fraction;
        cursor->current.z = points[index].z + delta->z * fraction;
    }
}

void func_034D70(Cursor *cursor, Vec4 *target)
{
    Vec4 *points = cursor->path->points;
    Vec4 *opposite = cursor->opposite->points;
    unsigned char stop = cursor->stop;
    unsigned char first = cursor->first;
    unsigned char last = cursor->path->count - 1;
    Vec2 remaining;

    cursor->current.x = cursor->start.x;
    cursor->current.z = cursor->start.z;
    SetRemaining(&remaining, target, &cursor->current);
    if (remaining.x * remaining.x + remaining.z * remaining.z == 0.0f)
        return;

    if (stop < first) {
        short index = first;

        while (index != stop) {
            unsigned char slot = index + 1 < last ? index + 1 : 0;

            CrossRung(cursor, points, opposite, slot, target, &remaining);
            index = index + 1 < last - 1 ? index + 1 : 0;
        }
    } else {
        short index = first;

        while (index != stop) {
            CrossRung(cursor, points, opposite, index, target, &remaining);
            index = index - 1 < 0 ? last - 1 : index - 1;
        }
    }
}
