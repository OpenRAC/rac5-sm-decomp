/* USA LEVEL_01.REL, 0x0627D8. Adjust the camera relative to the
 * reference direction and update its two normalized basis vectors. */
typedef struct {
    float x, y, z;
} CameraVector;

typedef struct {
    unsigned char reserved_00[0x30];
    CameraVector position;
    unsigned char reserved_3c[0x200 - 0x3C];
    CameraVector first_axis;
    unsigned char reserved_20c[4];
    CameraVector second_axis;
    unsigned char reserved_21c[0x20];
    float axis_scale;
} Camera;

typedef struct {
    CameraVector direction;
    unsigned char reserved_0c[0x128 - 0xC];
    float response;
} CameraGlobals;

extern CameraGlobals D_00238F78;
extern CameraVector D_00217E88;
extern float sqrtf(float);

static __inline__ void normalize(CameraVector *axis)
{
    float length = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;

    if (!(length < 0.0000002384185791015625f)) {
        float scale = 1.0f / sqrtf(length);

        axis->x *= scale;
        axis->y *= scale;
        axis->z *= scale;
    }
}

static __inline__ float unit_interval(float value)
{
    if (value < 0.0f)
        return 0.0f;
    if (1.0f < value)
        return 1.0f;
    return value;
}

void func_0627D8(Camera *camera)
{
    CameraVector cross, axis;
    const CameraVector *direction = &D_00238F78.direction;
    const CameraVector *reference = &D_00217E88;
    float amount, axis_amount, tilt, scale;

    if (!camera)
        return;
    if (__builtin_fabsf(direction->x - reference->x) <= 0.009999999776482582f &&
        __builtin_fabsf(direction->y - reference->y) <= 0.009999999776482582f &&
        __builtin_fabsf(direction->z - reference->z) <= 0.009999999776482582f)
        return;

    cross.x = direction->y * reference->z - direction->z * reference->y;
    cross.y = direction->z * reference->x - direction->x * reference->z;
    cross.z = direction->x * reference->y - direction->y * reference->x;
    axis.x = cross.y * direction->z - cross.z * direction->y;
    axis.y = cross.z * direction->x - cross.x * direction->z;
    axis.z = cross.x * direction->y - cross.y * direction->x;
    normalize(&axis);

    if (axis.y > 0.0f) {
        axis.x = -axis.x;
        axis.y = -axis.y;
        axis.z = -axis.z;
    }

    tilt = __builtin_fabsf(axis.y);
    amount = unit_interval((tilt - 0.44999998807907104f) / 0.10000002384185791f);
    axis_amount = unit_interval((tilt - 0.4000000059604645f) / 0.09999999403953552f);
    D_00238F78.response = unit_interval((0.4000000059604645f - tilt) / 0.09999999403953552f);

    amount *= 0.20000001788139343f;
    camera->position.x += axis.x * amount;
    camera->position.y += axis.y * amount;
    camera->position.z += axis.z * amount;

    axis_amount *= 0.020000001415610313f;
    axis.x *= axis_amount;
    axis.y *= axis_amount;
    axis.z *= axis_amount;
    scale = camera->axis_scale;
    camera->first_axis.x = axis.x + camera->first_axis.x * scale;
    camera->first_axis.y = axis.y + camera->first_axis.y * scale;
    camera->first_axis.z = axis.z + camera->first_axis.z * scale;
    camera->second_axis.x = axis.x + camera->second_axis.x * scale;
    camera->second_axis.y = axis.y + camera->second_axis.y * scale;
    camera->second_axis.z = axis.z + camera->second_axis.z * scale;
    normalize(&camera->first_axis);
    normalize(&camera->second_axis);
}

/* Local linked comparison at LEVEL_01: 1228 of 1504 bytes,
 * 364 differing words, first at +0x0. Recover the original
 * three-field stack copies and the clamp expression lifetimes.
 */
