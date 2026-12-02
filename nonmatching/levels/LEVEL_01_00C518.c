/* LEVEL_01.REL:0x00C518 prepares an axis and component bounds for a collision query. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char padding_00[0xc];
    union { Vec3 vector; float component[3]; } first, second;
    float first_extent;
    float second_extent;
    char padding_2c[0xc];
    float field_38;
    float field_3c;
    float direction[3];
    float side[3];
    float low_scale;
    float high_scale;
    float side_scale;
} Query;

typedef struct {
    Vec3 up;
    Vec3 left;
    Vec3 unit_axis;
    Vec3 axis;
    Vec3 reverse_axis;
    float extent_squared;
    float max_extent;
    float ratio;
    float inv_ratio;
    float length;
    float inv_length;
    float scaled_length;
    float scaled_inv_length;
    float lower[3];
    float upper[3];
    char padding_74[0x24];
    Vec3 first;
    float field_a4;
    float field_a8;
    float field_ac;
    char padding_b0[0xc];
    float field_bc;
    float field_c0;
} PreparedQuery;

extern float sqrtf(float);
extern void func_127598(Vec3 *, Vec3 *, const Vec3 *);

static inline void scale(Vec3 *out, const Vec3 *in, float factor)
{
    out->x = factor * in->x;
    out->y = factor * in->y;
    out->z = factor * in->z;
}

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void func_00C518(PreparedQuery *out, const Query *query)
{
    const float *first = query->first.component;
    const float *second = query->second.component;
    float ratio, length, inverse;
    int i;

    out->axis.x = query->first.vector.x - query->second.vector.x;
    out->axis.y = query->first.vector.y - query->second.vector.y;
    out->axis.z = query->first.vector.z - query->second.vector.z;
    out->extent_squared = query->second_extent * query->second_extent;
    out->max_extent = *(query->first_extent < query->second_extent ?
                         &query->second_extent : &query->first_extent);
    ratio = -query->second_extent / (query->second_extent - query->first_extent);
    inverse = 1.0f / ratio;
    out->ratio = ratio;
    out->inv_ratio = inverse;
    length = sqrtf(dot(&out->axis, &out->axis));
    inverse = 1.0f / length;
    out->length = length;
    out->inv_length = inverse;
    scale(&out->unit_axis, &out->axis, inverse);
    func_127598(&out->up, &out->left, &out->unit_axis);
    scale(&out->reverse_axis, &out->axis, -out->inv_length);

    out->field_a4 = -1.0f;
    out->scaled_length = out->length * out->ratio;
    out->scaled_inv_length = out->inv_length * out->inv_ratio;
    out->first = query->first.vector;
    out->field_a8 = query->field_38;
    out->field_c0 = 1.0e30f;
    out->field_ac = query->field_3c;
    out->field_bc = 1.0e30f;

    for (i = 0; i < 3; i++) {
        float direction = query->direction[i];
        float side = query->side[i];
        float lower_scale = direction < 0.0f ? query->high_scale : query->low_scale;
        float upper_scale = direction < 0.0f ? query->low_scale : query->high_scale;
        float side_scale = side < 0.0f ? -query->side_scale : query->side_scale;
        float a = (first[i] - query->first_extent) + direction * lower_scale - side * side_scale;
        float b = second[i] - query->second_extent;
        out->lower[i] = a < b ? a : b;
        a = (first[i] + query->first_extent) + direction * upper_scale + side * side_scale;
        b = second[i] + query->second_extent;
        out->upper[i] = b < a ? a : b;
    }
}

/* USA REL, gnu-ee-trial-divpad -O2 -G0. 20 isolated placements.
 * Representative body 792/836 bytes, 192 differing words, first difference +0x0.
 * Remaining work
 * Resolve the level-local look-at call and the signed boundary branches, then review the frame
 * shape.
 */
