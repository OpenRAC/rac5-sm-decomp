/* RAC5 role
 * Symbol: func_01E310
 * Name: PushSphereOutOfShapes
 * Kind: descriptive
 * Subsystem: Collision / Shapes
 * Confidence: high
 * Behavior: Tests a sphere against a list of 40-byte shape records (sphere,
 *   capsule and box) placed by a matrix. Each hit lowers the remaining radius
 *   and writes the contact position and the surface normal; the last radius is
 *   written out and the return value tells whether any shape was hit.
 * Evidence: Record kinds 0, 4 and 5 select a sphere test, func_116FB8
 *   (sphere against a vertical capsule) and func_1167B8 (closest point on an
 *   oriented box); func_11EF40 moves the shape center into world space.
 *   D_00201A88 supplies the normal when the distance is almost zero. The
 *   sphere case compares the root of the squared distance with a squared
 *   reach, as in the original.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x01E310; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x01E310 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    float w0;
    Vec3 up;
    float w1;
    Vec3 forward;
    float w2;
    Vec3 position;
    float w3;
} Matrix4;

typedef struct {
    Vec3 center;
    float pad_0C;
    union {
        struct {
            float radius;
            float height;
        } round;
        Vec3 half_size;
    } size;
} Shape;

typedef struct {
    int kind;
    Shape shape;
    char pad_20[8];
} ShapeRecord;

extern Vec3 D_00201A88;
extern float sqrtf(float x);
extern void func_11EF40(Vec3 *out, const Matrix4 *matrix, const Vec3 *point);
extern int func_116FB8(float radius, float shape_radius, float height, float *depth, Vec3 *position,
                       Vec3 *normal, const Vec3 *point, const Vec3 *center);
extern float func_1167B8(Vec3 *closest, const Vec3 *center, const Vec3 *half_size, const Vec3 *right,
                         const Vec3 *up, const Vec3 *forward, const Vec3 *point);

int func_01E310(float radius, float *radius_out, Vec3 *position_out, Vec3 *normal_out,
                const Vec3 *point, ShapeRecord *record, int count, const Matrix4 *matrix)
{
    Vec3 center;
    Vec3 delta;
    Vec3 normal;
    Vec3 offset;
    ShapeRecord *end = record + count;
    float scale_sq = matrix->right.x * matrix->right.x
                   + matrix->right.y * matrix->right.y
                   + matrix->right.z * matrix->right.z;
    float depth_left = radius;
    int hit = 0;

    for (; record != end; record++) {
        switch (record->kind) {
        case 0: {
            Shape *shape = &record->shape;
            float scale = sqrtf(scale_sq);
            float shape_radius = shape->size.round.radius * scale;
            float distance_sq;
            float reach;

            func_11EF40(&center, matrix, &shape->center);
            delta.x = point->x - center.x;
            delta.y = point->y - center.y;
            delta.z = point->z - center.z;
            distance_sq = sqrtf(delta.x * delta.x
                              + delta.y * delta.y
                              + delta.z * delta.z);
            reach = depth_left + shape_radius;
            if (distance_sq < reach * reach) {
                if (distance_sq < 2.3841858e-7f) {
                    depth_left = 0.0f;
                    normal_out->x = D_00201A88.x;
                    normal_out->y = D_00201A88.y;
                    normal_out->z = D_00201A88.z;
                    position_out->x = point->x;
                    position_out->y = point->y;
                    position_out->z = point->z;
                } else {
                    float length = sqrtf(distance_sq);
                    float gap = length - shape_radius;
                    float inverse = 1.0f / length;
                    float depth;

                    normal.x = inverse * delta.x;
                    normal.y = inverse * delta.y;
                    normal.z = inverse * delta.z;
                    depth_left = (gap + __builtin_fabsf(gap)) * 0.5f;
                    depth = -depth_left;
                    position_out->x = point->x + normal.x * depth;
                    position_out->y = point->y + normal.y * depth;
                    position_out->z = point->z + normal.z * depth;
                    normal_out->x = normal.x;
                    normal_out->y = normal.y;
                    normal_out->z = normal.z;
                }
                hit = 1;
            }
            break;
        }
        case 4: {
            Shape *shape = &record->shape;
            float scale = sqrtf(scale_sq);
            float shape_radius = shape->size.round.radius * scale;
            float height = shape->size.round.height * scale;

            func_11EF40(&center, matrix, &shape->center);
            if (func_116FB8(depth_left, shape_radius, height, &depth_left, position_out, normal_out,
                            point, &center) != 0)
                hit = 1;
            break;
        }
        case 5: {
            Shape *shape = &record->shape;
            float distance_sq;

            func_11EF40(&center, matrix, &shape->center);
            distance_sq = func_1167B8(&delta, &center, &shape->size.half_size, &matrix->right,
                                      &matrix->up, &matrix->forward, point);
            if (distance_sq < depth_left * depth_left) {
                if (distance_sq < 2.3841858e-7f) {
                    depth_left = 0.0f;
                    position_out->x = point->x;
                    position_out->y = point->y;
                    position_out->z = point->z;
                    normal_out->x = D_00201A88.x;
                    normal_out->y = D_00201A88.y;
                    normal_out->z = D_00201A88.z;
                } else {
                    float length = sqrtf(distance_sq);
                    float inverse;

                    offset.x = delta.x - point->x;
                    offset.y = delta.y - point->y;
                    offset.z = delta.z - point->z;
                    position_out->x = delta.x;
                    position_out->y = delta.y;
                    position_out->z = delta.z;
                    depth_left = length;
                    inverse = -1.0f / length;
                    normal_out->x = inverse * offset.x;
                    normal_out->y = inverse * offset.y;
                    normal_out->z = inverse * offset.z;
                }
                hit = 1;
            }
            break;
        }
        }
    }
    *radius_out = depth_left;
    return hit;
}
