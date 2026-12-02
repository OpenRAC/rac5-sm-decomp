/* USA LEVEL_01.REL:0x198390. 1116 of 1168 bytes, 286 differing words starting at +0x00 with gnu-ee-trial-divpad.
 * Trace the actor dispatcher and recover the cached path-point loads.
 */
typedef struct { float x, y, z, w; } Vec4;
typedef struct Actor Actor;

typedef struct {
    char reserved[4];
    Vec4 *points;
} Path;

typedef struct {
    Path *path;
    float speed;
} Config;

typedef struct {
    char reserved[0xC];
    unsigned int solid, query, interaction;
    char reserved_18[0x34 - 0x18];
} ModelEntry;

typedef struct {
    char reserved[4];
    ModelEntry *entries;
    char reserved_08[0x3F - 8];
    unsigned char extra_flags;
} Model;

typedef struct Node Node;
struct Node {
    Node *next;
    char reserved[0xE - 4];
    unsigned char kind, far;
    Actor *actor;
    Node **prev;
    float timer;
    float x, y, z;
    unsigned int value;
    unsigned char state, pending;
};

typedef struct {
    char reserved[8];
    float rate;
} Animation;

typedef struct { char reserved[0x68]; } Pool;

struct Actor {
    Vec4 right, up, forward, pos;
    Model *model;
    unsigned char index, action;
    char reserved_46[2];
    Animation *animation;
    char reserved_4c[8];
    Config *config;
    Node *node;
    char reserved_5c[8];
    unsigned int flags;
    char reserved_68[0x76 - 0x68];
    unsigned char color_lo, color_hi;
};

extern const Vec4 D_00217E88;
extern Pool D_0022F6F8[2];
extern float sqrtf(float x);
extern int rand(void);
extern float func_07CC28(Actor *actor, unsigned int index);
extern int func_081D90(Vec4 *lo, Vec4 *hi, Actor *actor);
extern void func_095570(Pool *pool, Node *node, Vec4 *lo, Vec4 *hi, unsigned int flags);

static __inline__ float SquareLength(Vec4 *vec)
{
    return vec->x * vec->x + vec->y * vec->y + vec->z * vec->z;
}

int func_198390(Actor *actor)
{
    Config *config = actor->config;
    Path *path = config->path;
    float length2;
    float inv;
    Node *node;
    ModelEntry *entry;
    unsigned int flags;
    Vec4 lo, hi;

    if (path == 0 || __builtin_fabsf(config->speed) <= 0.00001f)
        return 0;

    actor->pos.x = path->points[0].x;
    actor->pos.y = path->points[0].y;
    actor->pos.z = path->points[0].z;
    actor->forward.x = path->points[1].x - path->points[0].x;
    actor->forward.y = path->points[1].y - path->points[0].y;
    actor->forward.z = path->points[1].z - path->points[0].z;
    length2 = SquareLength(&actor->forward);
    if (!(length2 < 2.384185791015625e-7f)) {
        inv = 1.0f / sqrtf(length2);
        actor->forward.x *= inv;
        actor->forward.y *= inv;
        actor->forward.z *= inv;
    }

    actor->right.x = D_00217E88.y * actor->forward.z - D_00217E88.z * actor->forward.y;
    actor->right.y = D_00217E88.z * actor->forward.x - D_00217E88.x * actor->forward.z;
    actor->right.z = D_00217E88.x * actor->forward.y - D_00217E88.y * actor->forward.x;
    actor->right.w = 0.0f;
    length2 = SquareLength(&actor->right);
    if (!(length2 < 2.384185791015625e-7f)) {
        inv = 1.0f / sqrtf(length2);
        actor->right.x *= inv;
        actor->right.z *= inv;
        actor->right.y *= inv;
    }

    actor->up.x = actor->forward.y * actor->right.z - actor->forward.z * actor->right.y;
    actor->up.y = actor->forward.z * actor->right.x - actor->forward.x * actor->right.z;
    actor->up.z = actor->forward.x * actor->right.y - actor->forward.y * actor->right.x;
    actor->up.w = 0.0f;
    func_07CC28(actor, 0);
    actor->animation->rate = (float)rand() * 4.6566128730773926e-10f * 0.5f + 1.8f;
    actor->color_hi = 0x30;
    node = actor->node;
    actor->color_lo = 0x3A;
    actor->action = 0;
    node->x = 0.0f;
    node->z = 0.0f;
    node->y = 0.0f;
    node->state = 0;
    node->pending = 0;
    node->value = 0;
    node->timer = (float)rand() * 4.6566128730773926e-10f * 12.0f + 3.0f;

    actor->flags |= 0x1400;
    node->actor = actor;
    node->kind = 2;
    node->prev = 0;
    node->next = 0;

    entry = &actor->model->entries[actor->index];
    flags = (actor->flags & 0x1420) | 1;
    if (entry->solid)
        flags |= 0x80;
    if (entry->query)
        flags |= 0x100;
    if (entry->interaction)
        flags |= 0x200;
    if (actor->model->extra_flags == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    if (func_081D90(&lo, &hi, actor)) {
        int far = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;

        node->far = far;
        func_095570(&D_0022F6F8[far], node, &lo, &hi, flags);
    }
    return 1;
}
