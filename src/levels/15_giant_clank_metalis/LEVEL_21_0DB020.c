/* LEVEL 21:0x0DB020 -- returns whether the swept mesh lookup found a triangle. */
typedef struct CollisionMesh CollisionMesh;
typedef struct CollisionTriangle CollisionTriangle;

extern CollisionTriangle *func_0DADE0(float *weights, float *distance_squared,
                                      float *hit_travel, float *hit_point,
                                      float *origin, float *direction, float travel,
                                      float radius, CollisionMesh *mesh,
                                      float *matrix, float *scratch_vertices);

int func_0DB020(float *distance_squared, float *hit_travel, float *hit_point,
                float *origin, float *direction, float travel, float radius,
                CollisionMesh *mesh, float *matrix, float *scratch_vertices)
{
    float weights[3];
    CollisionTriangle *triangle;

    triangle = func_0DADE0(weights, distance_squared, hit_travel, hit_point,
                           origin, direction, travel, radius, mesh, matrix,
                           scratch_vertices);
    return triangle != 0;
}
