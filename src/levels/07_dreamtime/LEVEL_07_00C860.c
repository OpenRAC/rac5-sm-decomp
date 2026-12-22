/* RAC5 role
 * Symbol: func_00C860
 * Name: TestCapsuleAgainstGrid
 * Kind: descriptive
 * Subsystem: Collision / Capsules
 * Confidence: high
 * Behavior: Finds the triangles of a grid mesh that a capsule may touch. It
 *   turns the capsule's world box into cell ranges and walks every cell in
 *   them. Each triangle of a cell that is not marked with flag 0x10 is moved
 *   relative to the contact offset and rotated into the capsule's axes. When
 *   its bounding box there overlaps the box of the capsule, the triangle is
 *   passed to the narrow test.
 * Evidence: func_1168A0 converts a box into the start, end and step of flat
 *   cell indices per axis. func_129D18 rotates a vector by the axes at the
 *   start of the capsule. The box limits use the radius at +0x40 and the
 *   length at +0x4C. func_00D858 receives the capsule, the contact record and
 *   the three points, and LEVEL_01:00CCA0 makes the same test for a mesh
 *   without a grid.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x00C860; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x00C860 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x40];
    float radius;
    char pad_44[8];
    float length;
    char pad_50[0xC];
    Vec3 low;
    Vec3 high;
} Capsule;

typedef struct {
    unsigned short vertices[3];
    char pad_06[0x42];
    unsigned short flags;
    char pad_4A[2];
} Triangle;

typedef struct {
    char pad_00[8];
    Vec3 *vertices;
    Triangle *triangles;
    unsigned short *counts;
    unsigned short **lists;
} Mesh;

typedef struct {
    Vec3 points[3];
    Vec3 aligned[3];
} Work;

typedef struct {
    char pad_00[0x18];
    Vec3 offset;
} Contact;

extern float fabsf(float x);
extern int func_1168A0(int *firstZ, int *endZ, int *stepZ, int *firstY, int *endY, int *stepY, int *firstX, int *endX, Mesh *mesh, Vec3 *low, Vec3 *high);
extern void func_129D18(Vec3 *out, Capsule *matrix, Vec3 *point, int flag);
extern void func_00D858(Capsule *capsule, Contact *contact, Vec3 *points);

static __inline__ float Min(float a, float b)
{
    float difference = fabsf(b - a);

    return (a + b - difference) * 0.5f;
}

static __inline__ float Max(float a, float b)
{
    float difference = fabsf(b - a);

    return (a + b + difference) * 0.5f;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ int MissesBox(const Vec3 *p, float radius, float length)
{
    float low = -radius;
    float x0 = p[0].x;
    float y0 = p[0].y;
    float z0 = p[0].z;
    float x1 = p[1].x;
    float y1 = p[1].y;
    float z1 = p[1].z;
    float x2 = p[2].x;
    float y2 = p[2].y;
    float z2 = p[2].z;
    float low_x = Min(x0, Min(x1, x2));
    float low_y = Min(y0, Min(y1, y2));
    float low_z = Min(z0, Min(z1, z2));
    float high_x = Max(x0, Max(x1, x2));
    float high_y = Max(y0, Max(y1, y2));
    float high_z = Max(z0, Max(z1, z2));

    return low_x > radius || high_x < low || low_y > radius || high_y < low || low_z > length + radius || high_z < low;
}

static __inline__ void TestTriangle(Capsule *capsule, Contact *contact, Vec3 *points)
{
    func_00D858(capsule, contact, points);
}

void func_00C860(Capsule *capsule, Contact *contact, Mesh *mesh)
{
    int firstZ, endZ, stepZ, firstY, endY, stepY, firstX, endX;
    Vec3 *vertices;
    Triangle *triangles;
    int x, y, z;

    if (!func_1168A0(&firstZ, &endZ, &stepZ, &firstY, &endY, &stepY, &firstX, &endX, mesh, &capsule->low, &capsule->high))
        return;
    vertices = mesh->vertices;
    triangles = mesh->triangles;
    for (z = firstZ; z != endZ; z += stepZ) {
        for (y = firstY; y != endY; y += stepY) {
            unsigned short *counts = &mesh->counts[z + y];
            unsigned short **lists = &mesh->lists[z + y];

            for (x = firstX; x != endX; x++) {
                int count = counts[x];
                unsigned short *index = lists[x];
                int i;

                for (i = 0; i < count; i++) {
                    Work work;
                    Triangle *triangle = &triangles[index[i]];

                    if (triangle->flags & 0x10)
                        continue;
                    Sub(&work.points[0], &vertices[triangle->vertices[0]], &contact->offset);
                    Sub(&work.points[1], &vertices[triangle->vertices[1]], &contact->offset);
                    Sub(&work.points[2], &vertices[triangle->vertices[2]], &contact->offset);
                    func_129D18(&work.aligned[0], capsule, &work.points[0], 0);
                    func_129D18(&work.aligned[1], capsule, &work.points[1], 0);
                    func_129D18(&work.aligned[2], capsule, &work.points[2], 0);
                    if (!(unsigned char)MissesBox(work.aligned, capsule->radius, capsule->length))
                        TestTriangle(capsule, contact, work.points);
                }
            }
        }
    }
}
