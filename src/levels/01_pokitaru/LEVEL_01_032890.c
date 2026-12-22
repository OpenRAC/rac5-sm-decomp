/* RAC5 role
 * Symbol: func_032890
 * Name: ClampToTrackSegment
 * Kind: descriptive
 * Subsystem: Paths / Track limits
 * Confidence: high
 * Behavior: Takes the side direction stored for the next point of a track
 *   segment and measures on which side of that line the position lies. When it
 *   is beyond the line, the position is moved back onto it in the horizontal
 *   plane; otherwise the same is done at the segment's own point, in the other
 *   sense and with the unnormalized direction for the distance. It then passes
 *   the state, the position and the segment on to func_033008.
 * Evidence: The signed distances are cross products with the side vectors at
 *   0x10 of each 24-byte edge record, relative to the track points.
 *   func_033008 works on the left and right side coordinates of the same edge
 *   records.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x032890; one complete USA placement
 */

/* LEVEL_01.REL:0x032890 */
typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    char pad00[4];
    Point *points;
} Track;

typedef struct {
    float w00[4];
    Vec2 side;
} Edge;

typedef struct {
    char pad00[0x18];
    Track *track;
    char pad1C[0xC];
    Edge *edges;
} State;

extern float sqrtf(float x);
extern int func_033008(State *state, Point *pos, unsigned char segment);

static __inline__ void Between(Vec2 *d, const Point *a, const Point *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ void Normalize(Vec2 *d, const Vec2 *a)
{
    float k = 1.0f / sqrtf(a->x * a->x + a->z * a->z);

    d->x = k * a->x;
    d->z = k * a->z;
}

static __inline__ void Slide(Point *pos, const Vec2 *n, float k)
{
    pos->x += n->z * k;
    pos->z -= n->x * k;
}

static __inline__ float Cross(const Vec2 *a, const Vec2 *b)
{
    return a->z * b->x - a->x * b->z;
}

void func_032890(State *state, Point *pos, unsigned char segment)
{
    Track *track = state->track;
    Edge *edge = &state->edges[segment + 1];
    Vec2 n;
    Vec2 d;
    float c;

    Normalize(&n, &edge->side);
    Between(&d, pos, &track->points[segment + 1]);
    c = Cross(&d, &n);
    if (c < 0.0f) {
        Slide(pos, &n, c);
    } else {
        edge = &state->edges[segment];
        Normalize(&n, &edge->side);
        Between(&d, pos, &track->points[segment]);
        c = Cross(&d, &edge->side);
        if (c > 0.0f)
            Slide(pos, &n, c);
    }
    func_033008(state, pos, segment);
}
