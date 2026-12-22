/* RAC5 role
 * Symbol: func_19C740
 * Name: SegmentCrossesDoorway
 * Kind: descriptive
 * Subsystem: Math / Trigger test
 * Confidence: medium
 * Behavior: Intersects the segment from start to end with the plane through
 *   the frame's origin along its normal. Returns 0 when the segment is
 *   parallel to the plane or meets it outside its ends. The hit point is taken
 *   relative to the origin, and the result is 1 when its vertical offset is
 *   within 0.75 of 2.0 and its projection on the side axis is within 1.5, else
 *   0.
 * Evidence: The frame is the 4 by 4 matrix layout with the normal in the
 *   third row and the origin in the fourth. The 3 by 1.5 opening centred 2
 *   units above the origin suggests a doorway; that use is inferred, no caller
 *   was examined.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x19C740, LEVEL_08.REL + 0x1BD470; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_04.REL:0x19C740 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 side;
    float w0;
    Vec3 up;
    float w1;
    Vec3 normal;
    float w2;
    Vec3 origin;
    float w3;
} Frame;

#define ABS(v) __builtin_fabsf(v)

static __inline__ int Small(float x)
{
    int r = 1;

    if (!(ABS(x) <= 1.0e-5f))
        r = 0;
    return r;
}

static __inline__ void Sub3(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled3(Vec3 *r, Vec3 *a, Vec3 *b, float k)
{
    r->x = a->x + b->x * k;
    r->y = a->y + b->y * k;
    r->z = a->z + b->z * k;
}

int func_19C740(Frame *frame, Vec3 *start, Vec3 *end)
{
    Vec3 *normal = &frame->normal;
    Vec3 direction;
    Vec3 hit;
    float plane;
    float height;
    float slope;
    float t;
    unsigned char parallel;

    plane = Dot(&frame->origin, normal);
    Sub3(&direction, end, start);
    slope = Dot(&direction, normal);
    parallel = Small(slope);
    if (parallel)
        return 0;
    height = Dot(start, normal);
    t = (plane - height) / slope;
    if (t < 0.0f)
        return 0;
    if (1.0f < t)
        return 0;
    AddScaled3(&hit, start, &direction, t);
    Sub3(&hit, &hit, &frame->origin);
    if (0.75f < ABS(hit.y - 2.0f))
        return 0;
    return ABS(Dot(&hit, &frame->side)) < 1.5f;
}
