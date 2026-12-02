/* USA LEVEL_01.REL:0x004098. gnu-ee-trial links 1260 of 1360 bytes.
 * 327 differing words, first at +0x0. No matching credit.
 * Compare the camera-state reload and wrapped-angle branches before retrying the float scheduling.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char reserved[0x40];
    unsigned long flags;
    char reserved_48[0x0c];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    float offset_x;
    char reserved_7c[0x10];
    float offset_y;
    char reserved_90[0x10];
    float yaw;
    char reserved_a4[0x10];
    float pitch;
    char reserved_b8[0x14];
    float weight;
    float divisor;
    char reserved_d4[0x98];
    Vec3 position;
    char reserved_178[0xd8];
    Vec3 target;
    float radius;
    float angle_offset;
    char reserved_264[0xf0];
    float yaw_accumulator;
} CameraState;

extern CameraState *D_001EF254;
extern void func_001A88(float *, float, float, float, float);
extern float func_0013D8(void);
extern float atan2f(float, float);
extern float asinf(float);
extern float sqrtf(float);

static __inline__ float wrap_angle(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

void func_004098(void)
{
    CameraState *camera = D_001EF254;
    Vec3 origin;
    Vec3 delta;
    float planar[2];
    float ratio;
    float x, z, dx, dz;
    float radius, radius_sq;
    float error_sq;
    float desired;
    float back_yaw;
    float correction;

    if (!(camera->flags & 0x40000ul)) {
        camera->flags &= ~0x20ul;
    }
    if ((camera->flags & 0x20ul) || !(camera->flags & 0x40000ul)) {
        return;
    }

    origin.x = camera->position.x + camera->up.x * 0.3f;
    origin.y = camera->position.y + camera->up.y * 0.3f;
    origin.z = camera->position.z + camera->up.z * 0.3f;
    radius = camera->radius;
    radius_sq = radius * radius;
    ratio = camera->weight / camera->divisor;
    func_001A88(planar, camera->yaw, camera->pitch, camera->offset_x * ratio,
                 (camera->offset_y - 0.3f) * ratio);

    camera = D_001EF254;
    delta.x = camera->target.x - origin.x;
    delta.y = camera->target.y - origin.y;
    delta.z = camera->target.z - origin.z;
    x = delta.x * camera->right.x + delta.y * camera->right.y + delta.z * camera->right.z;
    z = delta.x * camera->forward.x + delta.y * camera->forward.y + delta.z * camera->forward.z;
    dx = planar[0] - x;
    dz = planar[1] - z;
    error_sq = dx * dx + dz * dz;
    if (error_sq <= 0.0001f) {
        return;
    }

    back_yaw = camera->yaw - 3.1415927f;
    desired = atan2f(z, x);
    if (radius_sq < error_sq) {
        float half_angle = asinf(radius / sqrtf(error_sq));
        float limit = func_0013D8() + D_001EF254->angle_offset;

        if (limit < 0.0f) {
            limit = 0.0f;
        } else if (3.1415927f < limit) {
            limit = 3.1415927f;
        }
        if (!(limit < half_angle)) {
            float slack = limit - half_angle;
            float left = desired - slack;
            float right = desired + slack;
            if (wrap_angle(back_yaw - left) < 0.0f) {
                desired = left;
            } else if (!(0.0f <= wrap_angle(right - back_yaw))) {
                desired = right;
            } else {
                return;
            }
        }
    }

    correction = wrap_angle(desired - back_yaw) * 0.6f;
    if (correction < -0.24434613f) {
        correction = -0.24434613f;
    } else if (0.24434613f < correction) {
        correction = 0.24434613f;
    }
    error_sq = x * x + z * z;
    if (error_sq < radius_sq && !(radius < 0.0101f)) {
        correction *= (sqrtf(error_sq) - 0.01f) / (radius - 0.01f);
    }
    D_001EF254->yaw += correction;
    D_001EF254->yaw_accumulator += correction;
}
