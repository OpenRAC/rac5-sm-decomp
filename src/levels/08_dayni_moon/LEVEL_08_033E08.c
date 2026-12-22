/* RAC5 role
 * Symbol: func_033E08
 * Name: SlidePathCursorToTarget
 * Kind: descriptive
 * Subsystem: Navigation / Path cursor
 * Confidence: medium
 * Behavior: Moves a cursor that lies between two parallel paths toward a
 *   target point on the ground plane. With flag 0x10 it first asks whether the
 *   way round the closed path is shorter and then uses the other routine.
 *   Otherwise it restarts the cursor at its start point and walks over the
 *   rungs that join the two paths, down or up in index. At each rung it stores
 *   where the line to the target crosses it, and when the line passes beside
 *   the rung it puts the cursor on the nearer end point and aims again from
 *   there. It does nothing when the target is at the start or the start lies
 *   inside the first cell.
 * Evidence: func_123158 returns the crossing parameter of two lines,
 *   func_034868 tests a point against one cell of the two paths, func_034478
 *   compares the two directions round the path and func_034158 is the routine
 *   for the other direction. That the structure describes a corridor for
 *   navigation is inferred from its callers.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x033E08; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x033E08 */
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

extern int func_034478(Cursor *cursor);
extern void func_034158(Cursor *cursor, Vec4 *target);
extern int func_034868(Cursor *cursor, Vec4 *point, unsigned char index);
extern float func_123158(Vec2 *origin, Vec2 *delta, Vec2 *point, Vec2 *direction);

static __inline__ void Flatten(Vec2 *out, Vec4 *point)
{
    out->x = point->x;
    out->z = point->z;
}

static __inline__ void Restart(Vec2 *current, Vec4 *point, Vec4 *target, Vec2 *remaining)
{
    current->x = point->x;
    current->z = point->z;
    remaining->x = target->x - current->x;
    remaining->z = target->z - current->z;
}

static __inline__ void Advance(Vec2 *current, Vec4 *point, Vec2 *delta, float fraction)
{
    current->x = point->x + delta->x * fraction;
    current->z = point->z + delta->z * fraction;
}

void func_033E08(Cursor *cursor, Vec4 *target, int flags)
{
    Path *path;
    Path *opposite;
    Vec2 remaining;
    Vec4 start;
    Vec2 origin;

    if ((flags & 0x10) && func_034478(cursor)) {
        func_034158(cursor, target);
        return;
    }

    cursor->current.x = cursor->start.x;
    cursor->current.z = cursor->start.z;
    path = cursor->path;
    opposite = cursor->opposite;
    remaining.x = target->x - cursor->start.x;
    remaining.z = target->z - cursor->start.z;
    start.x = cursor->start.x;
    start.z = cursor->start.z;
    start.y = start.w = 0.0f;
    if (remaining.x * remaining.x + remaining.z * remaining.z == 0.0f)
        return;
    if (func_034868(cursor, &start, cursor->stop))
        return;

    if (cursor->first > cursor->stop) {
        short index;

        for (index = cursor->first; index > cursor->stop; index--) {
            Vec2 *delta;
            float fraction;

            Flatten(&origin, &path->points[index]);
            delta = &cursor->rungs[index].delta;
            fraction = func_123158(&origin, delta, &cursor->current, &remaining);
            if (fraction > 1.0f)
                Restart(&cursor->current, &opposite->points[index], target, &remaining);
            else if (fraction < 0.0f)
                Restart(&cursor->current, &path->points[index], target, &remaining);
            else
                Advance(&cursor->current, &path->points[index], delta, fraction);
        }
    } else if (cursor->first < cursor->stop) {
        unsigned char index;

        for (index = cursor->first; index < cursor->stop; index++) {
            Vec2 *delta;
            float fraction;

            Flatten(&origin, &path->points[index + 1]);
            delta = &cursor->rungs[index + 1].delta;
            fraction = func_123158(&origin, delta, &cursor->current, &remaining);
            if (fraction > 1.0f)
                Restart(&cursor->current, &opposite->points[index + 1], target, &remaining);
            else if (fraction < 0.0f)
                Restart(&cursor->current, &path->points[index + 1], target, &remaining);
            else
                Advance(&cursor->current, &path->points[index + 1], delta, fraction);
        }
    }
}
