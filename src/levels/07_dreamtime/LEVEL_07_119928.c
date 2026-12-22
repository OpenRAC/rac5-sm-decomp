/* RAC5 role
 * Symbol: func_119928
 * Name: IntersectRayMesh
 * Kind: descriptive
 * Subsystem: Collision
 * Confidence: high
 * Behavior: Finds where a ray first meets the triangles of a collision mesh
 *   that is placed with a scaled matrix. The bounding box of the mesh is
 *   tested first. Then the ray is turned into mesh space and every triangle is
 *   checked whose flags do not touch the ignore mask: the ray must cross its
 *   plane within the current limit and the point must lie inside its three
 *   edge planes. Each hit shortens the limit, so the nearest one wins. On a
 *   hit it returns 1 and stores the distance, the normal in world space and
 *   the surface data of the triangle; otherwise it returns 0.
 * Evidence: func_128E80 moves the box center to world space, func_11F150 is
 *   the box test and func_128D48 turns the normal. A triangle record holds
 *   four planes of a normal and a distance, which are used as one face plane
 *   and three edge planes.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x119928; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x119928 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[8];
    Vec3 normal_08;
    float dist_14;
    Vec3 edge_18;
    float dist_24;
    Vec3 edge_28;
    float dist_34;
    Vec3 edge_38;
    float dist_44;
    unsigned short flags_48;
    unsigned short kind_4A;
} Face;

typedef struct {
    char pad_00[4];
    int count_04;
    char pad_08[4];
    Face *faces_0C;
    char pad_10[0x34 - 0x10];
    Vec3 low_34;
    Vec3 high_40;
} Mesh;

typedef struct {
    Vec3 x_00;
    float w_0C;
    Vec3 y_10;
    float w_1C;
    Vec3 z_20;
    float w_2C;
    Vec3 pos_30;
    float w_3C;
} Matrix;

typedef struct {
    char b[4];
} Tag;

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_128E80(Vec3 *d, const Matrix *m, const Vec3 *v);
extern void func_128D48(Vec3 *d, const Matrix *m, const Vec3 *v);
extern int func_11F150(float *out, const Vec3 *from, const Vec3 *dir, const Vec3 *center, float limit, const Vec3 *extent, const Vec3 *axis_x, const Vec3 *axis_y, const Vec3 *axis_z, float scale);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Dot3(float x, float y, float z, float nx, float ny, float nz)
{
    return x * nx + y * ny + z * nz;
}

static __inline__ float Plane(const Face *f, float x, float y, float z)
{
    return Dot3(x, y, z, f->normal_08.x, f->normal_08.y, f->normal_08.z) + f->dist_14;
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Middle(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    Set(d, (a->x + b->x) * 0.5f, (a->y + b->y) * 0.5f, (a->z + b->z) * 0.5f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int Report(float *distance, Vec3 *normal, Tag *tag, const Face *found, const Matrix *m, float best, float size, float inv)
{
    if (found == 0)
        return 0;
    *distance = best * size;
    func_128D48(normal, m, &found->normal_08);
    Set(normal, normal->x * inv, normal->y * inv, normal->z * inv);
    *tag = *(const Tag *)&found->flags_48;
    return 1;
}

int func_119928(float *distance, Vec3 *normal, Tag *tag, const Vec3 *from, const Vec3 *dir, const Mesh *mesh, const Matrix *m, unsigned int mask, float limit)
{
    Vec3 center;
    Vec3 world_center;
    Vec3 extent;
    Vec3 rel;
    float unused;
    float size2;
    float size;
    float inv;
    float inv2;
    float sx, sy, sz;
    float dx, dy, dz;
    float best;
    float half;
    const Face *face;
    const Face *end;
    const Face *found;

    size2 = Dot(&m->x_00, &m->x_00);
    Middle(&center, &mesh->low_34, &mesh->high_40);
    func_128E80(&world_center, m, &center);
    Subtract(&extent, &center, &mesh->low_34);
    if (!(unsigned char)func_11F150(&unused, from, dir, &world_center, limit, &extent, &m->x_00, &m->y_10, &m->z_20, size2))
        return 0;
    size = Sqrt(size2);
    Subtract(&rel, from, &m->pos_30);
    inv = 1.0f / size;
    inv2 = inv * inv;
    sx = Dot(&rel, &m->x_00) * inv2;
    sy = Dot(&rel, &m->y_10) * inv2;
    sz = Dot(&rel, &m->z_20) * inv2;
    dx = Dot(dir, &m->x_00) * inv;
    dy = Dot(dir, &m->y_10) * inv;
    dz = Dot(dir, &m->z_20) * inv;
    best = limit * inv;
    half = best * 0.5f;
    found = 0;
    face = mesh->faces_0C;
    end = face + mesh->count_04;
    for (; face != end; face++) {
        float slope;
        float t;
        float x, y, z;

        if (face->flags_48 & mask)
            continue;
        slope = Dot3(dx, dy, dz, face->normal_08.x, face->normal_08.y, face->normal_08.z);
        if (fabsf(slope) < 0.00048828125f)
            continue;
        t = -Plane(face, sx, sy, sz) / slope;
        if (fabsf(t - half) > half)
            continue;
        x = sx + t * dx;
        y = sy + t * dy;
        z = sz + t * dz;
        if (Dot3(x, y, z, face->edge_18.x, face->edge_18.y, face->edge_18.z) + face->dist_24 > 0.0f)
            continue;
        if (Dot3(x, y, z, face->edge_28.x, face->edge_28.y, face->edge_28.z) + face->dist_34 > 0.0f)
            continue;
        if (Dot3(x, y, z, face->edge_38.x, face->edge_38.y, face->edge_38.z) + face->dist_44 > 0.0f)
            continue;
        best = t;
        half = best * 0.5f;
        found = face;
    }
    return Report(distance, normal, tag, found, m, best, size, inv);
}
