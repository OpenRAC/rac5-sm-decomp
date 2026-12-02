/* USA LEVEL_01.REL:0x116F20, 572 bytes. Transforms a mesh query, selects the nearest triangle, and reconstructs the contact point.
 * Pinned GCC -O2 -G0 with GNU EE as and SN ld: 568 linked bytes,
 * 139 differing words by position, first differing byte +0x0.
 * Reopen when the next source hypothesis can be tested. Confirm the pointer return and stack argument in the 117160 caller, then isolate the proved quad-save requirement from local scheduling.
 */

typedef struct Triangle {
    unsigned short vertex[3];
    unsigned char reserved[0x4c - 6];
} Triangle;

typedef struct Mesh {
    int vertex_count;
    int triangle_count;
    float *vertices;
    Triangle *triangles;
} Mesh;

extern void func_11EAB0(char *out, char *transform, float *midpoint, float *direction);
extern void func_125F30(float *out, float *matrix, float *in, int count);
extern float func_116D90(float *offset, int *index, float *weights, Triangle *triangles,
                         int count, float *vertices, float half_span, float radius_squared);
extern void func_125E78(float *out, float *transform, float *in);

Triangle *func_116F20(float *weights, float *distance_squared, float *t, float *point,
                      float *origin, float *direction, Mesh *mesh, float *transform,
                      float *transformed_vertices, float span, float radius)
{
    float midpoint[3];
    float frame[16];
    float offset;
    int index;
    float half_span = span * 0.5f;
    float radius_squared = radius * radius;
    Triangle *triangles;
    float *vertices;
    int vertex_count, triangle_count;
    float distance;
    Triangle *hit;
    float *a, *b, *c;

    midpoint[0] = origin[0] + direction[0] * half_span;
    midpoint[1] = origin[1] + direction[1] * half_span;
    midpoint[2] = origin[2] + direction[2] * half_span;
    triangles = mesh->triangles;
    vertices = mesh->vertices;
    vertex_count = mesh->vertex_count;
    triangle_count = mesh->triangle_count;
    func_11EAB0((char *)frame, (char *)transform, midpoint, direction);
    func_125F30(transformed_vertices, frame, vertices, vertex_count);
    distance = func_116D90(&offset, &index, weights, triangles, triangle_count,
                          transformed_vertices, half_span, radius_squared);
    if (radius_squared < distance)
        return 0;
    *distance_squared = distance;
    *t = half_span + offset;
    hit = &triangles[index];
    a = vertices + hit->vertex[0] * 3;
    b = vertices + hit->vertex[1] * 3;
    c = vertices + hit->vertex[2] * 3;
    point[0] = a[0] * weights[0] + b[0] * weights[1] + c[0] * weights[2];
    point[1] = a[1] * weights[0] + b[1] * weights[1] + c[1] * weights[2];
    point[2] = a[2] * weights[0] + b[2] * weights[1] + c[2] * weights[2];
    func_125E78(point, transform, point);
    return hit;
}
