/* RAC5 role
 * Symbol: func_01BD50
 * Name: SweepSphereAgainstMesh
 * Kind: descriptive
 * Subsystem: Collision / Mesh sweep
 * Confidence: high
 * Behavior: Sweeps a sphere whose radius grows with distance along a
 *   direction against a mesh placed by a matrix. It first rejects the mesh
 *   with func_01B788 on its bounding box and returns the full length in that
 *   case. Otherwise it moves the start and direction into the unscaled mesh
 *   space, shortens the limit with func_01B8D0 for every polygon whose mask
 *   shares no bit with the given mask, stops early when the limit drops below
 *   1/2048, and returns the limit in world units.
 * Evidence: The scale is the length of the first matrix row and both the
 *   length and the radius are divided by it. func_01B788 receives the two box
 *   corners and the start and end radii, and func_01B8D0 receives a polygon of
 *   0x4C bytes and the vertex array. The meaning of the mask bits is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x01BD50; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x01BD50 */
typedef struct Polygon {
    char pad00[0x48];
    unsigned short mask;
    char pad4A[2];
} Polygon;

typedef struct Mesh {
    char pad00[4];
    int count;
    void *vertices;
    Polygon *polygons;
    char pad10[0x24];
    float min[3];
    float max[3];
} Mesh;

extern float sqrtf(float x);
extern int func_01B788(float *a0, float *a1, const float *m, const float *base, const float *dir, float p1, float p2, float p3, float p4);
extern float func_01B8D0(float *p, float *d, float max, float base, float k, void *a, void *b);

static __inline__ float Dot3(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

static __inline__ float Length3(const float *v)
{
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void AddScaled3(float *out, const float *a, const float *b, float s)
{
    out[0] = a[0] + b[0] * s;
    out[1] = a[1] + b[1] * s;
    out[2] = a[2] + b[2] * s;
}

static __inline__ void InverseRotate(float *out, const float *m, const float *v, float s)
{
    out[0] = Dot3(v, m) * s;
    out[1] = Dot3(v, m + 4) * s;
    out[2] = Dot3(v, m + 8) * s;
}

float func_01BD50(const float *start, const float *direction, Mesh *mesh, const float *matrix, unsigned int mask,
                  float length, float radius, float slope)
{
    float localDir[4];
    float offset[4];
    float localStart[4];
    float end[4];
    float delta[4];
    float scale = Length3(matrix);
    float inv = 1.0f / scale;
    float invSq = inv * inv;
    float endRadius = (radius + slope * length) * inv;
    float limit;
    Polygon *p;
    Polygon *last;
    void *vertices;

    radius = radius * inv;
    if (!func_01B788(mesh->min, mesh->max, matrix, start, direction, invSq, length, radius, endRadius))
        return length;
    limit = length * inv;
    InverseRotate(localDir, matrix, direction, inv);
    Sub3(offset, start, matrix + 12);
    InverseRotate(localStart, matrix, offset, invSq);
    p = mesh->polygons;
    vertices = mesh->vertices;
    last = p + mesh->count;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 12 of 198 words differ */
        for (; p != last; p++) {
            if (p->mask & mask)
                continue;
            AddScaled3(end, localStart, localDir, limit);
            Sub3(delta, end, localStart);
            limit = func_01B8D0(localStart, localDir, limit, radius, slope, p, vertices);
            if (limit < 0.00048828125f)
                break;
        }
    } while (0);
    return limit * scale;
}
