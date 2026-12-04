/* USA LEVEL_16.REL:0x154500, 1268 bytes.
 * Update fog for cameras inside the configured volume.
 * gnu-ee-trial-divpad links 1276 bytes with 293 differing words from +0x0.
 * Recover per-shape color lifetimes and reconcile the boot fog prototype against the call-site ABI.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct Matrix Matrix;

typedef struct {
    char pad00[4];
    Vec3 axis_x;
    char pad10[4];
    Vec3 axis_y;
    char pad20[4];
    Vec3 axis_z;
    char pad30[0x14];
    char inverse_transform[0x44];
    unsigned char shape;
} Volume;

typedef struct {
    float near;
    float far;
    unsigned char r, g, b;
    char pad0B;
} FogValues;

typedef struct {
    Volume *volume;
    FogValues inner, outer;
} Fog;

typedef struct {
    char pad00[0x54];
    Fog *fog;
} Object;

extern void func_000BF0(unsigned int camera);
extern char *func_000DD0(void);
extern void func_1044F0(Vec3 *out, const Matrix *m, const Vec3 *v);
extern void FOG_SetProperties__FUiffUif(unsigned int camera, float near, float far,
                                       unsigned int color, float extent);
extern float sqrtf(float x);
extern Vec3 D_001CCD38;

static __inline__ float length_squared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

void func_154500(Object *object)
{
    Fog *fog = object->fog;
    Volume *volume = fog->volume;
    unsigned int camera;
    char *camera_record;
    const Vec3 *position;
    Vec3 local;
    float extent = 0.0f;
    float inside;
    float outside;
    float axis_x, axis_y, axis_z;
    unsigned int contains;
    unsigned char shape;
    float near;
    float far;
    unsigned int red, green, blue;

    for (camera = 0; camera < 2; camera++) {
        func_000BF0(camera);
        camera_record = func_000DD0();
        position = camera_record ? (Vec3 *)(camera_record + 0x30) : &D_001CCD38;
        func_1044F0(&local,
                    (const Matrix *)volume->inverse_transform, position);

        shape = volume->shape;

        contains = 0;
        switch (shape) {
        case 0:
            contains = -1.0f <= local.x && local.x <= 1.0f &&
                       -1.0f <= local.y && local.y <= 1.0f &&
                       -1.0f <= local.z && local.z <= 1.0f;
            if (contains) {
                inside = (local.x + 1.0f) * 0.5f;
                outside = 1.0f - inside;
                axis_x = sqrtf(length_squared(&volume->axis_x));
                axis_y = sqrtf(length_squared(&volume->axis_y));
                axis_z = sqrtf(length_squared(&volume->axis_z));
                extent = (axis_x * axis_y) * axis_z;
                red = (unsigned char)(int)(fog->inner.r * inside + fog->outer.r * outside);
                green = (unsigned char)(int)(fog->inner.g * inside + fog->outer.g * outside);
                blue = (unsigned char)(int)(fog->inner.b * inside + fog->outer.b * outside);
                near = fog->inner.near * inside + fog->outer.near * outside;
                far = fog->inner.far * inside + fog->outer.far * outside;
            }
            break;
        case 1:
            contains = length_squared(&local) <= 1.0f;
            break;
        case 2:
            contains = -1.0f <= local.y && local.y <= 1.0f &&
                       local.x * local.x + local.z * local.z <= 1.0f;
            break;
        default:
            break;
        }

        if (!contains)
            continue;

        if (shape != 0) {
            const float outside_weight = 0.0f;

            red = (unsigned char)(int)(fog->inner.r + fog->outer.r * outside_weight);
            green = (unsigned char)(int)(fog->inner.g + fog->outer.g * outside_weight);
            blue = (unsigned char)(int)(fog->inner.b + fog->outer.b * outside_weight);
            near = fog->inner.near + fog->outer.near * outside_weight;
            far = fog->inner.far + fog->outer.far * outside_weight;
        }
        FOG_SetProperties__FUiffUif(camera, near, far,
                                    (blue << 16) | (green << 8) | red, extent);
    }
}
