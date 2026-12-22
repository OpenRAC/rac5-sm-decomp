/* RAC5 role
 * Symbol: func_033C80
 * Name: AttachPathPairCursor
 * Kind: descriptive
 * Subsystem: Moby / Path pairs
 * Confidence: medium
 * Behavior: Stores the edge array in a cursor and turns the offsets of its
 *   two paths and of its anchor into addresses. Returns 0 when a path is
 *   missing, when the two paths have different point counts or when there are
 *   more segments than the given capacity. Otherwise it writes for each
 *   segment the offset between the two paths and the normalized directions
 *   along both in the horizontal plane, asks func_034880 for the start result,
 *   sets the mode to 2 and returns 1.
 * Evidence: D_0021BD54 is the base that is added to the three stored
 *   offsets. The points are 16-byte vectors and only x and z are used; an edge
 *   record has 24 bytes. The caller at 0x168B80 passes an object and a buffer
 *   from its state. What the anchor stands for and what func_034880 reports is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x033C80; one complete USA placement
 */

/* LEVEL_02.REL:0x033C80 */
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float z;
} Flat;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x40];
    int used;
} Anchor;

typedef struct {
    Flat along_a;
    Flat along_b;
    Flat offset;
} Edge;

typedef struct {
    char pad00[0x18];
    Path *a;
    Path *b;
    char pad20[8];
    Edge *edges;
    unsigned char result;
    char pad2D;
    unsigned char mode;
    char pad2F;
    Anchor *anchor;
} Cursor;

typedef struct {
    char pad00[0x30];
    char pos[12];
} Object;

extern int D_0021BD54;

extern int func_034880(char *item, char *other, char *last);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SubFlat(Flat *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->z = a->z - b->z;
}

static __inline__ void NormalizeFlat(Flat *d)
{
    float one = 1.0f;
    float len = d->x * d->x + d->z * d->z;

    if (len < 2.384185791015625e-07f)
        return;
    len = one / Sqrt(len);
    d->x = len * d->x;
    d->z = len * d->z;
}

static __inline__ int Relocate(void **p)
{
    if (*p == 0)
        return 0;
    *p = (void *)(D_0021BD54 + (int)*p);
    return 1;
}

int func_033C80(Cursor *cursor, Object *object, Edge *edges, unsigned char capacity)
{
    Path *a;
    Path *b;
    Anchor *anchor;
    unsigned int i;

    cursor->edges = edges;
    if (!Relocate((void **)&cursor->a))
        return 0;
    if (!Relocate((void **)&cursor->b))
        return 0;
    if (cursor->anchor != 0) {
        anchor = (Anchor *)(D_0021BD54 + (int)cursor->anchor);
        if (anchor->used == 0)
            cursor->anchor = 0;
        else
            cursor->anchor = anchor;
    }
    a = cursor->a;
    b = cursor->b;
    if (a->count != b->count)
        return 0;
    if (capacity + 1u < a->count)
        return 0;
    for (i = 0; i < a->count - 1u; i++) {
        Edge *edge = &edges[i];

        SubFlat(&edge->offset, &b->points[i], &a->points[i]);
        SubFlat(&edge->along_a, &a->points[i + 1], &a->points[i]);
        NormalizeFlat(&edge->along_a);
        SubFlat(&edge->along_b, &b->points[i + 1], &b->points[i]);
        NormalizeFlat(&edge->along_b);
    }
    cursor->result = func_034880((char *)cursor, object->pos, 0);
    cursor->mode = 2;
    return 1;
}
