/* USA LEVEL_15 / LEVEL_21, 0x0F9268, 368-byte body.
 * Isolated SN link with pinned/gnu-ee-trial and -O2 -G0.
 * 384 linked bytes, 89 differing words, first difference +0x0.
 * Find the actual indirect call slots and recover the original local frame,
 * vector access order and EE register lifetimes together.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 axis_x, axis_y, axis_z, translation; } Transform;
typedef struct { unsigned char bytes[4]; } HitFlags;
typedef struct Model {
    char pad00[0x34];
    Vec3 minimum;
    Vec3 maximum;
} Model;

extern void func_0EABF0(Vec3 *out, const Transform *transform, const Vec3 *in);
extern int func_0E18B0(const Vec3 *point, const Vec3 *center, const Vec3 *extent,
                        const Vec3 *axis_x, const Vec3 *axis_y, const Vec3 *axis_z,
                        float radius_squared, float axis_z_squared);
extern int func_0D7930(float *distance, Vec3 *point, Vec3 *normal, HitFlags *flags,
                        const Vec3 *center_or_point, const Model *model,
                        const Transform *transform, unsigned int mask, float radius);

typedef struct {
    Transform transform;
    char pad30[0x1C];
    const Model *model;
} CollisionPart;

unsigned char func_0F9268(const char *self, const Vec3 *test_point, float radius)
{
    Vec3 center __attribute__((aligned(16)));
    Vec3 extent __attribute__((aligned(16)));
    union { Vec3 point; HitFlags flags; } world __attribute__((aligned(16)));
    float distance;
    const Transform *transform = (const Transform *)(self - 0x50);
    const Vec3 *axis_z = &transform->axis_z;
    const Model *model = ((const CollisionPart *)transform)->model;
    float radius_squared = radius * radius;
    float axis_z_squared = axis_z->x * axis_z->x + axis_z->y * axis_z->y +
                           axis_z->z * axis_z->z;

    center.x = (model->minimum.x + model->maximum.x) * 0.5f;
    center.y = (model->minimum.y + model->maximum.y) * 0.5f;
    center.z = (model->minimum.z + model->maximum.z) * 0.5f;
    extent.x = center.x - model->minimum.x;
    extent.y = center.y - model->minimum.y;
    extent.z = center.z - model->minimum.z;
    func_0EABF0(&world.point, transform, &center);
    if ((unsigned char)func_0E18B0(test_point, &world.point, &extent, &transform->axis_x,
                                   &transform->axis_y, axis_z, radius_squared, axis_z_squared) == 0)
        return 0;
    return func_0D7930(&distance, &center, &extent, &world.flags,
                        test_point, model, transform, 0, radius);
}
