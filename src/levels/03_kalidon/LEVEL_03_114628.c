/* RAC5 role
 * Symbol: func_114628
 * Name: SegmentHitsMesh
 * Kind: descriptive
 * Subsystem: Collision / Mesh queries
 * Confidence: high
 * Behavior: Tells whether a line of a given length starting at a point hits
 *   any face of a transformed collision mesh. It first tests the line against
 *   the mesh's transformed bounding box. Then it moves the line into mesh
 *   space, divides out the uniform scale, and for each face computes the
 *   distance to the face plane and rejects faces that are nearly parallel, out
 *   of range or missed according to the three edge planes. The first hit
 *   returns 1.
 * Evidence: func_11A270 receives the transformed center and the half extent
 *   of the box from min and max, slope and distance are the plane equation
 *   applied to the line's direction and start, and the three edges are tested
 *   with the hit point px, py and pz.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x114628; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x114628 */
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
    Vec4 position;
} Transform;

typedef struct {
    unsigned short vertices[4];
    Vec4 plane;
    Vec4 edges[3];
    unsigned short flags;
    unsigned short surface;
} Face;

typedef struct {
    char pad_00[4];
    int faceCount;
    Vec3 *vertices;
    Face *faces;
    char pad_10[0x24];
    Vec3 min;
    Vec3 max;
} Mesh;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_124060(Vec3 *out, Transform *m, Vec3 *v);
extern int func_11A270(float *hit, Vec3 *start, Vec3 *direction, float length, Vec3 *center, Vec3 *extent,
                       Vec4 *right, Vec4 *up, Vec4 *forward, float scaleSq);

static __inline__ void SetXYZ(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Center(Vec3 *out, Vec3 *a, Vec3 *b)
{
    float x;
    float y;
    float z;

    x = (a->x + b->x) * 0.5f;
    y = (a->y + b->y) * 0.5f;
    z = (a->z + b->z) * 0.5f;
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Dot(Vec3 *a, Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

int func_114628(Vec3 *start, Vec3 *direction, Mesh *mesh, Transform *m, float length)
{
    Vec3 middle;
    Vec3 center;
    Vec3 extent;
    Vec3 delta;
    float hit;
    float scaleSq;
    float inverse;
    float inverseSq;
    float half;
    float ox;
    float oy;
    float oz;
    float dx;
    float dy;
    float dz;
    Face *face;
    Face *end;

    scaleSq = LengthSq(&m->right);
    Center(&middle, &mesh->min, &mesh->max);
    func_124060(&center, m, &middle);
    Sub(&extent, &middle, &mesh->min);
    if ((unsigned char)func_11A270(&hit, start, direction, length, &center, &extent, &m->right, &m->up, &m->forward,
                                   scaleSq) == 0) {
        return 0;
    }
    inverse = 1.0f / sqrtf(scaleSq);
    inverseSq = inverse * inverse;
    Sub(&delta, start, (Vec3 *)&m->position);
    ox = Dot(&delta, &m->right) * inverseSq;
    oy = Dot(&delta, &m->up) * inverseSq;
    oz = Dot(&delta, &m->forward) * inverseSq;
    dx = Dot(direction, &m->right) * inverse;
    dy = Dot(direction, &m->up) * inverse;
    dz = Dot(direction, &m->forward) * inverse;
    half = length * inverse * 0.5f;
    face = mesh->faces;
    end = face + mesh->faceCount;
    for (; face != end; face++) {
        float nx = face->plane.x;
        float ny = face->plane.y;
        float nz = face->plane.z;
        float slope;
        float t;
        float distance;
        float px;
        float py;
        float pz;

        slope = dx * nx + dy * ny + dz * nz;
        if (fabsf(slope) < 0.00048828125f) {
            continue;
        }
        distance = ox * nx + oy * ny + oz * nz + face->plane.w;
        t = -distance / slope;
        if (fabsf(t - half) > half) {
            continue;
        }
        px = ox + t * dx;
        py = oy + t * dy;
        pz = oz + t * dz;
        if (px * face->edges[0].x + py * face->edges[0].y + pz * face->edges[0].z + face->edges[0].w > 0.0f) {
            continue;
        }
        if (px * face->edges[1].x + py * face->edges[1].y + pz * face->edges[1].z + face->edges[1].w > 0.0f) {
            continue;
        }
        if (px * face->edges[2].x + py * face->edges[2].y + pz * face->edges[2].z + face->edges[2].w > 0.0f) {
            continue;
        }
        return 1;
    }
    return 0;
}
