/* USA LEVEL_10:19BAA8, measured with gnu-ee-trial-divpad.
 * Linked 1160/1216 bytes; 284 differing words at fixed offsets, first word at +0x0.
 * Reopen with evidence for how the per-axis spring inputs remain live across both substep loops.
 */

/* USA LEVEL_10.REL:0x19BAA8. Advances the actor along its paths and updates its spatial bounds. */
typedef struct {
    float x, y, z, w;
} Point;

typedef struct {
    unsigned char unknown_00[4];
    Point *points;
    unsigned char unknown_08[0xC];
    unsigned short count;
} PathTable;

typedef struct {
    unsigned char unknown_00[0xC];
    float speed;
} PathConfig;

typedef struct {
    unsigned char unknown_00[8];
    unsigned char index;
    unsigned char unknown_09[3];
} PathState;

typedef struct {
    unsigned char unknown_00[0xC];
    void *field_0C, *field_10, *field_14;
    unsigned char unknown_18[0x1C];
} ModelEntry;

typedef struct {
    unsigned char unknown_00[4];
    ModelEntry *entries;
    unsigned char unknown_08[0x37];
    unsigned char field_3F;
} Model;

typedef struct Node Node;
struct Node {
    Node *next;
    unsigned char unknown_04[0xB];
    unsigned char kind;
    void *owner;
    Node **back;
};

typedef struct {
    unsigned char unknown_00[0x9C];
    PathState path;
    Node node;
    unsigned char unknown_C0[0x3C];
    unsigned int point_index;
    float dx, dz, vx, vz;
} State;

typedef struct Actor Actor;
typedef struct {
    PathTable *path;
    PathTable *direction_path;
    int target;
    Actor *linked_actor;
} Params;

struct Actor {
    unsigned char unknown_00[0x20];
    float direction[3];
    unsigned char unknown_2C[4];
    float position[3];
    unsigned char unknown_3C[4];
    Model *model;
    unsigned char model_index;
    unsigned char unknown_45[0xF];
    Params *params;
    State *state;
    unsigned char unknown_5C[8];
    unsigned int flags;
};

typedef struct {
    unsigned char unknown_00[0x30];
    float position[3];
} Player;

typedef struct {
    unsigned char unknown_00[0x68];
} Pool;

typedef struct {
    float spring, damping, limit;
} Spring;

extern float sqrtf(float);
extern Player D_0023E540;
extern PathConfig D_002117F8;
extern Pool D_00238AF8[];
extern float D_001F829C;
extern Spring D_0022E0E0;
extern int func_084D08(int target, float *position);
extern void func_19B4E0(Actor *actor, int state);
extern int func_1D3D58(float distance, PathState *state, Actor *actor, PathTable *path, PathConfig *config);
extern void func_19BF68(Actor *actor, int mode);
extern int func_0823F0(void *low, void *high, void *owner);
extern void func_0958E0(void *pool, void *node, float *low, float *high, unsigned int flags);

static __inline__ void update_component(float *dir, float *vel, float target)
{
    float spring = D_0022E0E0.spring;
    float damping = D_0022E0E0.damping;
    float limit = D_0022E0E0.limit;
    int steps = (int)(D_001F829C * 59.998802f);

    if (steps > 2)
        steps = 2;
    for (; steps > 0; --steps) {
        float v = (target - *dir) * spring - *vel * damping;
        *vel = v;
        if (limit < v)
            *vel = limit;
        else if (v < -limit)
            *vel = -limit;
        *dir += *vel;
    }
}

static __inline__ void unlink_node(Node *node)
{
    if (node->back != 0) {
        *node->back = node->next;
        if (node->next != 0)
            node->next->back = node->back;
        node->back = 0;
    }
}

void func_19BAA8(Actor *actor)
{
    Params *params = actor->params;
    State *state = actor->state;
    PathTable *path;
    Point *point;
    float dx, dz, length, inverse;
    float low[3], high[3];
    unsigned int options;
    unsigned char kind;
    Model *model;
    ModelEntry *entry;

    if (func_084D08(params->target, D_0023E540.position) != 0) {
        if (params->linked_actor != 0)
            params->linked_actor->flags |= 0x200000;
        func_19B4E0(actor, 6);
    }
    if (func_1D3D58(10.0f, &state->path, actor, params->path, &D_002117F8) != 0)
        func_19B4E0(actor, 6);

    path = params->direction_path;
    point = &path->points[state->point_index];
    dx = point->x - actor->position[0];
    dz = point->z - actor->position[2];
    if (dx * actor->direction[0] + dz * actor->direction[2] <= 1.0f &&
        state->point_index < (unsigned int)(path->count - 1))
        ++state->point_index;

    if (state->point_index != 0) {
        point = &path->points[state->point_index];
        dx = point->x - point[-1].x;
        dz = point->z - point[-1].z;
        update_component(&state->dx, &state->vx, dx);
        update_component(&state->dz, &state->vz, dz);
        length = state->dx * state->dx + state->dz * state->dz;
        if (!(length < 2.384185791015625e-07f)) {
            inverse = 1.0f / sqrtf(length);
            state->dx = inverse * state->dx;
            state->dz = inverse * state->dz;
        }
    }
    func_19BF68(actor, 0);

    model = actor->model;
    entry = &model->entries[actor->model_index];
    options = (actor->flags & 0x1420) | 1;
    if (entry->field_0C != 0)
        options |= 0x80;
    if (entry->field_10 != 0)
        options |= 0x100;
    if (entry->field_14 != 0)
        options |= 0x200;
    if (model->field_3F == 1)
        options |= 0x800;
    if (actor->flags & 8)
        options |= 0x400;

    if (func_0823F0(low, high, state->node.owner)) {
        kind = (8.0f < high[0] - low[0] || 8.0f < high[2] - low[2]);
        unlink_node(&state->node);
        state->node.kind = kind;
        func_0958E0(&D_00238AF8[kind], &state->node, low, high, options | 0x10);
    } else {
        unlink_node(&state->node);
    }
}
