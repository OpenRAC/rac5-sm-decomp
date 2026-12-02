/* USA LEVEL_01.REL 0x13D888, retained for matching review.
 * The pinned profile links 1544 of 1656 bytes and first differs at +0x4.
 * Recover collision output and steering-field lifetimes before trying a scheduling change.
 */
typedef struct Actor Actor;

typedef struct {
    float x, y, z;
} Position;

typedef struct Node Node;
struct Node {
    Node *next;
    char reserved_04[8];
    unsigned short flags;
    char reserved_0E;
    unsigned char kind;
    void *source;
    Node **back;
};

typedef struct {
    Node node;
    char reserved_18[0x0C];
    float turn[3];
    float step, step_speed;
    char reserved_38[0x28];
    float steering_x;
    float steering_y;
    float steering_z;
    char reserved_6C[4];
    int steering_ticks;
    char reserved_74[0x74];
    unsigned int flags;
} ChaserState;

typedef struct {
    char reserved_00[0x0C];
    int option_0C, option_10, option_14;
    char reserved_18[0x1C];
} ModelEntry;

typedef struct Primitive Primitive;

typedef struct {
    unsigned char count;
    char reserved_01[3];
    Primitive *primitives;
} PrimitiveList;

typedef struct {
    char reserved_00[0x10];
    PrimitiveList *primitives;
} CollisionMesh;

typedef struct {
    char reserved_00[4];
    union {
        ModelEntry *entries;
        CollisionMesh *mesh;
    } data;
    char reserved_08[0x37];
    unsigned char flags;
} ActorClass;

struct Actor {
    char reserved_00[0x10];
    Position vertical;
    char reserved_1C[0x14];
    Position position;
    char reserved_3C[4];
    ActorClass *type;
    unsigned char model;
    char reserved_45[0x1F];
    unsigned int flags;
};

typedef struct {
    char reserved_00[0x59C];
    Actor *object;
} Player;

extern Player D_00235140;
extern float D_001EF29C;
extern float D_0021B558;
extern float D_0021B55C;
extern float D_0021B560;
extern float D_0021B578[];
extern char D_0022F6F8[];

extern int rand(void);
extern float cosf(float angle);
extern float sinf(float angle);
extern void func_13D308(Actor *actor, ChaserState *state, Position *target, float *distance);
extern void func_016578(float *basis, Position *direction, float *velocity, float *settings);
extern int func_01F7D0(float radius, Position *point, Position *out, Position *anchor,
                       unsigned int mask, int flags);
extern void func_01EC60(Position *point, Primitive *primitives, int count, float *matrix, float radius);
extern int func_081D90(void *lo, void *hi, void *source);
extern void func_095570(void *table, void *node, float *lo, float *hi, unsigned int flags);

static __inline__ void approach(ChaserState *state, float target,
                                float stiffness, float damping, float limit)
{
    int frames = (int)(D_001EF29C * 59.998802f);
    int maximum = 2;
    const int *steps = frames < maximum ? &frames : &maximum;
    int count = *steps;

    if (count > 0) {
        do {
            state->step_speed = (target - state->step) * stiffness - state->step_speed * damping;
            if (limit < state->step_speed) {
                state->step_speed = limit;
            } else if (state->step_speed < -limit) {
                state->step_speed = -limit;
            }
            state->step += state->step_speed;
        } while (--count != 0);
    }
}

static __inline__ void unlink_node(Node *node)
{
    if (node->back != 0) {
        *node->back = node->next;
        if (node->next != 0) {
            node->next->back = node->back;
        }
        node->back = 0;
    }
}

void func_13D888(Actor *actor, ChaserState *state)
{
    Position target, direction, contact;
    float distance;
    float stiffness, damping, limit;
    float lo[4], hi[4];
    unsigned int flags;
    Actor *object;
    PrimitiveList *mesh;
    ModelEntry *entry;

    func_13D308(actor, state, &target, &distance);
    stiffness = D_0021B558;
    damping = D_0021B55C;
    limit = D_0021B560;
    if (0.0f < distance) {
        float inverse = 1.0f / distance;

        direction.x = (target.x - actor->position.x) * inverse;
        direction.y = (target.y - actor->position.y) * inverse;
        direction.z = (target.z - actor->position.z) * inverse;
        if (distance <= 0.1f || 3.0f < distance) {
            if (distance <= 0.1f) {
                state->step = 0.0f;
                state->step_speed = 0.0f;
                goto steering;
            }
            approach(state, 0.7666667f, stiffness, damping, limit);
        } else {
            approach(state, 0.11500001f, stiffness, damping, limit);
        }

        if (state->step < distance) {
            distance = state->step;
        }
        actor->position.x += direction.x * distance;
        actor->position.y += direction.y * distance;
        actor->position.z += direction.z * distance;
        func_016578((float *)actor, &direction, state->turn, D_0021B578);
    }

steering:
    if (--state->steering_ticks == 0) {
        float sample = (float)rand() * 4.656612873077393e-10f;
        float angle = (sample + sample) * 3.1415927f;

        state->steering_x = cosf(angle);
        state->steering_z = sinf(angle);
        state->steering_x *= 0.3f;
        state->steering_z *= 0.3f;
        state->steering_ticks = rand() % 89 + 1;
    }
    direction.x = actor->position.x + actor->vertical.x * 0.21457f;
    direction.y = actor->position.y + actor->vertical.y * 0.21457f;
    direction.z = actor->position.z + actor->vertical.z * 0.21457f;
    state->node.flags |= 8;
    func_01F7D0(0.5f, &direction, &contact, &direction, 0x28, 0);
    state->node.flags &= 0xFFF7;
    object = D_00235140.object;
    mesh = object->type->data.mesh->primitives;
    func_01EC60(&direction, mesh->primitives, mesh->count, (float *)object, 0.5f);
    direction.x += actor->vertical.x * -0.21457f;
    direction.y += actor->vertical.y * -0.21457f;
    actor->position.x = direction.x;
    direction.z += actor->vertical.z * -0.21457f;
    actor->position.y = direction.y;
    actor->position.z = direction.z;

    entry = &actor->type->data.entries[actor->model];
    flags = (actor->flags & 0x1420u) | 1u;
    if (entry->option_0C != 0) {
        flags |= 0x80u;
    }
    if (entry->option_10 != 0) {
        flags |= 0x100u;
    }
    if (entry->option_14 != 0) {
        flags |= 0x200u;
    }
    if (actor->type->flags == 1) {
        flags |= 0x800u;
    }
    if ((actor->flags & 8u) != 0) {
        flags |= 0x400u;
    }
    flags |= state->flags;

    if (func_081D90(lo, hi, state->node.source)) {
        int kind = 8.0f < hi[0] - lo[0] || 8.0f < hi[2] - lo[2];
        unlink_node(&state->node);
        state->node.kind = kind;
        func_095570(D_0022F6F8 + kind * 0x68, &state->node, lo, hi, flags);
    } else {
        unlink_node(&state->node);
    }
}
