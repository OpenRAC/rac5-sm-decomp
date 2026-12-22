/* RAC5 role
 * Symbol: func_1B85F0
 * Name: UpdateMicrobot
 * Kind: descriptive
 * Subsystem: Enemy / Microbot
 * Confidence: medium
 * Behavior: Per-frame update of a Microbot. In mode 2 it refreshes its
 *   collision node, counts down two timers, changes its light color between
 *   red and gray each time the blink timer ends (the interval shrinks with the
 *   remaining time) and, when the main timer ends, damages the actor that
 *   carries it and enters mode 4. In mode 3 it moves through func_1B8EB0 and
 *   selects mode 0 or 4 depending on whether it is within reach of the rider
 *   when the move ends, or mode 4 below the floor height. In mode 5 it fades
 *   its color out and then removes itself through func_0845F8.
 * Evidence: The class callback table names Microbot::update. The method at
 *   0x20 is called with the position, the microbot as source and an amount of
 *   1, like the damage handlers of other classes. That D_00251E14 leads to the
 *   player settings and that the referenced actor is a rider are inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B85F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1B85F0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct ModelEntry {
    char pad00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Actor Actor;

typedef struct Methods Methods;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x18];
    int (*damage)(Actor *actor, int part, int kind, const Vec3 *position, const Vec3 *direction, Actor *source, float amount);
    char pad24[0x1B];
    unsigned char mode;
} Model;

typedef struct Node Node;

struct Node {
    Node *next;
    char pad04[0xB];
    unsigned char pool;
    Actor *owner;
    Node *prev;
};

typedef struct State {
    int pad00;
    Node node;
    char pad1C[0x38];
    Actor *carrier;
    char pad58[8];
    float blink;
} State;

struct Actor {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    unsigned char red;
    char pad47[0xD];
    void *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
    unsigned int color;
    unsigned int light;
    float timer;
};

typedef struct RiderSettings {
    char pad00[0x60];
    float reach;
} RiderSettings;

typedef struct LevelSettings {
    char pad00[0x20];
    Actor *rider;
    char pad24[4];
    float floor;
} LevelSettings;

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern Actor *D_00251E14;
extern Pool D_0027E978[2];
extern char D_00270948[];

extern int func_089D30(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_09D490(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_1B8EB0(Actor *actor, void *table, int a, int b);
extern void func_084C98(Actor *actor, int a, int b, int c, float d, float e);
extern void func_0845F8(Actor *actor, int mode);

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option_0C == 0)
        flags = plain;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->option_14 != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline int IsLarge(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Unlink(Node *node)
{
    if (node->prev != 0) {
        node->prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}

static inline void Relink(Node *node, Vec4 *low, Vec4 *high, int large, unsigned int flags)
{
    Unlink(node);
    node->pool = large;
    func_09D490(&D_0027E978[large], node, low, high, flags);
}

static inline void Refresh(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_089D30(&low, &high, node->owner))
        Relink(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

static inline void SetBlink(Actor *actor)
{
    float ratio = actor->timer / 450.0f;

    actor->state->blink = ratio * 27.0f + 3.0f;
}

static inline float FlatDistanceSq(const Vec3 *a, const Vec3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static inline long InReach(Actor *actor, Actor *rider)
{
    float reach = ((RiderSettings *)rider->settings)->reach;
    int inside = FlatDistanceSq(&actor->pos, &rider->pos) < reach * reach;
    long result = inside;

    return result;
}

void func_1B85F0(Actor *actor)
{
    State *state = actor->state;
    int alpha;

    switch (actor->mode) {
    case 0:
        break;
    case 2:
        Refresh(&state->node, NodeFlags(actor) | 0x1000);
        actor->timer -= 1.0f;
        state->blink -= 1.0f;
        if (actor->timer <= 0.0f) {
            state->carrier->model->damage(state->carrier, 0, 1, &actor->pos, 0, actor, 1.0f);
            actor->mode = 4;
        } else if (state->blink <= 0.0f) {
            actor->red = !actor->red;
            SetBlink(actor);
            if (actor->red)
                actor->light = 0xAA0000FF;
            else
                actor->light = 0x88888888;
        }
        break;
    case 3:
        if (func_1B8EB0(actor, D_00270948, 4, 0)) {
            func_084C98(actor, 3, 0, 1, 0.15f, 0.0f);
            if (!InReach(actor, ((LevelSettings *)D_00251E14->settings)->rider))
                actor->mode = 4;
            else
                actor->mode = 0;
        }
        if (actor->pos.y <= ((LevelSettings *)D_00251E14->settings)->floor)
            actor->mode = 4;
        break;
    case 5:
        alpha = actor->color >> 24;
        alpha -= 8;
        if (alpha <= 0)
            func_0845F8(actor, 1);
        else
            actor->color = (actor->color & 0xFFFFFF) | (alpha << 24);
        break;
    }
}
