/* USA LEVEL_01.REL:0x1A6380. 1020 of 1116 bytes, 272 differing words starting at +0x00 with gnu-ee-trial-divpad.
 * Trace the initializer dispatcher and keep the horizontal path normalization separate.
 */
typedef struct { float x, y, z, w; } Vec4;
typedef struct {
    char reserved[4];
    Vec4 *points;
} Path;
typedef struct {
    char reserved[0x10];
    float forward_x, forward_z;
    union {
        unsigned int offset;
        Path *pointer;
    } path;
    char reserved_1c[0x38 - 0x1C];
    float phase, step;
    unsigned char active;
} Config;
typedef struct {
    Vec4 right, up, forward, pos;
    char reserved[5];
    unsigned char state;
    char reserved_46[0x54 - 0x46];
    Config *config;
    char reserved_58[0x64 - 0x58];
    unsigned int flags;
    char reserved_68[0x76 - 0x68];
    unsigned char color_lo, color_hi;
} Object;

extern unsigned char *D_00206D94;
extern const Vec4 D_00217E88;
extern float sqrtf(float);
extern float sinf(float);
extern int rand(void);

static __inline__ float RandomUnit(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

int func_1A6380(Object *object)
{
    Config *config = object->config;
    const float tau = 6.2831854820251465f;
    const float epsilon2 = 2.384185791015625e-7f;
    Path *path;
    Vec4 *points;
    float length2, length, inv;
    float y, scale;

    if (config->path.offset == 0)
        return 0;
    path = (Path *)(D_00206D94 + config->path.offset);
    config->path.pointer = path;

    points = path->points;
    object->pos.x = points[0].x;
    object->pos.y = points[0].y;
    object->pos.z = points[0].z;
    points = path->points;
    object->forward.x = points[1].x - points[0].x;
    object->forward.y = points[1].y - points[0].y;
    object->forward.z = points[1].z - points[0].z;
    length2 = object->forward.x * object->forward.x +
              object->forward.z * object->forward.z;
    length = 0.0f;
    if (!(length2 < epsilon2)) {
        length = sqrtf(length2);
        inv = 1.0f / length;
        object->forward.x *= inv;
        object->forward.z *= inv;
    }
    if (length == 0.0f)
        return 0;

    config->phase = RandomUnit() * tau;
    config->step = (tau / (RandomUnit() * 0.5f + 1.0f)) * 0.03333333507180214f;
    y = sinf(config->phase) * 0.12186934053897858f;
    object->forward.y = y;
    scale = sqrtf(1.0f - y * y);
    object->forward.x *= scale;
    object->forward.z *= scale;
    config->phase += config->step;
    if (config->phase > tau)
        config->phase -= tau;

    object->right.x = D_00217E88.y * object->forward.z - D_00217E88.z * object->forward.y;
    object->right.y = D_00217E88.z * object->forward.x - D_00217E88.x * object->forward.z;
    object->right.w = 0.0f;
    object->right.z = D_00217E88.x * object->forward.y - D_00217E88.y * object->forward.x;
    length2 = object->right.x * object->right.x + object->right.y * object->right.y +
              object->right.z * object->right.z;
    if (!(length2 < epsilon2)) {
        inv = 1.0f / sqrtf(length2);
        object->right.x *= inv;
        object->right.z *= inv;
        object->right.y *= inv;
    }
    object->up.x = object->forward.y * object->right.z - object->forward.z * object->right.y;
    object->up.y = object->forward.z * object->right.x - object->forward.x * object->right.z;
    object->up.z = object->forward.x * object->right.y - object->forward.y * object->right.x;
    object->up.w = 0.0f;

    config->forward_x = object->forward.x;
    config->active = 1;
    config->forward_z = object->forward.z;
    if (object->state == 0 || object->state == 3) {
        object->pos.y -= 0.5f;
        if (object->state == 3)
            object->flags |= 0x20;
    } else {
        object->pos.y -= 1.0f;
    }
    object->color_hi = 0x40;
    object->color_lo = 0x4A;
    return 1;
}
