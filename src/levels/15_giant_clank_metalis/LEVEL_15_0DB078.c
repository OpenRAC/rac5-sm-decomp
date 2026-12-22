/* RAC5 role
 * Symbol: func_0DB078
 * Name: SweepSphereForNormal
 * Kind: descriptive
 * Subsystem: Collision / Mesh
 * Confidence: high
 * Behavior: Tests a moving sphere against a collision mesh. Without a hit it
 *   returns 0. With a hit it rotates the normal stored in the touched triangle
 *   by the given matrix, scales it to unit length, writes it to the output
 *   vector and returns 1; the distance, travel and contact point are written
 *   by the sweep itself.
 * Evidence: func_0DADE0 returns the triangle of the sweep, func_0EA938
 *   transforms the vector at offset 8 of that record, and the function
 *   LEVEL_15_0DB020 makes the same call for a yes or no answer.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DB078, LEVEL_21.REL + 0x0DB078; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DB078 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[8];
    Vec3 normal;
} Triangle;

struct Mesh;

extern Triangle *func_0DADE0(Vec3 *weights, float *distance2, float *hitTravel, Vec3 *hitPoint, Vec3 *origin, Vec3 *direction,
                             float travel, float radius, struct Mesh *mesh, float *matrix, Vec3 *scratch);
extern void func_0EA938(Vec3 *out, float *matrix, Vec3 *in);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
    float scale = 1.0f / length;

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

int func_0DB078(float *distance2, float *hitTravel, Vec3 *hitPoint, Vec3 *normal, Vec3 *origin, Vec3 *direction,
                float travel, float radius, struct Mesh *mesh, float *matrix, Vec3 *scratch)
{
    Vec3 weights;
    Triangle *triangle;

    triangle = func_0DADE0(&weights, distance2, hitTravel, hitPoint, origin, direction, travel, radius, mesh, matrix, scratch);
    if (triangle == 0)
        return 0;
    func_0EA938(normal, matrix, &triangle->normal);
    Normalize(normal);
    return 1;
}
