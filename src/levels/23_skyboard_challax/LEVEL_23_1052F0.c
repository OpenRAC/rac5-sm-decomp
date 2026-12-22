/* RAC5 role
 * Symbol: func_1052F0
 * Name: PushSphereOutOfTriangleBox
 * Kind: descriptive
 * Subsystem: Collision / Sphere against triangles
 * Confidence: high
 * Behavior: Moves a sphere out of the triangles of a box. The center is
 *   brought into the space of the box with the inverse of its matrix, and the
 *   function returns 0 when the scaled sphere lies outside the bounds. Every
 *   triangle that touches the sphere then moves the local center away from the
 *   nearest point until the distance equals the radius, or along the triangle
 *   normal when the center lies on the surface. When something was hit, the
 *   moved center is transformed back and written to the caller, and the result
 *   is 1.
 * Evidence: func_103598 finds the nearest point of a triangle and reports a
 *   touch; func_116B28 is VEC_MulMat4Vec3. The bounds at 0x34 and 0x40 and the
 *   0x4C-byte triangles are read as in LEVEL_01:0x112F58. The original name
 *   and the callers are not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1052F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1052F0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 vector;
    float reserved;
} Axis;

typedef struct {
    Axis axis[3];
    Vec3 origin;
} Transform;

typedef struct {
    Vec3 normal;
    float constant;
} Plane;

typedef struct {
    unsigned short vertices[4];
    Plane plane;
    Plane edge[3];
    unsigned short flags;
    unsigned short material;
} Triangle;

typedef struct {
    char pad00[4];
    int count;
    Vec3 *vertices;
    Triangle *triangles;
    char pad10[0x24];
    Vec3 low;
    Vec3 high;
} Box;

extern float sqrtf(float value);
extern int func_103598(Vec3 *out, Triangle *triangle, Vec3 *vertices, Vec3 *center, float radius);
extern void func_116B28(Vec3 *out, Transform *matrix, Vec3 *point);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(Vec3 *v)
{
    return Sqrt(Dot(v, v));
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ int IsOutside(Box *box, Vec3 *center, float radius)
{
    return center->x + radius < box->low.x || center->y + radius < box->low.y || center->z + radius < box->low.z
        || center->x - radius > box->high.x || center->y - radius > box->high.y || center->z - radius > box->high.z;
}

int func_1052F0(Vec3 *center, Box *box, Transform *m, float radius)
{
    Vec3 d;
    Vec3 local;
    Vec3 nearest;
    Vec3 separation;
    Vec3 normal;
    Triangle *triangle;
    Triangle *end;
    Vec3 *vertices;
    int hit;
    float length;
    float inverse;
    float inverse_squared;
    float local_radius;

    length = Length(&m->axis[0].vector);
    inverse = 1.0f / length;
    inverse_squared = inverse * inverse;
    local_radius = radius * inverse;
    Sub(&d, center, &m->origin);
    local.x = Dot(&d, &m->axis[0].vector) * inverse_squared;
    local.y = Dot(&d, &m->axis[1].vector) * inverse_squared;
    local.z = Dot(&d, &m->axis[2].vector) * inverse_squared;
    if (!(local.x + local_radius < box->low.x || local.y + local_radius < box->low.y || local.z + local_radius < box->low.z
        || local.x - local_radius > box->high.x || local.y - local_radius > box->high.y || local.z - local_radius > box->high.z)) {
        triangle = box->triangles;
        end = triangle + box->count;
        vertices = box->vertices;
        hit = 0;
        for (; triangle != end; triangle++) {
            if (func_103598(&nearest, triangle, vertices, &local, local_radius)) {
                float square;

                hit = 1;
                Sub(&separation, &nearest, &local);
                square = Dot(&separation, &separation);
                if (square > 0.0000010000001f) {
                    float scale = 1.0f / Sqrt(square);

                    AddScaled(&local, &separation, 1.0f - local_radius * scale);
                } else {
                    float scale = local_radius * inverse_squared;

                    normal.x = Dot(&triangle->plane.normal, &m->axis[0].vector);
                    normal.y = Dot(&triangle->plane.normal, &m->axis[1].vector);
                    normal.z = Dot(&triangle->plane.normal, &m->axis[2].vector);
                    AddScaled(&local, &normal, scale);
                }
            }
        }
        if (hit) {
            func_116B28(center, m, &local);
            return 1;
        }
    }
    return 0;
}
