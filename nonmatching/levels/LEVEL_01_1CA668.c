/*
 * USA LEVEL_01:0x1CA668. Resolves the zip-line path, derives its endpoint
 * directions and registers the controller's spatial node.
 *
 * The LEVEL_01 trial links 640 of 696 bytes. The first difference is +0x00.
 * Establish the saved heading vector lifetime and compare its normalization with the path axis.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 point;
    float word0C;
} PathPoint;

typedef struct {
    unsigned char pad00[4];
    const PathPoint *points;
    unsigned char pad08[0x0C];
    unsigned short count;
} Path;

typedef union {
    unsigned int offset;
    const Path *path;
} PathReference;

typedef struct {
    Vec3 unitDirection;
    float word0C;
    Vec3 horizontalDirection;
    float word1C;
    PathReference reference;
    float length;
    float heading;
} ZipConfig;

typedef struct ZipController ZipController;

typedef struct {
    int word00;
    unsigned char pad04[0x0A];
    unsigned char type;
    unsigned char flags;
    ZipController *controller;
    int word14;
} SpatialNode;

struct ZipController {
    unsigned char pad00[0x20];
    Vec3 forward;
    float forwardW;
    Vec3 position;
    unsigned char pad3C[0x18];
    ZipConfig *config;
    SpatialNode *node;
};

extern unsigned char *D_00206D94;
extern unsigned char D_0022F6F8[];
extern float sqrtf(float value);
extern float atan2f(float y, float x);
extern float fmodf(float x, float y);
extern void func_095570(void *pool, SpatialNode *node, const Vec3 *lo, const Vec3 *hi,
                        unsigned int flags);

static __inline__ int rebasePath(PathReference *reference)
{
    unsigned int offset = reference->offset;
    if (offset == 0) {
        return 0;
    }
    reference->path = (const Path *)(D_00206D94 + offset);
    return 1;
}

int func_1CA668(ZipController *controller)
{
    ZipConfig *config = controller->config;
    const Path *path;
    int last;
    Vec3 *direction;
    float length, inverse, lengthSquared, heading;
    SpatialNode *node;

    if (!rebasePath(&config->reference)) {
        return 0;
    }

    path = config->reference.path;
    last = path->count - 1;
    direction = &config->horizontalDirection;
    direction->x = path->points[last].point.x - path->points[0].point.x;
    direction->y = path->points[last].point.y - path->points[0].point.y;
    direction->z = path->points[last].point.z - path->points[0].point.z;
    length = sqrtf(direction->x * direction->x + direction->y * direction->y
                    + direction->z * direction->z);
    inverse = 1.0f / length;
    config->unitDirection.x = inverse * direction->x;
    config->unitDirection.y = inverse * direction->y;
    config->unitDirection.z = inverse * direction->z;
    config->length = length;

    direction->y = 0.0f;
    lengthSquared = direction->x * direction->x + direction->y * direction->y
                    + direction->z * direction->z;
    if (!(lengthSquared < 2.384185791015625e-7f)) {
        inverse = 1.0f / sqrtf(lengthSquared);
        direction->x *= inverse;
        direction->y *= inverse;
        direction->z *= inverse;
    }

    heading = fmodf(atan2f(controller->forward.z, controller->forward.x) + 3.141592741f,
                    6.283185482f);
    if (heading < -3.141592741f) {
        heading += 6.283185482f;
    } else if (3.141592741f <= heading) {
        heading -= 6.283185482f;
    }
    config->heading = heading;
    node = controller->node;
    node->type = 5;
    node->controller = controller;
    node->word14 = 0;
    node->word00 = 0;
    node->flags = 0;
    func_095570(D_0022F6F8, node, &controller->position, &controller->position, 0x1430);
    return 1;
}
