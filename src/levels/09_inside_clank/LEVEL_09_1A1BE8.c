/* RAC5 role
 * Symbol: func_1A1BE8
 * Name: BuildSpiralBetweenPoints
 * Kind: descriptive
 * Subsystem: Effects / Spiral beam
 * Confidence: high
 * Behavior: Sets up a spiral group between two points with a color, a
 *   settings record and a scale, and adds 32 joints, or 64 when the dense flag
 *   is set, at evenly spaced fractions of the length. The dense form reaches
 *   fraction 1 at its last joint.
 * Evidence: func_1D3B38 has the original name Spiral_EmitJoint with a
 *   Spiral_Group and a Spiral_Point. An accepted beam function builds two
 *   spirals with it. The vector between the two points is computed but not
 *   used here.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1A1BE8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1A1BE8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    float fraction;
    int bits;
} Point;

typedef struct {
    char pad00[0x14];
    const Vec3 *start;
    const Vec3 *end;
    float length;
    float angle;
    float scale;
    unsigned int color;
    void *configuration;
    char pad30[4];
    int dense;
} Group;

extern int D_001F2A2C;
extern void func_1D3B18(void *group, void *resource);
extern void func_1D3B38(Group *group, const Point *point, int join);

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Fraction(int i, int count, int closed)
{
    if (closed) {
        return (float)i / ((float)count - 1.0f);
    }
    return (float)i / (float)count;
}

static __inline__ Point MakePoint(float fraction)
{
    Point point;

    point.fraction = fraction;
    return point;
}

void func_1A1BE8(Group *group, const Vec3 *start, const Vec3 *end, unsigned int color, void *configuration, float scale, int dense)
{
    int count;
    int i;
    Vec3 delta;
    Point point;

    func_1D3B18(group, (void *)D_001F2A2C);
    count = dense ? 64 : 32;
    group->color = color;
    group->angle = 3.1415927f;
    group->scale = scale;
    group->configuration = configuration;
    group->start = start;
    group->end = end;
    group->length = 0.0f;
    group->dense = dense;
    Subtract(&delta, end, start);
    for (i = 0; i < count; i++) {
        point = MakePoint(Fraction(i, count, dense));
        func_1D3B38(group, &point, 0);
    }
}
