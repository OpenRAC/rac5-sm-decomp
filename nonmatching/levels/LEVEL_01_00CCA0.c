/* USA LEVEL_01.REL:0x00CCA0. gnu-ee-trial-divpad links 932 of 1004 bytes.
 * 249 differing words, first at +0x4. No matching credit.
 * Trace transform-copy order and verify the bounds and narrow-phase call contracts.
 */

typedef struct {
    float xyz[3];
} Vec3;

typedef struct {
    Vec3 value;
    float w;
} Vec4;

typedef struct {
    Vec4 axis_x, axis_y, axis_z, translation;
} Matrix;

typedef struct {
    unsigned short index[3];
    char reserved[0x42];
    unsigned short flags;
    char reserved_4a[2];
} Triangle;

typedef struct {
    char reserved[4];
    int count;
    Vec3 *vertices;
    Triangle *triangles;
    char reserved_10[0x24];
    Vec3 bounds_min;
    Vec3 bounds_max;
} Mesh;

typedef struct {
    float rotation[9];
    char reserved_24[0x0c];
    Vec3 position;
    char reserved_3c[4];
    float radius;
    char reserved_44[8];
    float length;
} Sweep;

typedef struct {
    char reserved[0x0c];
    Vec3 ray;
    Vec3 origin;
} SweepFrame;

extern float sqrtf(float);
extern unsigned char func_11DEC8(const Vec3 *, const Vec3 *, const Vec4 *, const Vec4 *,
                                 const Vec4 *, const Vec4 *, const Vec3 *, const Vec3 *,
                                 float, float, float);
extern void func_125FE0(float *, float *, float *);
extern void func_126D38(float *, float *, float *, int);
extern void func_00D858(Sweep *, SweepFrame *, Vec3 *);

static __inline__ float lower(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ float upper(float a, float b)
{
    return (a + b + __builtin_fabsf(b - a)) * 0.5f;
}

void func_00CCA0(Sweep *sweep, SweepFrame *frame, Mesh *mesh, const Matrix *basis)
{
    float forward_sq = basis->axis_x.value.xyz[0] * basis->axis_x.value.xyz[0]
                     + basis->axis_x.value.xyz[1] * basis->axis_x.value.xyz[1]
                     + basis->axis_x.value.xyz[2] * basis->axis_x.value.xyz[2];
    float scaled_radius = sweep->radius * sqrtf(forward_sq);
    float transform[12];
    Triangle *triangle;
    Triangle *end;
    Vec3 *vertices;
    int i;

    if (!func_11DEC8(&mesh->bounds_min, &mesh->bounds_max, &basis->axis_x,
                     &basis->axis_y, &basis->axis_z, &basis->translation,
                     &frame->ray, &sweep->position, sweep->length, forward_sq,
                     scaled_radius)) {
        return;
    }

    for (i = 0; i < 3; ++i) {
        transform[i] = basis->axis_x.value.xyz[i];
        transform[3 + i] = basis->axis_y.value.xyz[i];
        transform[6 + i] = basis->axis_z.value.xyz[i];
        transform[9 + i] = basis->translation.value.xyz[i] + -frame->origin.xyz[i];
    }

    triangle = mesh->triangles;
    end = triangle + mesh->count;
    vertices = mesh->vertices;
    for (; triangle != end; ++triangle) {
        Vec3 a[3];
        Vec3 b[3];
        float radius;
        float min_x, max_x, min_y, max_y, min_z, max_z;

        if (triangle->flags & 0x10) {
            continue;
        }
        func_125FE0(a[0].xyz, transform, vertices[triangle->index[0]].xyz);
        func_125FE0(a[1].xyz, transform, vertices[triangle->index[1]].xyz);
        func_125FE0(a[2].xyz, transform, vertices[triangle->index[2]].xyz);
        func_126D38(b[0].xyz, sweep->rotation, a[0].xyz, 0);
        func_126D38(b[1].xyz, sweep->rotation, a[1].xyz, 0);
        func_126D38(b[2].xyz, sweep->rotation, a[2].xyz, 0);

        radius = sweep->radius;
        min_x = lower(b[0].xyz[0], lower(b[1].xyz[0], b[2].xyz[0]));
        max_x = upper(b[0].xyz[0], upper(b[1].xyz[0], b[2].xyz[0]));
        min_y = lower(b[0].xyz[1], lower(b[1].xyz[1], b[2].xyz[1]));
        max_y = upper(b[0].xyz[1], upper(b[1].xyz[1], b[2].xyz[1]));
        min_z = lower(b[0].xyz[2], lower(b[1].xyz[2], b[2].xyz[2]));
        max_z = upper(b[0].xyz[2], upper(b[1].xyz[2], b[2].xyz[2]));

        if (!(radius < min_x || max_x < -radius || radius < min_y || max_y < -radius
              || sweep->length + radius < min_z || max_z < -radius)) {
            func_00D858(sweep, frame, a);
        }
    }
}
