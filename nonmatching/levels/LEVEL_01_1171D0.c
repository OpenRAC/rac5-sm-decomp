/* Accumulate the closest nearby mesh point in each of six direction slots. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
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


typedef struct {
    Vec3 delta;
    float dist_sq;
} DirectionHit;

typedef struct {
    float m[3][3];
} Mat3;

extern void func_124B98(Mat3 *out, Mat4 *transform, const Mat3 *basis);
extern int func_110D70(float radius, Vec3 *out, const Face *face,
                       const Vec3 *vertices, const Vec3 *point);
extern void func_125C08(Vec3 *out, float *matrix, Vec3 *vector);

void func_1171D0(DirectionHit *hits, const Mat3 *basis, const Vec3 *point,
                 const Mesh *mesh, Mat4 *m, unsigned int exclude, float radius)
{
    Vec3 delta, local, nearest, local_delta, aligned;
    Mat3 combined;
    const Face *face, *end;
    float inv = 1.0f / sqrtf(m->m[0] * m->m[0] + m->m[1] * m->m[1] + m->m[2] * m->m[2]);
    float inv_sq = inv * inv;
    float local_radius = radius * inv;

    delta.x = point->x - m->m[12];
    delta.y = point->y - m->m[13];
    delta.z = point->z - m->m[14];
    local.x = (delta.x * m->m[0] + delta.y * m->m[1] + delta.z * m->m[2]) * inv_sq;
    local.y = (delta.x * m->m[4] + delta.y * m->m[5] + delta.z * m->m[6]) * inv_sq;
    local.z = (delta.x * m->m[8] + delta.y * m->m[9] + delta.z * m->m[10]) * inv_sq;
    if (local.x + local_radius < mesh->min.x || local.y + local_radius < mesh->min.y ||
        local.z + local_radius < mesh->min.z || mesh->max.x < local.x - local_radius ||
        mesh->max.y < local.y - local_radius || mesh->max.z < local.z - local_radius)
        return;
    func_124B98(&combined, m, basis);

    face = mesh->faces;
    end = face + mesh->face_count;
    for (; face != end; ++face) {
        int slot;
        float x, y, z, dist_sq;

        if (face->tag.flags & exclude)
            continue;
        if (!func_110D70(local_radius, &nearest, face, mesh->vertices, &local))
            continue;
        local_delta.x = nearest.x - local.x;
        local_delta.y = nearest.y - local.y;
        local_delta.z = nearest.z - local.z;
        func_125C08(&aligned, &combined.m[0][0], &local_delta);
        x = fabsf(aligned.x);
        y = fabsf(aligned.y);
        z = fabsf(aligned.z);
        if (y <= x && z <= x)
            slot = aligned.x < 0.0f ? 0 : 1;
        else if (z <= y)
            slot = aligned.y < 0.0f ? 2 : 3;
        else
            slot = aligned.z < 0.0f ? 4 : 5;
        dist_sq = dot(&aligned, &aligned);
        if (dist_sq < hits[slot].dist_sq) {
            hits[slot].delta = aligned;
            hits[slot].dist_sq = dist_sq;
        }
    }
}
