/*
 * Tests model bounds and forwards caller outputs to collision resolution.
 *
 * USA LEVEL_15 and LEVEL_21 at 0x130960. gnu-ee-trial with gnu-ee-trial
 * (-quiet -O2 -G0) linked 420 of 404 body bytes at each placement, with 94
 * differing words and the first at +0x8.
 *
 * Reopen after tracing the callback dispatcher and verifying the stack
 * ownership and vector alignment of the temporary bounds.
 */
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad_00[0x34];
    Vec3 min;
    Vec3 max;
} CollisionModel;

typedef struct {
    Vec3 basis[3];
    Vec3 origin;
    char pad_30[0x58 - 0x30];
    CollisionModel *model;
    char part;
} CollisionObject;

extern void func_0EABF0(float *output, float *matrix, float *input);
extern int func_0E18B0(Vec3 *point, Vec3 *center, Vec3 *half_extent,
                      Vec3 *basis_x, Vec3 *basis_y, Vec3 *basis_z,
                      float radius_squared, float axis_length_squared);
extern int func_0D7930(Vec3 *out, Vec3 *center, Vec3 *half_extent, Vec3 *transformed,
                      Vec3 *point, CollisionModel *model, CollisionObject *object,
                      int flags, float radius);

static __inline__ void Midpoint(Vec3 *center, const Vec3 *min, const Vec3 *max)
{
    center->x = (min->x + max->x) * 0.5f;
    center->y = (min->y + max->y) * 0.5f;
    center->z = (min->z + max->z) * 0.5f;
}

unsigned char func_130960(Vec3 *out, Vec3 *hit, Vec3 *normal, char *part, Vec3 *point, float radius)
{
    CollisionObject *object = (CollisionObject *)(part - 0x5C);
    Vec3 *basis_y = &object->basis[1];
    Vec3 *basis_z = &object->basis[2];
    CollisionModel *model = object->model;
    Vec3 center, half_extent, transformed;
    float radius_squared = radius * radius;
    float axis_length_squared = basis_z->x * basis_z->x + basis_z->y * basis_z->y
                               + basis_z->z * basis_z->z;

    Midpoint(&center, &model->min, &model->max);
    half_extent.x = center.x - model->min.x;
    half_extent.y = center.y - model->min.y;
    half_extent.z = center.z - model->min.z;
    func_0EABF0(&transformed.x, &object->basis[0].x, &center.x);

    if ((unsigned char)func_0E18B0(point, &transformed, &half_extent, &object->basis[0],
                                 basis_y, basis_z, radius_squared, axis_length_squared) == 0)
        return 0;
    return func_0D7930(out, hit, normal, &center, point, model, object, 0, radius);
}
