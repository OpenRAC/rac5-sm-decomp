/* RAC5 role
 * Symbol: func_0FFF00
 * Name: TestSphereAgainstPartBox
 * Kind: descriptive
 * Subsystem: Collision / Sphere test
 * Confidence: medium
 * Behavior: Builds the center and half extents of the box in D_002ED174,
 *   transforms the center with the frame that starts 0x180 bytes before the
 *   part and tests the sphere given by point and radius against the oriented
 *   box. When that passes it returns the result of the sphere test against the
 *   triangles of the box, otherwise 0. The contact values of the second test
 *   stay in locals.
 * Evidence: func_0E18B0 tests a point within a distance of an oriented box
 *   and func_0D7930 finds a sphere contact against transformed triangles.
 *   LEVEL_15_0F9268 has the same steps with a box taken from the frame record.
 *   Which class the part belongs to is not established; the body is only
 *   referenced through a pointer.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FFF00, LEVEL_21.REL + 0x0FFF00; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FFF00 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Box {
    char pad_00[0x34];
    Vec3 low;
    Vec3 high;
} Box;

typedef struct Frame {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Frame;

extern Box *D_002ED174;

extern void func_0EABF0(Vec3 *out, const Frame *frame, const Vec3 *point);
extern int func_0E18B0(float squared, const Vec3 *point, const Vec3 *center, const Vec3 *extent, const Vec3 *x, const Vec3 *y, const Vec3 *z, float scale);
extern unsigned char func_0D7930(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Vec3 *surface_out,
                                 const Vec3 *center, float radius, Box *box, const Frame *frame, unsigned int excluded);

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Middle(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    Set(d, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void TransformPoint(Vec3 *out, const Frame *frame, const Vec3 *point)
{
    func_0EABF0(out, frame, point);
}

static __inline__ unsigned char ReachesBox(float squared, const Vec3 *point, const Vec3 *center, const Vec3 *extent, const Frame *frame, float scale)
{
    return func_0E18B0(squared, point, center, extent, &frame->right, &frame->up, &frame->forward, scale);
}

/* The part is embedded in an object whose frame starts 0x180 bytes before it. */
unsigned char func_0FFF00(char *part, const Vec3 *point, float radius)
{
    const Frame *frame = (const Frame *)(part - 0x180);
    Box *box = D_002ED174;
    Vec3 center;
    Vec3 extent;
    Vec3 world;
    float depth;
    float squared;
    float scale;
    int touched;

    squared = radius * radius;
    scale = LengthSquared(&frame->forward);
    Middle(&center, &box->low, &box->high);
    Subtract(&extent, &center, &box->low);
    TransformPoint(&world, frame, &center);
    if (!ReachesBox(squared, point, &world, &extent, frame, scale)) {
        touched = 0;
    } else {
        touched = func_0D7930(&depth, &center, &extent, &world, point, radius, box, frame, 0);
    }
    return touched;
}
