/* RAC5 role
 * Symbol: func_0350F8
 * Name: ClipPointToStripSides
 * Kind: descriptive
 * Subsystem: Path strips / Point clipping
 * Confidence: high
 * Behavior: Keeps a point between the two side lines of one strip segment.
 *   When the point lies beyond the left line it is moved back along the line
 *   normal by the distance and 1 is returned; otherwise the right line is
 *   tested in the same way. Returns 0 when the point was already inside. Only
 *   the x and z coordinates change.
 * Evidence: The caller LEVEL_02:0x035200 runs this first and then tests the
 *   middle line of the same segment with the same strip record. The distances
 *   are cross products of the offset from the segment point with the stored
 *   line direction. What the strips bound in the game is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0350F8, LEVEL_05.REL + 0x030F30,
 *   LEVEL_07.REL + 0x033740 and 1 more placements of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_02.REL:0x0350F8 */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int count;
    Vec4 *points;
} Line;

typedef struct {
    Vec2 left;
    Vec2 right;
    Vec2 mid;
} Edge;

typedef struct {
    char pad00[0x18];
    Line *first;
    Line *second;
    char pad20[8];
    Edge *edges;
} Strip;

static __inline__ void Sub2(Vec2 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->z - b->z;
}

static __inline__ float Cross(const Vec2 *a, const Vec2 *b)
{
    return a->y * b->x - a->x * b->y;
}

int func_0350F8(Strip *strip, Vec4 *pos, unsigned char index)
{
    Edge *edge = &strip->edges[index];
    Vec4 *first = strip->first->points;
    Vec4 *second = strip->second->points;
    Vec2 delta;
    float left;
    float right;
    int changed = 0;

    Sub2(&delta, pos, &first[index]);
    left = Cross(&delta, &edge->left);
    if (left < 0.0f) {
        pos->x += edge->left.y * left;
        pos->z -= edge->left.x * left;
        changed = 1;
    } else {
        Sub2(&delta, pos, &second[index]);
        right = Cross(&delta, &edge->right);
        if (right > 0.0f) {
            pos->x += edge->right.y * right;
            pos->z -= edge->right.x * right;
            changed = 1;
        }
    }
    return changed;
}
