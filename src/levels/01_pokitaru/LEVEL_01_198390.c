/* RAC5 role
 * Symbol: func_198390
 * Name: ActivatePathAnimal
 * Kind: descriptive
 * Subsystem: Moby classes / PathAnimal
 * Confidence: high
 * Behavior: Activate callback of the animal that walks on a path. It returns
 *   0 when there is no path or the speed is nearly 0. Otherwise it puts the
 *   animal on the first path point, builds its orientation from the direction
 *   to the second point and an up vector, starts animation 0 at a random rate
 *   between 1.8 and 2.3, clears the movement state and picks a random delay
 *   between 3 and 15. It then enters the animal's box into the coarse or the
 *   fine collision grid and returns 1.
 * Evidence: The function is the activate slot of the PathAnimal class. The
 *   path is a list of 16-byte points read from the parameters, D_00217E88 is
 *   the up vector of both cross products, func_081D90 gives the bounding box
 *   and func_095570 files the node in one of the two grids at D_0022F6F8. The
 *   meaning of the two timers set to 0x30 and 0x3A is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x198390; one complete USA placement
 */

/* LEVEL_01.REL:0x198390 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x0C];
    int flag_0C;
    int flag_10;
    int flag_14;
    char pad_18[0x1C];
} ModelEntry;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    int w00;
    Vec4 *points;
} Path;

typedef struct {
    Path *path;
    float speed;
} Params;

typedef struct {
    char pad_00[8];
    float rate;
} Animation;

typedef struct {
    int next;
    char pad_04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    int link;
    float delay;
    Vec3 offset;
    float w28;
    unsigned char b2C;
    unsigned char b2D;
} Node;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char index;
    unsigned char state;
    char pad_46[2];
    Animation *animation;
    char pad_4C[8];
    Params *params;
    Node *node;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[0x0E];
    unsigned char timer_76;
    unsigned char timer_77;
};

typedef struct {
    char pad_00[0x68];
} Grid;

extern Vec3 D_00217E88;
extern Grid D_0022F6F8[];
extern float sqrtf(float x);
extern float fabsf(float x);
extern int rand(void);
extern float func_07CC28(Object *object, int animation);
extern int func_081D90(Vec4 *, Vec4 *, Object *);
extern void func_095570(Grid *, Node *, Vec4 *, Vec4 *, unsigned int);

static __inline__ int IsSmall(float value, float limit)
{
    return fabsf(value) <= limit;
}

static __inline__ float RandRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = Sqrt(square);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Clear(Vec3 *v)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
}

static __inline__ void InitNode(Node *node, Object *owner, int kind)
{
    node->owner = owner;
    node->kind = kind;
    node->link = 0;
    node->next = 0;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int flags = base | 1;

    if (entry->flag_0C != 0) {
        flags = base | 0x81;
    }
    if (entry->flag_10 != 0) {
        flags |= 0x100;
    }
    if (entry->flag_14 != 0) {
        flags |= 0x200;
    }
    if (object->model->kind == 1) {
        flags |= 0x800;
    }
    if ((object->flags >> 3) & 1) {
        flags |= 0x400;
    }
    return flags;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_081D90(&low, &high, node->owner) != 0) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_095570(&D_0022F6F8[far], node, &low, &high, flags);
    }
}

int func_198390(Object *object)
{
    Params *params = object->params;
    Path *path = params->path;
    Node *node;

    if (path == 0) {
        return 0;
    }
    if ((unsigned char)IsSmall(params->speed, 9.999999747378752e-06f)) {
        return 0;
    }
    Copy(&object->position, &path->points[0]);
    Sub(&object->forward, &path->points[1], &path->points[0]);
    Normalize(&object->forward);
    Cross(&object->right, &D_00217E88, (Vec3 *)&object->forward);
    object->right.w = 0.0f;
    Normalize(&object->right);
    Cross(&object->up, (Vec3 *)&object->forward, (Vec3 *)&object->right);
    object->up.w = 0.0f;
    func_07CC28(object, 0);
    object->animation->rate = RandRange(1.7999999523162842f, 2.299999952316284f);
    object->timer_77 = 0x30;
    object->timer_76 = 0x3A;
    object->state = 0;
    node = object->node;
    Clear(&node->offset);
    node->b2C = 0;
    node->b2D = 0;
    node->w28 = 0.0f;
    node->delay = RandRange(3.0f, 15.0f);
    object->flags |= 0x1400;
    InitNode(node, object, 2);
    AddNode(node, NodeFlags(object));
    return 1;
}
