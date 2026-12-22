/* RAC5 role
 * Symbol: func_0DAB48
 * Name: SweepSphereAgainstMesh
 * Kind: descriptive
 * Subsystem: Collision / Mesh queries
 * Confidence: high
 * Behavior: Moves a sphere along a segment against a mesh. It transforms the
 *   vertices into a frame centered on the middle of the segment, looks for the
 *   triangle nearest to it, and returns 0 when the squared distance is larger
 *   than the squared radius. Otherwise it stores that distance and the travel
 *   along the segment, combines the triangle's vertices with the returned
 *   weights into the contact point, transforms the point and returns the
 *   triangle.
 * Evidence: func_0E2650 builds the frame from the transform, midpoint and
 *   direction, func_0EAB40 transforms the vertex array, and func_0DA9B8
 *   returns the smallest distance with the triangle index and weights. The
 *   wrapper at LEVEL_01 0x117160 turns the result into a yes or no answer.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DAB48, LEVEL_21.REL + 0x0DAB48; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DAB48 */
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

extern void func_0E2650(char *out, char *transform, float *midpoint, float *direction);
extern void func_0EAB40(float *out, float *matrix, float *in, int count);
extern float func_0DA9B8(float *offset, int *index, float *weights, float half_span, Triangle *triangles, int count, float *vertices, float radius_squared);
extern void func_0EAA88(float *out, float *transform, float *in);

static __inline__ void MulAdd3(float *out, float *a, float *b, float s)
{
    out[0] = a[0] + b[0] * s;
    out[1] = a[1] + b[1] * s;
    out[2] = a[2] + b[2] * s;
}

static __inline__ void Blend3(float *out, float *w, float *a, float *b, float *c)
{
    out[0] = a[0] * w[0] + b[0] * w[1] + c[0] * w[2];
    out[1] = a[1] * w[0] + b[1] * w[1] + c[1] * w[2];
    out[2] = a[2] * w[0] + b[2] * w[1] + c[2] * w[2];
}

Triangle *func_0DAB48(float *weights, float *distance_squared, float *t, float *point,
                      float *origin, float *direction, Mesh *mesh, float *transform,
                      float *transformed_vertices, float span, float radius)
{
    float midpoint[3];
    float frame[16];
    float offset;
    int index;
    float half_span;
    float limit;
    float distance;
    Triangle *hit;
    Triangle *triangles;
    float *vertices;
    int vertex_count;
    int triangle_count;

    half_span = span * 0.5f;
    MulAdd3(midpoint, origin, direction, half_span);
    triangles = mesh->triangles;
    vertices = mesh->vertices;
    triangle_count = mesh->triangle_count;
    vertex_count = mesh->vertex_count;
    func_0E2650((char *)frame, (char *)transform, midpoint, direction);
    limit = radius * radius;
    func_0EAB40(transformed_vertices, (float *)frame, vertices, vertex_count);
    distance = func_0DA9B8(&offset, &index, weights, half_span, triangles, triangle_count, transformed_vertices, limit);
    if (limit < distance)
        return 0;
    *distance_squared = distance;
    *t = half_span + offset;
    hit = &triangles[index];
    Blend3(point, weights, vertices + hit->vertex[0] * 3, vertices + hit->vertex[1] * 3, vertices + hit->vertex[2] * 3);
    func_0EAA88(point, transform, point);
    return hit;
}
