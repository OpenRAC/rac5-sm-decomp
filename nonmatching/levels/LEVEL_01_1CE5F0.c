/*
 * USA LEVEL_01:0x1CE5F0. Updates the spring from a horizontal heading and
 * reports whether a hit normal points sufficiently against that heading.
 *
 * The LEVEL_01 trial links 752 of 760 bytes. The first difference is +0x1C.
 * Check the frame and transform types and recover the square-root result lifetime.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Heading;

typedef struct {
    float basis[9];
    float spring[4];
} SpringObject;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
} Frame;

typedef struct {
    unsigned char pad00[0x0C];
    float spring[3];
} SpringConfig;

extern float sqrtf(float value);
extern void func_1266E0(float *out, const float *source, int flag);
extern void func_125C08(Vec3 *out, const float *matrix, const Vec3 *vector);
extern void func_1CE8E8(SpringObject *object, Frame *frame, Heading *heading, float *spring);

int func_1CE5F0(SpringObject *object, Frame *frame, const Vec3 *point,
                SpringConfig *config, int hit, const Vec3 *hitPoint, const Vec3 *normal)
{
    Vec3 direction;
    Heading heading;
    float matrix[12];
    Vec3 localNormal;
    float inverse;
    int opposed = 0;

    direction.x = point->x - frame->position.x;
    direction.y = point->y - frame->position.y;
    direction.z = point->z - frame->position.z;
    func_1266E0(matrix, object->basis, 0);
    func_125C08(&direction, matrix, &direction);

    inverse = 1.0f / sqrtf(direction.x * direction.x + direction.z * direction.z);
    heading.x = inverse * direction.x;
    heading.z = inverse * direction.z;

    if (hit != 0) {
        float length;

        func_125C08(&localNormal, matrix, normal);
        localNormal.y = 0.0f;
        length = localNormal.x * localNormal.x + localNormal.z * localNormal.z;
        if (length < 2.384185791015625e-7f) {
            length = 0.0f;
        } else {
            length = sqrtf(length);
            inverse = 1.0f / length;
            localNormal.x = inverse * localNormal.x;
            localNormal.z = inverse * localNormal.z;
        }
        if (1.0e-5f < length) {
            float alignment = heading.x * localNormal.x + heading.z * localNormal.z;

            if (alignment <= -0.98480773f) {
                opposed = 1;
            } else if (alignment <= -0.17364818f) {
                float lengthSquared;

                heading.x += localNormal.x * -alignment;
                heading.z += localNormal.z * -alignment;
                lengthSquared = heading.x * heading.x + heading.z * heading.z;
                if (!(lengthSquared < 2.384185791015625e-7f)) {
                    inverse = 1.0f / sqrtf(lengthSquared);
                    heading.x = inverse * heading.x;
                    heading.z = inverse * heading.z;
                }
            }
        } else {
            float z = -heading.z;
            heading.z = heading.x;
            heading.x = z;
        }
    }

    func_1CE8E8(object, frame, &heading, config->spring);
    return opposed;
}
