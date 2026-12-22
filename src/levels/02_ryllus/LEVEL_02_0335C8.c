/* RAC5 role
 * Symbol: func_0335C8
 * Name: WalkPathCrossings
 * Kind: descriptive
 * Subsystem: Paths / Navigation
 * Confidence: medium
 * Behavior: Starts at the stored last position with the direction to a
 *   target, then visits every crossing line between the stored index and the
 *   current one, in either order. At each line it finds where the straight way
 *   to the target meets the line. If the meeting point is beyond the right or
 *   left end, the point moves to that end and the direction to the target is
 *   taken again from there. Otherwise the point moves to the meeting point.
 * Evidence: func_118D00 returns the position of the intersection as a
 *   fraction of the crossing vector, and the two comparisons with 0 and 1
 *   select the ends stored in the two point lists. Which list is left or right
 *   is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0335C8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0335C8 */
typedef struct Vec1129B8 {
    float x;
    float y;
} Vec2;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    int count;
    Vec4 *points;
} Edge;

typedef struct {
    char pad00[0x10];
    Vec2 dir;
} Crossing;

typedef struct {
    Vec2 pos;
    Vec2 last;
    char pad10[8];
    Edge *left;
    Edge *right;
    char pad20[8];
    Crossing *crossings;
    unsigned char current;
    unsigned char index;
} Path;

extern float func_118D00(Vec2 *p0, Vec2 *p1, Vec2 *p2, Vec2 *p3);

static __inline__ void FromPoint(Vec2 *d, Vec4 *p)
{
    d->x = p->x;
    d->y = p->z;
}

static __inline__ void ToTarget(Vec2 *d, Vec4 *target, Vec2 *pos)
{
    d->x = target->x - pos->x;
    d->y = target->z - pos->y;
}

static __inline__ void Along(Vec2 *d, Vec4 *p, Vec2 *dir, float t)
{
    d->x = p->x + dir->x * t;
    d->y = p->z + dir->y * t;
}

static __inline__ void Cross(Path *p, Edge *left, Edge *right, Vec4 *target, Vec2 *d, int i)
{
    Vec2 pt;
    Crossing *c;
    Vec2 *dir;
    float t;

    c = &p->crossings[i];
    FromPoint(&pt, &left->points[i]);
    dir = &c->dir;
    t = func_118D00(&pt, dir, &p->pos, d);
    if (t > 1.0f) {
        FromPoint(&p->pos, &right->points[i]);
        ToTarget(d, target, &p->pos);
    } else if (t < 0.0f) {
        FromPoint(&p->pos, &left->points[i]);
        ToTarget(d, target, &p->pos);
    } else {
        Along(&p->pos, &left->points[i], &c->dir, t);
    }
}

void func_0335C8(Path *p, Vec4 *target)
{
    Vec2 d;
    Edge *left;
    Edge *right;
    short i;
    unsigned char j;

    p->pos.x = p->last.x;
    p->pos.y = p->last.y;
    d.x = target->x - p->last.x;
    d.y = target->z - p->last.y;
    left = p->left;
    right = p->right;
    if (p->current < p->index) {
        for (i = p->index; i > p->current; i--) {
            Cross(p, left, right, target, &d, i);
        }
    } else if (p->index < p->current) {
        for (j = p->index + 1; j <= p->current; j++) {
            Cross(p, left, right, target, &d, j);
        }
    }
}
