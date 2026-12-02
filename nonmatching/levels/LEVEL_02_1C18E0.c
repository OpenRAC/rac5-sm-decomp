/* Rykan V, pinned: 1472/1364 bytes, first difference +0x0.
 * Recover the segment and orientation stack lifetimes and independently identify the local bindings for both placements.
 */

typedef struct GridNode GridNode;

typedef struct {
    char pad00[0x0C];
    unsigned int mask80;
    unsigned int mask100;
    unsigned int mask200;
    char pad18[0x1C];
} ModelPart;

typedef struct {
    char pad00[4];
    ModelPart *parts;
    char pad08[0x37];
    unsigned char flags;
} Model;

struct GridNode {
    GridNode *next;
    char pad04[0x0B];
    unsigned char pool;
    void *mesh;
    GridNode **link;
};

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 first;
    Vec3 second;
    Vec3 delta;
} Segment;

typedef struct {
    Vec3 right;
    char pad0c[4];
    Vec3 forward;
    char pad1c[4];
    Vec3 up;
    char pad2c[4];
    Vec3 position;
    char pad3c[4];
    Model *model;
    unsigned char part;
    unsigned char mode;
    char pad46[0x0E];
    Vec3 *velocity;
    GridNode *node;
    char pad5c[8];
    unsigned int flags;
} Object;

extern float D_003AF038;
extern int func_117C10(Segment *segment, int mask);
extern int func_1C1F78(Object *object, float *start, float *end);
extern char D_00246BF8[][0x68];
extern int func_088610(void *lower, void *upper, void *mesh);
extern void func_09BC40(void *pool, void *node, float *lower, float *upper, unsigned int flags);

static inline void Unlink(GridNode *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

static inline void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 2.3841858e-7f)) {
        float inverse = 1.0f / __builtin_sqrtf(length);
        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

static inline Vec3 Cross(Vec3 a, Vec3 b)
{
    Vec3 cross;
    cross.x = a.y * b.z - a.z * b.y;
    cross.y = a.z * b.x - a.x * b.z;
    cross.z = a.x * b.y - a.y * b.x;
    return cross;
}

void func_1C18E0(Object *object)
{
    Vec3 *velocity = object->velocity;
    GridNode *node = object->node;
    Segment segment;
    float lower[4], upper[4];
    Model *model;
    ModelPart *part;
    unsigned int flags;

    segment.first.x = object->position.x + object->forward.x * 0.1f;
    segment.first.y = object->position.y + object->forward.y * 0.1f;
    segment.first.z = object->position.z + object->forward.z * 0.1f;

    velocity->x *= D_003AF038;
    velocity->z *= D_003AF038;
    velocity->y += -0.011111112f;
    object->forward = *velocity;
    Normalize(&object->forward);
    object->right = Cross(object->forward, object->up);
    Normalize(&object->right);
    object->up = Cross(object->right, object->forward);
    object->position.x += velocity->x;
    object->position.y += velocity->y;
    object->position.z += velocity->z;

    segment.second.x = object->position.x + object->forward.x * 0.1f;
    segment.second.y = object->position.y + object->forward.y * 0.1f;
    segment.second.z = object->position.z + object->forward.z * 0.1f;
    segment.delta.x = segment.second.x - segment.first.x;
    segment.delta.y = segment.second.y - segment.first.y;
    segment.delta.z = segment.second.z - segment.first.z;
    if (func_117C10(&segment, 0) == -1) {
        lower[0] = segment.first.x;
        lower[1] = segment.first.y;
        lower[2] = segment.first.z;
        lower[3] = 1.0f;
        upper[0] = segment.second.x;
        upper[1] = segment.second.y;
        upper[2] = segment.second.z;
        upper[3] = 1.0f;
        if (func_1C1F78(object, lower, upper))
            return;
    } else {
        object->mode = 2;
        object->flags |= 0x400;
    }

    model = object->model;
    part = &model->parts[object->part];
    flags = (object->flags & 0x1420) | 1;
    if (part->mask80)
        flags |= 0x80;
    if (part->mask100)
        flags |= 0x100;
    if (part->mask200)
        flags |= 0x200;
    if (model->flags == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    if (func_088610(lower, upper, node->mesh)) {
        unsigned int pool = upper[0] - lower[0] > 8.0f || upper[2] - lower[2] > 8.0f;
        Unlink(node);
        node->pool = pool;
        func_09BC40(D_00246BF8[pool], node, lower, upper, flags);
    } else {
        Unlink(node);
    }
}
