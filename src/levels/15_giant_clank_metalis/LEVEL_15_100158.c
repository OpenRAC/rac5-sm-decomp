extern float sqrtf(float);

typedef struct CollisionMesh {
    char pad_00[0x34];
    float mins[3];
    float maxs[3];
} CollisionMesh;

extern float *D_002F3E14;
extern int func_0E1A68(float *mins, float *maxs, float *axis_x,
                       float *axis_y, float *axis_z, float *translation,
                       float *origin, float *direction, float travel,
                       float length_squared, float scaled_radius);
extern int func_0DB020(float *distance_squared, float *hit_travel, float *hit_point,
                       float *origin, float *direction, float travel, float radius,
                       CollisionMesh *mesh, float *matrix, float *scratch_vertices);
extern CollisionMesh *D_002ED174;

int func_100158(char *member, float *origin, float *direction,
                          float travel, float radius)
{
    float *matrix = (float *)(member - 0x180);
    CollisionMesh *mesh = D_002ED174;
    float *mins = mesh->mins;
    float *maxs = mesh->maxs;
    float length_squared = matrix[0] * matrix[0] + matrix[1] * matrix[1]
                         + matrix[2] * matrix[2];
    float length = sqrtf(length_squared);
    float hit_point[3];
    float distance_squared;
    float hit_travel;

    if ((unsigned char)func_0E1A68(mins, maxs, matrix, (float *)(member - 0x174),
                                 (float *)(member - 0x168), (float *)(member - 0x15C),
                                 origin, direction, travel, length_squared, radius * length) == 0 ||
        func_0DB020(&distance_squared, &hit_travel, hit_point, origin, direction,
                     travel, radius, mesh, matrix, D_002F3E14) == 0)
        return 0;
    else
        return 1;
}
