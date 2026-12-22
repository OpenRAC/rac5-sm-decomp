/* RAC5 role
 * Symbol: func_10ADC0
 * Name: IsPointAboveMesh
 * Kind: descriptive
 * Subsystem: Collision / Mesh queries
 * Confidence: medium
 * Behavior: Tells whether a point that moves straight down in world space by
 *   at most a given distance hits a mesh placed by a scaled frame. It tests
 *   the bounding box of the mesh first, brings the point into mesh space, and
 *   checks every face that is not parallel to the direction: the hit must lie
 *   within the distance and inside the three edge planes. A shorter loop is
 *   used when the up axis of the frame is vertical. Returns 1 at the first hit
 *   and 0 without one.
 * Evidence: The body has the steps of the solved mesh query at 0x1152E0
 *   without its outputs. func_1128E8 receives the box center, extent and the
 *   three axes, func_11C388 is the accepted matrix by vector product, and the
 *   direction is made of the negated second components of the three axes.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x10ADC0; 11 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x10ADC0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Plane {
    Vec3 normal;
    float distance;
} Plane;

typedef struct Face {
    char pad_00[8];
    Plane plane;
    Plane edges[3];
    int surface;
} Face;

typedef struct Mesh {
    char pad_00[4];
    int count;
    char pad_08[4];
    Face *faces;
    char pad_10[0x24];
    Vec3 low;
    Vec3 high;
} Mesh;

typedef struct Frame {
    Vec3 right;
    float pad_0C;
    Vec3 up;
    float pad_1C;
    Vec3 forward;
    float pad_2C;
    Vec3 pos;
    float pad_3C;
} Frame;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern float fabsf(float x);
extern float sqrtf(float x);
extern void func_11C388(Vec3 *out, const Frame *frame, const Vec3 *in);
extern int func_1128E8(float *result, const Vec3 *pos, float best, const Vec3 *center, const Vec3 *extent,
                       const Vec3 *right, const Vec3 *up, const Vec3 *forward, float scale);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Middle(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x * 0.5f;
    out->y = y * 0.5f;
    out->z = z * 0.5f;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return fabsf(a - b) < tolerance;
}

static __inline__ float EdgeDistance(const Face *face, int edge, float x, float y, float z)
{
    return x * face->edges[edge].normal.x + y * face->edges[edge].normal.y + z * face->edges[edge].normal.z
           + face->edges[edge].distance;
}

static __inline__ float NormalDot(const Face *face, float x, float y, float z)
{
    return x * face->plane.normal.x + y * face->plane.normal.y + z * face->plane.normal.z;
}

static __inline__ float FaceDistance(const Face *face, float x, float y, float z)
{
    return NormalDot(face, x, y, z) + face->plane.distance;
}

int func_10ADC0(const Vec3 *pos, const Mesh *mesh, const Frame *frame, float limit)
{
    Vec4 center;
    Vec4 localCenter;
    Vec4 extent;
    Vec4 offset;
    float boxTime;
    float lengthSquared;
    float length;
    float inverse;
    float inverseSquared;
    float half;
    float x;
    float y;
    float z;
    const Face *face;
    const Face *end;

    lengthSquared = Dot(&frame->right, &frame->right);
    Middle((Vec3 *)&center, &mesh->low, &mesh->high);
    func_11C388((Vec3 *)&localCenter, frame, (Vec3 *)&center);
    Sub((Vec3 *)&extent, (Vec3 *)&center, &mesh->low);
    if (!(func_1128E8(&boxTime, pos, limit, (Vec3 *)&localCenter, (Vec3 *)&extent, &frame->right,
                      &frame->up, &frame->forward, lengthSquared) & 0xFF))
        return 0;
    length = sqrtf(lengthSquared);
    inverse = 1.0f / length;
    inverseSquared = inverse * inverse;
    Sub((Vec3 *)&offset, pos, &frame->pos);
    x = Dot((Vec3 *)&offset, &frame->right) * inverseSquared;
    y = Dot((Vec3 *)&offset, &frame->up) * inverseSquared;
    z = Dot((Vec3 *)&offset, &frame->forward) * inverseSquared;
    half = limit * inverse * 0.5f;
    face = mesh->faces;
    end = face + mesh->count;
    if (IsNear(frame->up.y, length, 0.001f) & 0xFF) {
        for (; face != end; face++) {
            float slope = face->plane.normal.y;
            float height;
            float below;

            if (fabsf(slope) < 0.00048828125f)
                continue;
            height = FaceDistance(face, x, y, z);
            height = height / slope;
            if (fabsf(height - half) > half)
                continue;
            below = y - height;
            if (EdgeDistance(face, 0, x, below, z) > 0.0f)
                continue;
            if (EdgeDistance(face, 1, x, below, z) > 0.0f)
                continue;
            if (EdgeDistance(face, 2, x, below, z) > 0.0f)
                continue;
            return 1;
        }
    } else {
        float s = -inverse;
        float dx = s * frame->right.y;
        float dy = s * frame->up.y;
        float dz = s * frame->forward.y;

        for (; face != end; face++) {
            float speed = NormalDot(face, dx, dy, dz);
            float height;
            float px;
            float py;
            float pz;

            if (fabsf(speed) < 0.00048828125f)
                continue;
            height = FaceDistance(face, x, y, z);
            height = -height / speed;
            if (fabsf(height - half) > half)
                continue;
            px = x + height * dx;
            py = y + height * dy;
            pz = z + height * dz;
            if (EdgeDistance(face, 0, px, py, pz) > 0.0f)
                continue;
            if (EdgeDistance(face, 1, px, py, pz) > 0.0f)
                continue;
            if (EdgeDistance(face, 2, px, py, pz) > 0.0f)
                continue;
            return 1;
        }
    }
    return 0;
}
