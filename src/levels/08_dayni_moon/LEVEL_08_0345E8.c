/* RAC5 role
 * Symbol: func_0345E8
 * Name: KeepInsideStripSegment
 * Kind: descriptive
 * Subsystem: Collision / Wall strip
 * Confidence: medium
 * Behavior: Keeps a point inside one segment of a strip bounded by two point
 *   lines. It first calls func_0344E0 for the same segment, then tests the
 *   point against the edge direction stored for the segment through the point
 *   of the second line. When it lies on the wrong side it is moved onto that
 *   edge; otherwise the same is done with the edge that joins the next points
 *   of both lines. It returns 1 when the point was moved, else the result of
 *   func_0344E0.
 * Evidence: The body reads two point arrays, takes a planar cross product
 *   with a unit direction and adds the direction times the distance to x and
 *   z. func_0344E0 does the same with the two side edges. The accepted caller
 *   at 0x033F80 inverts the result into a flag; the kind of strip is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0345E8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0345E8 */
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

extern float sqrtf(float x);
extern int func_0344E0(Strip *strip, Vec4 *pos, unsigned char index);

static inline void Sub2(Vec2 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->z - b->z;
}

static inline void Direction(Vec2 *d, const Vec2 *v)
{
    float len = v->x * v->x + v->y * v->y;
    float inv = 1.0f / sqrtf(len);

    d->x = inv * v->x;
    d->y = inv * v->y;
}

static inline void SetLength(Vec2 *v, float length)
{
    float len;

    len = v->x * v->x + v->y * v->y;
    if (len < 2.3841858e-7f)
        return;
    len = length / sqrtf(len);
    v->x = len * v->x;
    v->y = len * v->y;
}

static inline float Cross(const Vec2 *a, const Vec2 *b)
{
    return a->y * b->x - a->x * b->y;
}

static inline void Push(Vec4 *pos, const Vec2 *n, float dist)
{
    pos->x += n->y * dist;
    pos->z -= n->x * dist;
}

int func_0345E8(Strip *strip, Vec4 *pos, unsigned char index)
{
    Edge *edge = &strip->edges[index];
    Vec4 *second = strip->second->points;
    Vec4 *first = strip->first->points;
    Vec2 delta;
    Vec2 dir;
    float dist;
    int changed;

    changed = func_0344E0(strip, pos, index);
    Sub2(&delta, pos, &second[index]);
    Direction(&dir, &edge->mid);
    dist = Cross(&delta, &dir);
    if (dist > 0.0f) {
        Push(pos, &dir, dist);
        changed = 1;
    } else {
        Sub2(&dir, &first[index + 1], &second[index + 1]);
        SetLength(&dir, 1.0f);
        Sub2(&delta, pos, &second[index + 1]);
        dist = Cross(&delta, &dir);
        if (dist > 0.0f) {
            Push(pos, &dir, dist);
            changed = 1;
        }
    }
    return changed;
}
