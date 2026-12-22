/* RAC5 role
 * Symbol: func_0DAD88
 * Name: SweepSphereHitsMesh
 * Kind: descriptive
 * Subsystem: Collision / Mesh sweep
 * Confidence: high
 * Behavior: Tests whether a sphere that moves along a direction hits a mesh.
 *   Passes the origin, the direction, the length, the radius, the mesh, its
 *   matrix and a buffer for the vertices to func_0DAB48 with a local array for
 *   the weights. Returns 1 when that function finds a triangle, otherwise 0.
 *   The point, the travelled length and the squared distance are written
 *   through the first three arguments.
 * Evidence: func_0DAB48 moves the sphere against every triangle near the
 *   path and returns the triangle that is hit first, or null. The callers use
 *   the result as a yes or no answer.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0DAD88, LEVEL_21.REL + 0x0DAD88; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0DAD88 */
typedef struct CollisionMesh CollisionMesh;
typedef struct CollisionTriangle CollisionTriangle;

extern CollisionTriangle *func_0DAB48(float *weights, float *distance_squared,
                                      float *hit_travel, float *hit_point,
                                      float *origin, float *direction, float travel,
                                      float radius, CollisionMesh *mesh,
                                      float *matrix, float *scratch_vertices);

int func_0DAD88(float *distance_squared, float *hit_travel, float *hit_point,
                float *origin, float *direction, float travel, float radius,
                CollisionMesh *mesh, float *matrix, float *scratch_vertices)
{
    float weights[3];
    CollisionTriangle *triangle;

    triangle = func_0DAB48(weights, distance_squared, hit_travel, hit_point,
                           origin, direction, travel, radius, mesh, matrix,
                           scratch_vertices);
    return triangle != 0;
}
