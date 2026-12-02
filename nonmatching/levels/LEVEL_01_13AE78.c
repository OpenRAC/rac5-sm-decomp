/* USA LEVEL_01.REL 0x13AE78, retained for matching review.
 * The division-padding profile links 1512 of 1536 bytes and first differs at +0x4.
 * Reconstruct the original target-selection lifetimes around the callback.
 */
typedef struct Actor Actor;
typedef struct ChaseState ChaseState;

typedef struct {
    float x, y, z;
} Position;

typedef struct {
    Position vector;
    float w;
} Vector;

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
    char reserved_00[0x0C];
    int option_0C, option_10, option_14;
    char reserved_18[0x1C];
} ModelEntry;

typedef struct {
    char reserved_00[4];
    ModelEntry *entries;
    char reserved_08[0x18];
    int (*damage)(Actor *, int, int, Position *, Vector *, Actor *, float);
    char reserved_24[0x1B];
    unsigned char flags;
} ActorClass;

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

struct ChaseState {
    Node node;
    char reserved_18[4];
    float aim[20];
    Actor *target;
    char reserved_70[4];
    float *matrix;
    char animation[0x30];
    float transform[14];
    char reserved_E0[8];
    unsigned int flags;
    unsigned char hit_count;
};

struct Actor {
    char reserved_00[0x20];
    Position forward;
    char reserved_2C[4];
    Position position;
    char reserved_3C[4];
    ActorClass *type;
    unsigned char model;
    char reserved_45;
    unsigned char attacking;
    char reserved_47[0x11];
    ChaseState *state;
    char reserved_5C[8];
    unsigned int flags;
};

extern char *D_001F45E4;
extern DamageInfo D_00218D58[];
extern float D_0021B418[];
extern char D_0022F6F8[];

extern float sqrtf(float);
extern void func_1CE508(float *basis, Position *target, Position *from, Position *to);
extern void func_1CE8E8(float *basis, Actor *actor, Position *target, float *settings);
extern float func_07CA90(void *actor);
extern int func_024560(unsigned int slot, int step);
extern int func_015D88(char *events, int slot, char *actor, int result);
extern int func_07CAB8(char *actor, int mode);
extern void func_13C060(char *actor);
extern int func_13A340(Actor *actor);
extern void func_13A5B0(Actor *actor, int next, int mode);
extern float *func_13D600(Actor *actor, ChaseState *state);
extern void func_128570(float *out, float *in, float *matrix);
extern void func_123BA8(char *out, int matrix);
extern int func_081D90(void *lo, void *hi, void *source);
extern void func_095570(void *table, void *node, float *lo, float *hi, unsigned int flags);

static __inline__ float dot(const Position *first, const Position *second)
{
    return first->x * second->x + first->y * second->y + first->z * second->z;
}

static __inline__ float target_direction(Position *direction, const Actor *actor, const Actor *target)
{
    float squared;
    float length;
    float inverse;

    direction->x = target->position.x - actor->position.x;
    direction->y = target->position.y - actor->position.y;
    direction->z = target->position.z - actor->position.z;
    squared = dot(direction, direction);
    if (squared < 2.3841858e-07f) {
        direction->x = actor->forward.x;
        direction->y = actor->forward.y;
        direction->z = actor->forward.z;
        return 0.0f;
    }

    length = sqrtf(squared);
    inverse = 1.0f / length;
    direction->x = inverse * direction->x;
    direction->y = inverse * direction->y;
    direction->z = inverse * direction->z;
    return length;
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

void func_13AE78(Actor *actor)
{
    ChaseState *state = actor->state;
    Position direction;
    Vector hit;
    float lo[4], hi[4];
    ModelEntry *entry;
    unsigned int flags;
    int kind;

    if (state->target != 0 && (state->target->flags & 0x40Eu) != 0) {
        state->target = 0;
    }
    if (state->target != 0 && actor->attacking == 0) {
        Actor *target;

        func_1CE508(state->aim, &direction, &actor->position, &state->target->position);
        func_1CE8E8(state->aim, actor, &direction, D_0021B418);
        if (func_07CA90(actor) < 0.5f) {
            float distance;

            target = state->target;
            hit.w = 0.0f;
            distance = target_direction(&hit.vector, actor, target);
            actor->attacking = 1;
            if (distance <= 2.0f && 0.7f <= dot(&hit.vector, &actor->forward)) {
                int result = -1;
                int damage_index;

                ++state->hit_count;
                damage_index = func_024560(5, -1) != 0 ? 0x16 : 0x15;
                if (target->type->damage != 0) {
                    DamageInfo *info = &D_00218D58[damage_index];
                    float damage = info->damage;

                    if (info->kind == 2) {
                        damage *= 0.5f;
                    }
                    result = target->type->damage(target, info->element, info->hit_class,
                                                  &actor->position, &hit, actor, damage);
                }
                func_015D88(D_001F45E4, 5, (char *)target, result);
            }
        }
    }
    if (func_07CAB8((char *)actor, 1)) {
        float distance;
        float *limits;

        if (state->hit_count > 2) {
            func_13C060((char *)actor);
            return;
        }
        if (state->target == 0) {
            func_13A5B0(actor, func_13A340(actor) & 0xFF, 0);
            return;
        }
        distance = target_direction(&direction, actor, state->target);
        limits = func_13D600(actor, state);
        if (limits[0] < distance || dot(&direction, &actor->forward) <= limits[1]) {
            func_13A5B0(actor, func_13A340(actor) & 0xFF, 0);
        } else {
            actor->attacking = 0;
        }
    }
    if (state->matrix == 0) {
        return;
    }

    func_128570((float *)actor, state->transform, state->matrix);
    func_123BA8(state->animation, (int)state->matrix);
    flags = (actor->flags & 0x1420u) | 1u;
    entry = &actor->type->entries[actor->model];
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
        kind = 8.0f < hi[0] - lo[0] || 8.0f < hi[2] - lo[2];
        unlink_node(&state->node);
        state->node.kind = kind;
        func_095570(D_0022F6F8 + kind * 0x68, &state->node, lo, hi, flags);
    } else {
        unlink_node(&state->node);
    }
}
