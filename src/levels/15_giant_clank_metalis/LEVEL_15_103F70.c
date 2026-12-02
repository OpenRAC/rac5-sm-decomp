/* USA LEVEL_15.REL and LEVEL_21.REL:0x103F70.
 * The embedded callback uses the matrix at owner + 0xCC and the shared mesh.
 * The GNU EE division-padding route reproduces both isolated links.
 * Recheck the accepted mesh-query declarations and full level link before admission.
 */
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
extern CollisionMesh *D_002EDA40;

int func_103F70(char *member, float *origin, float *direction,
                          float travel, float radius)
{
    float *matrix = (float *)(member - 0x368);
    CollisionMesh *mesh = D_002EDA40;
    float *mins = mesh->mins;
    float *maxs = mesh->maxs;
    float length_squared = matrix[0] * matrix[0] + matrix[1] * matrix[1]
                         + matrix[2] * matrix[2];
    float length = sqrtf(length_squared);
    float hit_point[3];
    float distance_squared;
    float hit_travel;

    if ((unsigned char)func_0E1A68(mins, maxs, matrix, (float *)(member - 0x35C),
                                 (float *)(member - 0x350), (float *)(member - 0x344),
                                 origin, direction, travel, length_squared, radius * length) == 0 ||
        func_0DB020(&distance_squared, &hit_travel, hit_point, origin, direction,
                     travel, radius, mesh, matrix, D_002F3E14) == 0)
        return 0;
    return 1;
}
