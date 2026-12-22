/* RAC5 role
 * Symbol: func_0DC140
 * Name: SweepSphereAgainstMesh
 * Kind: descriptive
 * Subsystem: Collision / Sweeps
 * Confidence: high
 * Behavior: Finds the first contact of a sphere on a parabolic path with the
 *   triangles of a mesh that is placed by an object frame. It brings start,
 *   velocity, acceleration and clip plane into the frame of the mesh, limits
 *   the time to the part inside the bounding sphere, rescales the motion so
 *   that the acceleration has unit length, tests every triangle and returns
 *   time, contact point, normal and surface in world space.
 * Evidence: func_0E3DC8 gives the time range inside the bounding sphere of
 *   the mesh, func_0DBC00 tests one triangle and gives time and contact point,
 *   func_0EAA88 and func_0EA9E0 bring point and normal back with the object
 *   frame, and LEVEL_01_021B10 calls it for every nearby object. What the
 *   eighth parameter is called in the game is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DC140, LEVEL_21.REL + 0x0DC140; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DC140 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis_x;
    float pad0C;
    Vec3 axis_y;
    float pad1C;
    Vec3 axis_z;
    float pad2C;
    Vec3 position;
} Matrix;

typedef struct {
    unsigned short words[2];
} Surface;

typedef struct {
    unsigned short index[3];
    char pad06[2];
    Vec3 normal;
    char pad14[0x34];
    Surface surface;
} Face;

typedef struct {
    char pad00[4];
    int count;
    Vec3 *vertices;
    Face *faces;
    char pad10[0x48];
    Vec3 center;
    float radius;
} Mesh;

extern float sqrtf(float x);
extern int func_0DBC00(float *time, Vec3 *contact, Vec3 *position, Vec3 *velocity, Vec3 *acceleration, float radius, float limit, Vec3 *clip,
                       float offset, Face *face, Vec3 *vertices);
extern int func_0E3DC8(float *start, float *end, Vec3 *position, Vec3 *velocity, Vec3 *acceleration, Vec3 *center, float limit, float radius);
extern void func_0EA9E0(Vec3 *out, const Matrix *matrix, const Vec3 *in);
extern void func_0EAA88(Vec3 *out, const Matrix *matrix, const Vec3 *in);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(Dot(v, v));
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, float s, const Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void ScaleBy(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void AddScaled(Vec3 *v, const Vec3 *b, float s)
{
    v->x += b->x * s;
    v->y += b->y * s;
    v->z += b->z * s;
}

static __inline__ void ToLocal(Vec3 *out, const Matrix *matrix, const Vec3 *in, float scale)
{
    out->x = Dot(in, &matrix->axis_x) * scale;
    out->y = Dot(in, &matrix->axis_y) * scale;
    out->z = Dot(in, &matrix->axis_z) * scale;
}

int func_0DC140(float *time, Vec3 *point, Vec3 *normal, Surface *surface, const Vec3 *start, const Vec3 *velocity, const Vec3 *acceleration,
                const Vec3 *clip, Mesh *mesh, const Matrix *matrix, float radius, float limit, float offset)
{
    Vec3 delta;
    Vec3 p;
    Vec3 v;
    Vec3 a;
    Vec3 plane;
    Vec3 contact;
    float inverse;
    float inverse_squared;
    float t0;
    float t1;
    float scale;
    float inverse_scale;
    float found;
    Face *face;
    Face *end;
    Face *hit;
    Vec3 *vertices;
    float begin;
    float distance;

    inverse = 1.0f / Length(&matrix->axis_x);
    inverse_squared = inverse * inverse;
    Subtract(&delta, start, &matrix->position);
    ToLocal(&p, matrix, &delta, inverse_squared);
    ToLocal(&v, matrix, velocity, inverse_squared);
    ToLocal(&a, matrix, acceleration, inverse_squared);
    if (!func_0E3DC8(&t0, &t1, &p, &v, &a, &mesh->center, limit, radius + mesh->radius))
        return 0;
    AddScaled(&p, &v, t0);
    AddScaled(&p, &a, t0 * 0.5f * t0);
    AddScaled(&v, &a, t0);
    begin = t0;
    limit = t1 - begin;
    ToLocal(&plane, matrix, clip, inverse);
    {
        Vec3 relative;
        Vec3 local;

        Scale(&contact, -offset, clip);
        Subtract(&relative, &contact, &matrix->position);
        ToLocal(&local, matrix, &relative, inverse_squared);
        distance = -Dot(&local, &plane);
    }
    scale = sqrtf(Length(&a));
    limit *= scale;
    inverse_scale = 1.0f / scale;
    ScaleBy(&v, inverse_scale);
    ScaleBy(&a, inverse_scale * inverse_scale);
    face = mesh->faces;
    end = face + mesh->count;
    vertices = mesh->vertices;
    hit = 0;
    for (; face != end; face++) {
        if (func_0DBC00(&found, &contact, &p, &v, &a, radius, limit, &plane, distance, face, vertices)) {
            limit = found;
            hit = face;
        }
    }
    if (hit != 0) {
        *time = begin + limit * inverse_scale;
        func_0EAA88(point, matrix, &contact);
        func_0EA9E0(normal, matrix, &hit->normal);
        ScaleBy(normal, inverse);
        *surface = hit->surface;
        return 1;
    }
    return 0;
}
