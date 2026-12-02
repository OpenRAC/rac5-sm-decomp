/* USA LEVEL_01.REL:1AC288. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 1172 of 1256 bytes, 309 differing words. First byte at +0x0.
 * Reopen when the angle state ownership and order of basis initialization can
 * be tied to a neighboring accepted caller.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct Object Object;

typedef struct {
    char pad_00[0x14];
    Object *target;
    Vec3 direction;
    char pad_24[4];
    float pitch, yaw;
    unsigned short turn_rate;
} AimState;

struct Object {
    Vec4 basis[3];
    Vec4 position;
    char pad_40[0x18];
    AimState *aim;
    char pad_5c[8];
    unsigned int flags;
};

extern const Vec3 D_00226DE0;
extern const float D_00226E30[];
extern void func_0807B0(Object *object, Vec3 *position, int mode, int index);
extern void func_126420(float yaw, float pitch, Vec4 *matrix);
extern void func_125D40(Vec3 *out, const Vec4 *matrix, const Vec3 *in);
extern float sqrtf(float value);
extern float atan2f(float y, float x);

static __inline__ float wrap_angle(float angle)
{
    if (3.1415927f < angle)
        angle -= 6.2831855f;
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

void func_1AC288(Object *object)
{
    Vec4 position = object->position;
    AimState *aim = object->aim;
    Vec3 direction;
    float squared;

    if (aim->target != 0) {
        if (aim->target->flags & 6u)
            aim->target = 0;
        if (aim->target != 0) {
            float change, upper, lower;

            func_0807B0(aim->target, &direction, 0, 0);
            direction.x -= object->position.x;
            direction.y -= object->position.y;
            direction.z -= object->position.z;
            change = wrap_angle(atan2f(direction.x, direction.z) - aim->yaw);
            if (change <= 1.5707964f && !(change < -1.5707964f)) {
                upper = D_00226E30[aim->turn_rate];
                lower = -upper;
                change = *(change < lower ? &lower : change <= upper ? &change : &upper);
                aim->yaw = wrap_angle(aim->yaw + change);

                change = wrap_angle(atan2f(-direction.y,
                           sqrtf(direction.x * direction.x + direction.z * direction.z)) - aim->pitch);
                change = *(change < lower ? &lower : upper < change ? &upper : &change);
                aim->pitch = wrap_angle(aim->pitch + change);
                func_126420(aim->yaw, aim->pitch, object->basis);

                object->position.x = 0.0f;
                object->position.w = 1.0f;
                object->position.y = 0.0f;
                object->position.z = 0.0f;
                object->position = position;
            } else {
                aim->target = 0;
            }
        }
    }

    direction = D_00226DE0;
    func_125D40(&aim->direction, object->basis, &direction);
    squared = aim->direction.x * aim->direction.x + aim->direction.y * aim->direction.y
            + aim->direction.z * aim->direction.z;
    if (!(squared < 2.3841858e-7f)) {
        float inverse = 1.0f / sqrtf(squared);
        aim->direction.x *= inverse;
        aim->direction.y *= inverse;
        aim->direction.z *= inverse;
    }
}
