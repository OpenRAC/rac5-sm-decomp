/* RAC5 role
 * Symbol: func_1B0B88
 * Name: ActivateZipLineController
 * Kind: descriptive
 * Subsystem: Objects / Zip line
 * Confidence: high
 * Behavior: Activates a zip line. It resolves the stored path and returns 0
 *   when there is none. From the first and the last point of the path it
 *   derives the length and the unit axis of the line, then flattens and
 *   normalizes the horizontal direction. It stores the heading of the object,
 *   turned by half a turn and wrapped to the range from minus pi to pi,
 *   prepares the proxy node, registers it at the position of the object and
 *   returns 1.
 * Evidence: The class table names the slot ZipLineController::activate.
 *   D_001F0894 is the base added to stored links, sqrtf, atan2f and fmodf give
 *   length and heading, and func_091CC8 adds the node to the grid D_00216E78.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1B0B88; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1B0B88 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    Vec3 axis;
    float pad0C;
    Vec3 level;
    float pad1C;
    Path *path;
    float length;
    float heading;
} ZipLine;

typedef struct Object Object;

typedef struct {
    int w00;
    char pad04[0x0A];
    unsigned char kind;
    unsigned char set;
    Object *owner;
    int link;
} Node;

struct Object {
    char pad00[0x20];
    Vec4 forward;
    Vec4 position;
    char pad40[0x14];
    ZipLine *line;
    Node *node;
};

typedef struct {
    char pad00[0x68];
} Grid;

extern int D_001F0894;
extern Grid D_00216E78[];
extern float sqrtf(float value);
extern float atan2f(float y, float x);
extern float fmodf(float x, float y);
extern void func_091CC8(Grid *grid, Node *node, const Vec4 *low, const Vec4 *high, unsigned int flags);

static __inline__ int Relocate(Path **path)
{
    if (*path == 0)
        return 0;
    *path = (Path *)(D_001F0894 + (int)*path);
    return 1;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float RescaleTo(Vec3 *d, const Vec3 *v, float size)
{
    float square = Dot(v, v);
    float length = sqrtf(square);
    float scale = size / length;

    d->x = scale * v->x;
    d->y = scale * v->y;
    d->z = scale * v->z;
    return length;
}

static __inline__ void Rescale(Vec3 *v, float size)
{
    float square = Dot(v, v);
    float scale;

    if (!(square < 2.384185791015625e-07f)) {
        scale = size / sqrtf(square);
        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ float WrapAngle(float angle)
{
    float r = fmodf(angle, 6.2831854820251465f);

    if (r < -3.1415927410125732f) {
        r += 6.2831854820251465f;
    } else if (r >= 3.1415927410125732f) {
        r -= 6.2831854820251465f;
    }
    return r;
}

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ float Heading(const Vec4 *forward)
{
    Vec4 level;

    Copy4(&level, forward);
    level.y = 0.0f;
    return WrapAngle(atan2f(level.z, level.x) + 3.1415927410125732f);
}

int func_1B0B88(Object *object)
{
    ZipLine *line = object->line;
    Path *path;
    Node *node;
    int last;

    if (Relocate(&line->path) == 0)
        return 0;
    path = line->path;
    last = path->count - 1;
    line->level.x = path->points[last].x - path->points[0].x;
    line->level.y = path->points[last].y - path->points[0].y;
    line->level.z = path->points[last].z - path->points[0].z;
    line->length = RescaleTo(&line->axis, &line->level, 1.0f);
    line->level.y = 0.0f;
    Rescale(&line->level, 1.0f);
    line->heading = Heading(&object->forward);
    node = object->node;
    node->kind = 5;
    node->owner = object;
    node->link = 0;
    node->w00 = 0;
    node->set = 0;
    func_091CC8(D_00216E78, node, &object->position, &object->position, 0x1430);
    return 1;
}
