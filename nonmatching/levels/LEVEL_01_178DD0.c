/* USA LEVEL_01.REL:0x178DD0, retained C attempt.
 * Updates fog for the camera inside the configured volume.
 * pinned / gnu-ee-trial, -O2 -G0.
 * Linked 1140 of 1264 bytes, 314 differing words, first at +0x0.
 * Reopen with the shape-specific floating-point lifetimes and
 * independent bindings for the camera, matrix and fallback position.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    unsigned int type_id;
    struct {
        Vec3 axis;
        float w;
    } basis[3];
    char pad_34[0x10];
    Matrix inverse;
    char pad_84[4];
    unsigned char shape;
} FogVolume;

typedef struct {
    float near_distance, far_distance;
    unsigned char red, green, blue;
    char pad_0B;
} FogProperties;

typedef struct {
    FogVolume *volume;
    FogProperties first, second;
} FogConfig;

typedef struct {
    char pad_00[0x54];
    FogConfig *config;
} FogMoby;

extern Vec3 D_00217E78;
extern void func_001000(unsigned int);
extern char *func_0011D8(void);
extern void func_125E78(Vec3 *, Matrix *, Vec3 *);
extern void FOG_SetProperties__FUiffUif(unsigned int, float, float, unsigned int, float);
extern float sqrtf(float);

static inline int in_unit_interval(float x)
{
    return -1.0f <= x && x <= 1.0f;
}

static inline float axis_length(const Vec3 *axis)
{
    return sqrtf(axis->x * axis->x + axis->y * axis->y + axis->z * axis->z);
}

void func_178DD0(FogMoby *object, float dt)
{
    FogConfig *config = object->config;
    FogVolume *volume = config->volume;
    Vec3 local;
    Vec3 *camera_position;
    char *camera;
    float first_weight, second_weight, size;
    float near_distance, far_distance;
    float x, y, z;
    unsigned int red, green, blue, color;

    func_001000(0);
    camera = func_0011D8();
    camera_position = camera != 0 ? (Vec3 *)(camera + 0x30) : &D_00217E78;
    func_125E78(&local, &volume->inverse, camera_position);

    x = local.x;
    y = local.y;
    z = local.z;
    size = 0.0f;
    if (volume->shape == 0) {
        if (!(in_unit_interval(x) && in_unit_interval(y) && in_unit_interval(z)))
            return;
        first_weight = (x + 1.0f) * 0.5f;
        second_weight = 1.0f - first_weight;
        size = axis_length(&volume->basis[0].axis);
        size *= axis_length(&volume->basis[1].axis);
        size *= axis_length(&volume->basis[2].axis);

        red = (unsigned char)(int)(config->first.red * first_weight + config->second.red * second_weight);
        green = (unsigned char)(int)(config->first.green * first_weight + config->second.green * second_weight);
        blue = (unsigned char)(int)(config->first.blue * first_weight + config->second.blue * second_weight);
        near_distance = config->first.near_distance * first_weight + config->second.near_distance * second_weight;
        far_distance = config->first.far_distance * first_weight + config->second.far_distance * second_weight;
    } else {
        if (volume->shape == 1) {
            if (!(x * x + y * y + z * z <= 1.0f))
                return;
        } else if (volume->shape == 2) {
            if (!(in_unit_interval(y) && x * x + z * z <= 1.0f))
                return;
        } else {
            return;
        }

        second_weight = 0.0f;
        red = (unsigned char)(int)(config->first.red + config->second.red * second_weight);
        green = (unsigned char)(int)(config->first.green + config->second.green * second_weight);
        blue = (unsigned char)(int)(config->first.blue + config->second.blue * second_weight);
        near_distance = config->first.near_distance + config->second.near_distance * second_weight;
        far_distance = config->first.far_distance + config->second.far_distance * second_weight;
    }

    color = red | (green << 8) | (blue << 16);
    FOG_SetProperties__FUiffUif(0, near_distance, far_distance, color, size);
}
