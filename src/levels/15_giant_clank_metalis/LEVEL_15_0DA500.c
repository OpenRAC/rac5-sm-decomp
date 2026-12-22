/* RAC5 role
 * Symbol: func_0DA500
 * Name: RaycastMeshFaces
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: high
 * Behavior: Casts a ray of limited length against the triangles of a mesh
 *   placed in the world by a rotation, a uniform scale and a position. The
 *   bounding box of the mesh is tested first. The ray is then brought into
 *   mesh space and tested against every face: faces whose mask shares a bit
 *   with the given mask, faces nearly parallel to the ray, hits outside the
 *   current range and points outside one of the three edge planes are skipped.
 *   The nearest hit gives the distance in world units, the face normal turned
 *   into world space, and the four-byte tag of the face; the function returns
 *   1, or 0 without a hit.
 * Evidence: func_0DFDE0 is the accepted ray against oriented box test,
 *   func_0EABF0 and func_0EA938 are VEC_MulMat4Vec3 and VEC_MulMat3Vec3. Each
 *   0x4C-byte face holds a plane, three edge planes and a tag; accepted
 *   callers pass the length of a motion as the limit and a mesh with its
 *   transform.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DA500, LEVEL_21.REL + 0x0DA500; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DA500 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Plane;

typedef struct {
    Vec3 row[3];
    Vec3 pos;
} Transform;

typedef struct {
    unsigned short mask;
    unsigned short surface;
} Tag;

typedef struct {
    char pad00[8];
    Vec3 normal;
    float offset;
    Plane edges[3];
    Tag tag;
} Face;

typedef struct {
    int f00;
    int count;
    int f08;
    Face *faces;
    char pad10[0x24];
    Vec3 low;
    Vec3 high;
} Mesh;

extern float sqrtf(float x);
extern int func_0DFDE0(float *out, const Vec3 *origin, const Vec3 *direction, float limit, const Vec3 *center, const Vec3 *extent, const Vec3 *axisX, const Vec3 *axisY, const Vec3 *axisZ, float scale);
extern void func_0EA938(Vec3 *out, const Transform *m, const Vec3 *v);
extern void func_0EABF0(Vec3 *out, const Transform *m, const Vec3 *v);

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Sub(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Middle(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    float x = (a->x + b->x) * 0.5f;
    float y = (a->y + b->y) * 0.5f;
    float z = (a->z + b->z) * 0.5f;

    d->x = x;
    d->y = y;
    d->z = z;
}

static inline float Slope(const Face *face, float x, float y, float z)
{
    return x * face->normal.x + y * face->normal.y + z * face->normal.z;
}

static inline float Height(const Face *face, float x, float y, float z)
{
    return x * face->normal.x + y * face->normal.y + z * face->normal.z + face->offset;
}

static inline float Sqrt(float v)
{
    return sqrtf(v);
}

int func_0DA500(float *outDistance, Vec3 *outNormal, Tag *outTag, const Vec3 *origin, const Vec3 *direction, const Mesh *mesh, const Transform *place, unsigned int mask, float limit)
{
    Vec3 center;
    Vec3 worldCenter;
    Vec3 extent;
    Vec3 relative;
    float boxDistance;
    float scaleSq, scale, inv, invSq;
    float dx, dy, dz;
    float ox, oy, oz;
    float best, half;
    const Face *face;
    const Face *end;
    const Face *hit;

    scaleSq = Dot(&place->row[0], &place->row[0]);
    Middle(&center, &mesh->low, &mesh->high);
    func_0EABF0(&worldCenter, place, &center);
    Sub(&extent, &center, &mesh->low);
    if (!(unsigned char)func_0DFDE0(&boxDistance, origin, direction, limit, &worldCenter, &extent, &place->row[0], &place->row[1], &place->row[2], scaleSq))
        return 0;
    scale = Sqrt(scaleSq);
    inv = 1.0f / scale;
    Sub(&relative, origin, &place->pos);
    invSq = inv * inv;
    ox = Dot(&relative, &place->row[0]) * invSq;
    oy = Dot(&relative, &place->row[1]) * invSq;
    oz = Dot(&relative, &place->row[2]) * invSq;
    dx = Dot(direction, &place->row[0]) * inv;
    dy = Dot(direction, &place->row[1]) * inv;
    dz = Dot(direction, &place->row[2]) * inv;
    best = limit * inv;
    half = best * 0.5f;
    hit = 0;
    face = mesh->faces;
    end = face + mesh->count;
    for (; face != end; face++) {
        float slope, height, t, px, py, pz;

        if (face->tag.mask & mask)
            continue;
        slope = Slope(face, dx, dy, dz);
        if (__builtin_fabsf(slope) < 0.00048828125f)
            continue;
        height = Height(face, ox, oy, oz);
        t = -height / slope;
        if (__builtin_fabsf(t - half) > half)
            continue;
        px = ox + t * dx;
        py = oy + t * dy;
        pz = oz + t * dz;
        if (px * face->edges[0].x + py * face->edges[0].y + pz * face->edges[0].z + face->edges[0].w > 0.0f)
            continue;
        if (px * face->edges[1].x + py * face->edges[1].y + pz * face->edges[1].z + face->edges[1].w > 0.0f)
            continue;
        if (px * face->edges[2].x + py * face->edges[2].y + pz * face->edges[2].z + face->edges[2].w > 0.0f)
            continue;
        best = t;
        half = best * 0.5f;
        hit = face;
    }
    if (hit) {
        *outDistance = best * scale;
        func_0EA938(outNormal, place, &hit->normal);
        Scale(outNormal, inv);
        *outTag = hit->tag;
        return 1;
    }
    return 0;
}
