/* RAC5 role
 * Symbol: func_0DADE0
 * Name: SweepSphereAgainstMesh
 * Kind: descriptive
 * Subsystem: Collision / Mesh
 * Confidence: high
 * Behavior: Tests a sphere that moves along a direction against a triangle
 *   mesh. It moves the mesh vertices into a frame at the middle of the path,
 *   asks func_0DA9B8 for the nearest triangle, and returns null when the
 *   squared distance is larger than the squared radius. Otherwise it stores
 *   the distance and the travel, rebuilds the contact point from the three
 *   corner vertices and their weights, transforms it to world space, and
 *   returns the triangle.
 * Evidence: func_0EABF0 is VEC_MulMat4Vec3, and the caller LEVEL_15_0DB020
 *   names the same arguments and tests the returned triangle. What the 76-byte
 *   triangle record holds besides its corners is not shown here.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DADE0, LEVEL_21.REL + 0x0DADE0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DADE0 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short corner[3];
    char pad06[0x4C - 6];
} Triangle;

typedef struct {
    int vertexCount;
    int triangleCount;
    Vec3 *vertices;
    Triangle *triangles;
} Mesh;

extern void func_0E2708(char *local, char *matrix, float *point, float *direction);
extern void func_0EAD10(Vec3 *out, float *matrix, Vec3 *vertices, int count);
extern float func_0DA9B8(float *travel, int *index, float *weights, float half, Triangle *triangles, int count, float *vertices, float radius2);
extern void func_0EABF0(float *out, float *matrix, float *point);

Triangle *func_0DADE0(Vec3 *weights, float *distance2, float *hitTravel, Vec3 *hitPoint, Vec3 *origin, Vec3 *direction, float travel, float radius, Mesh *mesh, float *matrix, Vec3 *scratch)
{
    Vec3 middle;
    float local[4][3];
    float hit;
    int index;
    float half;
    float radius2;
    float distance;
    Triangle *triangle;
    Vec3 *a;
    Vec3 *b;
    Vec3 *c;
    int vertexCount;
    int triangleCount;
    Vec3 *vertices;
    Triangle *triangles;

    half = travel * 0.5f;
    middle.x = origin->x + direction->x * half;
    middle.y = origin->y + direction->y * half;
    middle.z = origin->z + direction->z * half;
    triangles = mesh->triangles;
    triangleCount = mesh->triangleCount;
    vertices = mesh->vertices;
    vertexCount = mesh->vertexCount;
    func_0E2708((char *)local, (char *)matrix, &middle.x, &direction->x);
    func_0EAD10(scratch, &local[0][0], vertices, vertexCount);
    radius2 = radius * radius;
    distance = func_0DA9B8(&hit, &index, &weights->x, half, triangles, triangleCount, &scratch->x, radius2);
    if (radius2 < distance)
        return 0;
    *distance2 = distance;
    *hitTravel = half + hit;
    triangle = &triangles[index];
    a = &vertices[triangle->corner[0]];
    b = &vertices[triangle->corner[1]];
    c = &vertices[triangle->corner[2]];
    hitPoint->x = a->x * weights->x + b->x * weights->y + c->x * weights->z;
    hitPoint->y = a->y * weights->x + b->y * weights->y + c->y * weights->z;
    hitPoint->z = a->z * weights->x + b->z * weights->y + c->z * weights->z;
    func_0EABF0(&hitPoint->x, matrix, &hitPoint->x);
    return triangle;
}
