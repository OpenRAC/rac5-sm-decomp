/* USA LEVEL_01.REL 0x033800, 752-byte retail body.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 756 bytes with 90 differing words,
 * first difference +0x3C in LEVEL_01.
 * Recover the six planar vector lifetimes around 015A10 and the fallback
 * branches. The divpad body is four bytes larger, so inspect those remaining
 * words and the fallback offsets together.
 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[4];
    float right_x;
    char pad8[4];
    float right_z;
    char pad10[0x14];
    float forward_x;
    char pad28[4];
    float forward_z;
    char pad30[4];
    float center_x;
    char pad38[4];
    float center_z;
} Box;

extern float sqrtf(float);
extern unsigned char func_084B48(Box *, float *, float *);
extern void func_015A10(float, float, Vec2 *, Vec2 *, Vec2 *, Vec2 *, Vec2 *, Vec2 *);

void func_033800(Box *box, Vec3 *out, Vec3 *position, const Vec2 *reference)
{
    Vec2 sample, normal, tangent, center, current, resolved;
    float normal_length, tangent_length, length_squared, inverse;
    unsigned int side = func_084B48(box, &position->x, &position->z);

    if (side == 0)
        return;

    sample = *reference;
    func_084B48(box, &sample.x, &sample.z);
    if (side - 1 < 2) {
        tangent.x = box->forward_x;
        tangent.z = box->forward_z;
        if (side == 1) {
            normal.x = -box->right_x;
            normal.z = -box->right_z;
        } else {
            normal.x = box->right_x;
            normal.z = box->right_z;
        }
    } else {
        tangent.x = box->right_x;
        tangent.z = box->right_z;
        if (side == 5) {
            normal.x = -box->forward_x;
            normal.z = -box->forward_z;
        } else {
            normal.x = box->forward_x;
            normal.z = box->forward_z;
        }
    }

    length_squared = normal.x * normal.x + normal.z * normal.z;
    if (length_squared < 0x1p-22f) {
        normal_length = 0.0f;
    } else {
        normal_length = sqrtf(length_squared);
        inverse = 1.0f / normal_length;
        normal.x *= inverse;
        normal.z *= inverse;
    }

    length_squared = tangent.x * tangent.x + tangent.z * tangent.z;
    tangent_length = 0.0f;
    if (!(length_squared < 0x1p-22f)) {
        tangent_length = sqrtf(length_squared);
        inverse = 1.0f / tangent_length;
        tangent.x *= inverse;
        tangent.z *= inverse;
    }

    center.x = box->center_x;
    center.z = box->center_z;
    current.x = position->x;
    current.z = position->z;
    func_015A10(normal_length, tangent_length, &resolved, &current, &sample,
                &center, &normal, &tangent);
    resolved.x -= position->x;
    out->x = resolved.x;
    resolved.z -= position->z;
    out->z = resolved.z;
    length_squared = resolved.x * resolved.x + resolved.z * resolved.z;
    if (!(length_squared < 0x1p-22f)) {
        inverse = 1.0f / sqrtf(length_squared);
        out->x *= inverse;
        out->z *= inverse;
    }
    out->y = 0.0f;
}
