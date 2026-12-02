/* LEVEL_21:0x0F94B0 -- placement copy of LEVEL_15_0F94B0.c: callback on an embedded member (owner = member - 0x50): tests the owner's axis vector against the swept query with the helper (the way the accepted LEVEL_15:019448 does), then asks the second helper for the contact when the first accepts. */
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

typedef struct Owner {
    float matrix[12];
    char pad_30[0x1C];
    CollisionMesh *mesh;
} Owner;

static __inline__ int Second(float *mins, float *maxs, float *matrix,
                             float *origin, float *direction, float travel,
                             float radius)
{
    float length_squared;
    float length;

    length_squared = matrix[0] * matrix[0] + matrix[1] * matrix[1]
                   + matrix[2] * matrix[2];
    length = sqrtf(length_squared);
    return (unsigned char)func_0E1A68(mins, maxs, matrix, matrix + 3, matrix + 6,
                                      matrix + 9, origin, direction, travel,
                                      length_squared, radius * length);
}

int func_0F94B0(char *member, float *origin, float *direction, float travel,
                float radius)
{
    Owner *owner = (Owner *)(member - 0x50);
    CollisionMesh *mesh = owner->mesh;
    float hit_point[3];
    float distance_squared;
    float hit_travel;

    if (Second(mesh->mins, mesh->maxs, owner->matrix, origin, direction,
               travel, radius) == 0 ||
        func_0DB020(&distance_squared, &hit_travel, hit_point, origin, direction,
                    travel, radius, mesh, owner->matrix, D_002F3E14) == 0)
        return 0;
    return 1;
}
