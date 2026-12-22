/* RAC5 role
 * Symbol: func_00CE10
 * Name: TestSweepAgainstShapes
 * Kind: descriptive
 * Subsystem: Collision / Queries
 * Confidence: high
 * Behavior: Tests a sweep against each shape in an array of 40-byte records.
 *   It takes the scale of the object from the length of the first matrix row.
 *   For a box (kind 5) it transforms the center by the matrix, subtracts the
 *   sweep start, normalizes the three axes, scales the half sizes and calls
 *   func_00EDC0; for a sphere (kind 0) it does the same with the center and
 *   radius and calls func_00FEB0. Kind 4 and all other kinds are skipped. It
 *   returns nothing.
 * Evidence: func_0FE030 is the accepted VEC_MulMat4Vec3 and the caller
 *   LEVEL_01:0x00D308 passes the shape array, count and matrix of each nearby
 *   object. The sweep start is at 0x18 of the second argument. The geometry of
 *   kind 4 is not known.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x00CE10; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x00CE10 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Mat4;

typedef struct {
    int kind_00;
    Vec3 center_04;
    int w_10;
    Vec3 size_14;
    char pad_20[8];
} Shape;

typedef struct {
    char pad_00[0x18];
    Vec3 start_18;
} Sweep;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 center;
    Vec3 size;
} Box;

typedef struct {
    Vec3 center;
    float radius;
} Sphere;

extern float sqrtf(float x);
extern void func_00EDC0(void *query, Sweep *sweep, Box *box);
extern void func_00FEB0(void *query, Sweep *sweep, Sphere *sphere);
extern void func_0FE030(Vec3 *dst, Mat4 *mat, Vec3 *v);

static __inline__ float Length(Vec3 *v)
{
    float sq = v->x * v->x + v->y * v->y + v->z * v->z;

    return sqrtf(sq);
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, Vec3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void TestBox(void *query, Sweep *sweep, Shape *s, Mat4 *mat, float scale)
{
    Box box;
    float inv = 1.0f / scale;

    func_0FE030(&box.center, mat, &s->center_04);
    Sub(&box.center, &box.center, &sweep->start_18);
    Scale(&box.right, (Vec3 *)&mat->right, inv);
    Scale(&box.up, (Vec3 *)&mat->up, inv);
    Scale(&box.forward, (Vec3 *)&mat->forward, inv);
    Scale(&box.size, &s->size_14, scale);
    func_00EDC0(query, sweep, &box);
}

static __inline__ void TestSphere(void *query, Sweep *sweep, Shape *s, Mat4 *mat, float scale)
{
    Sphere sphere;

    func_0FE030(&sphere.center, mat, &s->center_04);
    Sub(&sphere.center, &sphere.center, &sweep->start_18);
    sphere.radius = s->size_14.x * scale;
    func_00FEB0(query, sweep, &sphere);
}

void func_00CE10(void *query, Sweep *sweep, Shape *shapes, int count, Mat4 *mat)
{
    float scale = Length((Vec3 *)&mat->right);
    Shape *end = shapes + count;

    for (; shapes != end; shapes++) {
        switch (shapes->kind_00) {
        case 5:
            TestBox(query, sweep, shapes, mat, scale);
            break;
        case 0:
            TestSphere(query, sweep, shapes, mat, scale);
            break;
        case 4:
            break;
        }
    }
}
