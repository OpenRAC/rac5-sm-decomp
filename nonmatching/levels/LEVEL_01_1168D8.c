/* Find the first ray intersection by distance and return the face normal and tag. */
typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    float m[16];
    struct { Vec3 xyz; float w; } basis[4];
} Mat4;

typedef struct {
    Vec3 normal;
    float constant;
} Plane;

typedef struct {
    unsigned short flags;
    unsigned short surface;
} FaceTag;

typedef struct {
    unsigned short vertices[3];
    unsigned short unknown;
    Plane plane;
    Plane edge[3];
    FaceTag tag;
} Face;

typedef struct {
    char unknown0[4];
    int face_count;
    const Vec3 *vertices;
    const Face *faces;
    char unknown10[0x24];
    Vec3 min, max;
} Mesh;

extern float sqrtf(float value);
extern float fabsf(float value);

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

extern void func_125E78(Vec3 *out, Mat4 *transform, Vec3 *point);
extern int func_11C068(float *hit, const Vec3 *origin, const Vec3 *direction,
                       const Vec3 *center, const Vec3 *extent, const Vec3 *axis_x,
                       const Vec3 *axis_y, const Vec3 *axis_z, float length,
                       float scale_sq);

static inline void project(Vec3 *out, const Vec3 *p, const Mat4 *m, float scale)
{
    out->x = (p->x * m->m[0] + p->y * m->m[1] + p->z * m->m[2]) * scale;
    out->y = (p->x * m->m[4] + p->y * m->m[5] + p->z * m->m[6]) * scale;
    out->z = (p->x * m->m[8] + p->y * m->m[9] + p->z * m->m[10]) * scale;
}

static inline int within_face(const Face *f, const Vec3 *p)
{
    return !(0.0f < dot(p, &f->edge[0].normal) + f->edge[0].constant
          || 0.0f < dot(p, &f->edge[1].normal) + f->edge[1].constant
          || 0.0f < dot(p, &f->edge[2].normal) + f->edge[2].constant);
}

extern void func_125D40(Vec3 *out, Mat4 *transform, const Vec3 *v);

int func_1168D8(float *hit_time, Vec3 *normal, FaceTag *tag, const Vec3 *start,
                const Vec3 *direction, const Mesh *mesh, Mat4 *m,
                unsigned int exclude, float length)
{
    Vec3 midpoint, center, extent, delta, ray_origin, ray_dir;
    const Face *face, *end;
    float ignored_hit, axis_length_sq, inv, half;
    const Face *hit_face = 0;
    float axis_length, closest;

    midpoint.z = (mesh->min.z + mesh->max.z) * 0.5f;
    midpoint.x = (mesh->min.x + mesh->max.x) * 0.5f;
    midpoint.y = (mesh->min.y + mesh->max.y) * 0.5f;
    axis_length_sq = m->m[0] * m->m[0] + m->m[1] * m->m[1] + m->m[2] * m->m[2];
    func_125E78(&center, m, &midpoint);
    extent.x = midpoint.x - mesh->min.x;
    extent.y = midpoint.y - mesh->min.y;
    extent.z = midpoint.z - mesh->min.z;
    if ((unsigned char)func_11C068(&ignored_hit, start, direction, &center, &extent,
                                &m->basis[0].xyz, &m->basis[1].xyz,
                                &m->basis[2].xyz, length, axis_length_sq) == 0)
        return 0;
    axis_length = sqrtf(axis_length_sq);
    inv = 1.0f / axis_length;
    delta.x = start->x - m->m[12];
    delta.y = start->y - m->m[13];
    delta.z = start->z - m->m[14];
    project(&ray_origin, &delta, m, inv * inv);
    project(&ray_dir, direction, m, inv);
    closest = length * inv;
    half = closest * 0.5f;
    face = mesh->faces;
    end = face + mesh->face_count;
    for (; face != end; ++face) {
        const Plane *plane = &face->plane;
        Vec3 p;
        float denom, t;
        if (face->tag.flags & exclude)
            continue;
        denom = dot(&ray_dir, &plane->normal);
        if (fabsf(denom) < 0.00048828125f)
            continue;
        t = -(dot(&ray_origin, &plane->normal) + plane->constant) / denom;
        if (half < fabsf(t - half))
            continue;
        p.x = ray_origin.x + t * ray_dir.x;
        p.y = ray_origin.y + t * ray_dir.y;
        p.z = ray_origin.z + t * ray_dir.z;
        if (within_face(face, &p)) {
            hit_face = face;
            closest = t;
            half = closest * 0.5f;
        }
    }
    if (hit_face == 0)
        return 0;
    *hit_time = closest * axis_length;
    func_125D40(normal, m, &hit_face->plane.normal);
    normal->x *= inv;
    normal->y *= inv;
    normal->z *= inv;
    *tag = hit_face->tag;
    return 1;
}
