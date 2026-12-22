/* RAC5 role
 * Symbol: func_02F620
 * Name: FindPathSegment
 * Kind: descriptive
 * Subsystem: Path following / Segment search
 * Confidence: high
 * Behavior: Finds the path segment for a point, starting from a given index.
 *   When the point has crossed the start line of that segment it walks forward
 *   while the next line is crossed too; otherwise it walks back until it finds
 *   a crossed line and returns 0 when there is none. If only the next line is
 *   crossed it hands over to the general search.
 * Evidence: Uses the point and direction tables of the path and func_0306D8
 *   as the general search. The unit of the direction values is not needed for
 *   the test and is not confirmed.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x02F620; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x02F620 */
typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    float a[4];
    float dir[2];
} Segment;

typedef struct {
    char pad_00[4];
    Point *pts;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad_00[0x18];
    Path *path;
    char pad_1C[0xC];
    Segment *segs;
} Obj;

extern unsigned char func_0306D8(Obj *o, float *pt, unsigned char index, char *wrapped);

static __inline__ float Cross(float *d, float *n)
{
    return d[1] * n[0] - d[0] * n[1];
}
static __inline__ int Side(float *p, Point *q, Segment *s)
{
    float d[2];

    d[0] = p[0] - q->x;
    d[1] = p[2] - q->z;
    return Cross(d, s->dir) < 0.0f;
}

unsigned char func_02F620(Obj *o, float *p, unsigned char idx)
{
    Path *path = o->path;
    unsigned char i = idx;
    Segment *seg = &o->segs[i];

    if ((unsigned char)Side(p, &path->pts[i], seg)) {
        while (i < path->count - 2) {
            Segment *next = &o->segs[i + 1];

            if (!(unsigned char)Side(p, &path->pts[i + 1], next))
                break;
            i++;
        }
        return i;
    }
    if (i < path->count - 2 && (unsigned char)Side(p, &path->pts[i + 1], &o->segs[i + 1]))
        return func_0306D8(o, p, i, 0);
    if (idx != 0) {
        for (i = idx - 1; i != 0; i--)
            if ((unsigned char)Side(p, &path->pts[i], &o->segs[i]))
                break;
        return i;
    }
    return 0;
}
