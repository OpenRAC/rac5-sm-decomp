/* The divpad build fills the 868-byte body with 144 differing words from entry.
 * The point and vector transforms use the representative module addresses.
 * Reopen after reviewing transform scratch lifetimes and binding the local
 * surface test independently at each placement. */
typedef struct {
    float v[3];
} Vec3;

typedef struct {
    float rows[4][4];
} Matrix;

typedef union {
    unsigned short flags;
    unsigned char bytes[4];
} SurfaceTag;

typedef struct {
    unsigned char header[8];
    Vec3 normal;
    float planes[13];
    SurfaceTag tag;
} Surface;

typedef struct {
    unsigned char unknown_00[4];
    int surface_count;
    const void *vertex_data;
    const Surface *surfaces;
    unsigned char unknown_10[36];
    Vec3 minimum;
    Vec3 maximum;
} SurfaceGrid;

extern float sqrtf(float value);
extern int func_110D70(Vec3 *result, const Surface *surface, const void *vertex_data,
                       const Vec3 *point, float radius);
extern void func_125E78(Vec3 *out, const Matrix *mat, const Vec3 *point);
extern void func_125D40(Vec3 *out, const Matrix *mat, const Vec3 *vector);

static __inline__ float dot(const Vec3 *point, const float *row)
{
    return (point->v[0] * row[0] + point->v[1] * row[1]) + point->v[2] * row[2];
}

int func_112F58(float *distance, Vec3 *point_out, Vec3 *normal_out, SurfaceTag *tag,
                 const Vec3 *point, const SurfaceGrid *geometry, const Matrix *matrix,
                 unsigned int reject_mask, float radius)
{
    Vec3 delta;
    Vec3 local_point;
    Vec3 hit;
    float scale = sqrtf((matrix->rows[0][0] * matrix->rows[0][0] +
                         matrix->rows[0][1] * matrix->rows[0][1]) +
                        matrix->rows[0][2] * matrix->rows[0][2]);
    float inverse_scale = 1.0f / scale;
    float inverse_scale_squared = inverse_scale * inverse_scale;
    const Surface *surface;
    const Surface *end;
    const Surface *best = 0;

    delta.v[0] = point->v[0] - matrix->rows[3][0];
    delta.v[1] = point->v[1] - matrix->rows[3][1];
    delta.v[2] = point->v[2] - matrix->rows[3][2];
    radius *= inverse_scale;
    local_point.v[0] = dot(&delta, matrix->rows[0]) * inverse_scale_squared;
    local_point.v[1] = dot(&delta, matrix->rows[1]) * inverse_scale_squared;
    local_point.v[2] = dot(&delta, matrix->rows[2]) * inverse_scale_squared;

    if (local_point.v[0] + radius < geometry->minimum.v[0] ||
        local_point.v[1] + radius < geometry->minimum.v[1] ||
        local_point.v[2] + radius < geometry->minimum.v[2] ||
        geometry->maximum.v[0] < local_point.v[0] - radius ||
        geometry->maximum.v[1] < local_point.v[1] - radius ||
        geometry->maximum.v[2] < local_point.v[2] - radius)
        return 0;

    surface = geometry->surfaces;
    end = surface + geometry->surface_count;
    for (; surface != end; ++surface) {
        if ((surface->tag.flags & reject_mask) == 0 &&
            func_110D70(&hit, surface, geometry->vertex_data, &local_point, radius)) {
            delta.v[0] = hit.v[0] - local_point.v[0];
            delta.v[1] = hit.v[1] - local_point.v[1];
            delta.v[2] = hit.v[2] - local_point.v[2];
            radius = sqrtf(dot(&delta, delta.v));
            best = surface;
        }
    }
    if (!best)
        return 0;

    func_125E78(point_out, matrix, &hit);
    *distance = radius * scale;
    func_125D40(normal_out, matrix, &best->normal);
    normal_out->v[0] *= inverse_scale;
    normal_out->v[1] *= inverse_scale;
    normal_out->v[2] *= inverse_scale;
    *tag = best->tag;
    return 1;
}
