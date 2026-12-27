/* RAC5 role
 * Symbol: func_198FE8
 * Name: UpdateElectricGlass
 * Kind: descriptive
 * Subsystem: Level object / Electric glass
 * Confidence: high
 * Behavior: Update of the Lvl07EleGlass object by its state byte. State 0
 *   only refreshes the collision node. State 1 collects the shapes within 0.5
 *   units of the linked actor; when one of them belongs to this object it
 *   marks it, resets the glass and the five panes, plays the sound in
 *   D_0021CFE8 and emits 50 line particles, otherwise it refreshes the node.
 *   State 2 runs the glass actor, pushes the panes with a damped spring, lets
 *   them fall and turn by their drift and, once six seconds have passed,
 *   releases them and goes to state 3, which only runs the glass actor.
 * Evidence: The class callback table names Lvl07EleGlass::update and the
 *   accepted activate function fills the same parameter and state records.
 *   func_097928 collects grid items, func_115FA8 is the accepted sphere test,
 *   func_0E6170 emits a line particle and func_07E7F0 tears an actor down.
 *   What the linked actor is and the meaning of the pushed distance are not
 *   known.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x19A448
 */

/* LEVEL_07.REL:0x19A448 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    float m[12];
} Matrix3;

typedef struct Actor Actor;

typedef struct {
    char pad00[0xC];
    void *shapes;
    int option_10;
    void *box;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[0x28];
    void (*update)(Actor *actor);
} Methods;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    void *box;
    char pad0C[4];
    Methods *methods;
    char pad14[0x2B];
    unsigned char mode;
} Model;

typedef struct Node {
    struct Node *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char pool;
    Actor *owner;
    struct Node **link;
} Node;

typedef struct {
    Actor *glass;
    Actor *panes[5];
    Actor *toucher;
    unsigned char scattered;
} Parameters;

typedef struct {
    float drift[5];
    float push;
    float push_speed;
    float fall_speed;
    Node node;
} State;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char model_index;
    unsigned char state;
    unsigned char finished;
    char pad47[0xD];
    Parameters *parameters;
    State *data;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[0x34];
    float level;
} Shared;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char pool;
    Actor *object;
} Item;

typedef struct {
    short part;
    short flags;
} Surface;

typedef struct {
    Vec3 normal;
    Surface surface;
    Actor *object;
    int kind;
} Hit;

typedef struct {
    char pad00[0x68];
} Pool;

extern float D_0020359C;
extern Shared *D_0021CFE4;
extern Sound *D_0021CFE8;
extern Spring D_002209C8;
extern Vec3 D_00239088;
extern Vec3 D_00239098;
extern Pool D_00244FF8[2];
extern Item **D_002450C8;

extern "C" {
extern int rand(void);
extern int func_083F28(Vec4 *low, Vec4 *high, Actor *actor);
extern void func_0973F8(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern int func_097928(Item **out, Pool *pool, const Vec3 *low, const Vec3 *high, int mask, int value);
extern unsigned char func_115FA8(float *radius_out, Vec3 *position_out, Vec3 *normal_out, Surface *surface_out, Vec3 *center, void *box, Actor *object, unsigned int excluded, float radius);
extern void func_199C28(Actor *actor, Actor *pane);
extern void func_082B38(Actor *actor, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_128E80(Vec3 *out, const Actor *actor, const Vec3 *v);
extern void func_0E6170(int blend, const Vec3 *start, const Vec3 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, unsigned int tint);
extern void func_07E7F0(Actor *actor, int notify);
extern void func_127410(Matrix3 *out, Vec4 *axis, float angle);
extern void func_1289F8(Actor *out, Actor *a, Matrix3 *b);
}

static inline float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void AddScalar(Vec3 *d, const Vec3 *a, float s)
{
    d->x = a->x + s;
    d->y = a->y + s;
    d->z = a->z + s;
}

static inline void SubScalar(Vec3 *d, const Vec3 *a, float s)
{
    d->x = a->x - s;
    d->y = a->y - s;
    d->z = a->z - s;
}

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static inline void Scale(Vec3 *d, const Vec4 *a, float s)
{
    d->x = a->x * s;
    d->y = a->y * s;
    d->z = a->z * s;
}

static inline void Middle(Vec3 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = (a->x + b->x) * 0.5f;
    d->y = (a->y + b->y) * 0.5f;
    d->z = (a->z + b->z) * 0.5f;
}

static inline void MoveFlat(Vec3 *d, const Vec4 *a, float s)
{
    d->x += a->x * s;
    d->z += a->z * s;
}

static inline int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(Actor *actor)
{
    ModelEntry *entry = &actor->model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->shapes == 0)
        flags = plain;
    if (entry->option_10 != 0)
        flags |= 0x100;
    if (entry->box != 0)
        flags |= 0x200;
    if (actor->model->mode == 1)
        flags |= 0x800;
    if ((actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Unlink(Node *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

static inline void MoveToPool(Node *node, Vec4 *low, Vec4 *high, unsigned int flags, int pool)
{
    Unlink(node);
    node->pool = pool;
    func_0973F8(&D_00244FF8[pool], node, low, high, flags);
}

static inline void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, node->owner))
        MoveToPool(node, &low, &high, flags, IsLarge(&low, &high));
    else
        Unlink(node);
}

static inline int Collect(const Vec3 *low, const Vec3 *high, int mask, int value)
{
    Item **out = D_002450C8;
    unsigned int i;

    for (i = 0; i < 2; i++)
        out += func_097928(out, &D_00244FF8[i], low, high, mask, value);
    return out - D_002450C8;
}

static inline int CollectNear(const Vec3 *center, float radius, int mask, int value)
{
    Vec3 low;
    Vec3 high;

    SubScalar(&low, center, radius);
    AddScalar(&high, center, radius);
    return Collect(&low, &high, mask, value);
}

static inline Actor *Describe(Item *item, void **box, void **shapes)
{
    Actor *object = 0;
    Actor *owner;
    ModelEntry *entry;

    *box = 0;
    *shapes = 0;
    switch (item->kind) {
    case 2:
        owner = item->object;
        entry = &owner->model->entries[owner->model_index];
        *box = entry->box;
        *shapes = entry->shapes;
        object = owner;
        break;
    case 3:
        object = item->object;
        *box = object->model->box;
        *shapes = 0;
        break;
    case 4:
        object = item->object;
        *box = object->model->box;
        *shapes = 0;
        break;
    default:
        *box = 0;
        *shapes = 0;
        break;
    }
    return object;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void StepSpring(float *value, float *speed, float target, float stiffness, float damping, float limit, int count)
{
    int i;

    for (i = 0; i < count; i++) {
        *speed = (target - *value) * stiffness - *speed * damping;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *value += *speed;
    }
}

static inline void UpdateActor(Actor *actor)
{
    if (actor->model->methods->update != 0)
        actor->model->methods->update(actor);
}

extern "C" void func_198FE8(Actor *actor)
{
    Parameters *p = actor->parameters;
    State *data = actor->data;
    unsigned char state;

    actor->position.y = D_0021CFE4->level;
    state = actor->state;
    if (state == 0) {
        UpdateNode(&data->node, NodeFlags(actor) | 0x1000);
    } else if (state == 1) {
        Vec3 center;
        int touched = 0;

        Copy(&center, &p->toucher->position);
        {
            Vec3 contact;
            Item **it;
            Item **end;
            int count;

            count = CollectNear(&center, 0.5f, 0x28, 0);
            it = D_002450C8;
            end = it + count;
            for (; it != end; it++) {
                Item *item = *it;
                Hit hit;
                void *box;
                void *shapes;
                float distance;
                Actor *object = Describe(item, &box, &shapes);

                if (box != 0) {
                    bool found = func_115FA8(&distance, &contact, &hit.normal, &hit.surface, &center, box, object, 0, 0.5f);

                    if (found) {
                        if (item->kind == 2 && actor == item->object)
                            touched = 1;
                    }
                }
            }
        }
        if (touched) {
            Vec3 offset;
            Vec3 velocity;
            Vec3 middle;

            actor->flags |= 0x20;
            func_199C28(actor, p->glass);
            for (unsigned int i = 0; i < 5; i++)
                func_199C28(actor, p->panes[i]);
            if (D_0021CFE8 != 0)
                func_082B38(actor, D_0021CFE8, 0, 0, 0, 0, 0, 1, D_0021CFE8->volume, D_0021CFE8->pitch, D_0021CFE8->near_distance, D_0021CFE8->far_distance);
            actor->timer = 0.0f;
            actor->state = 2;
            Middle(&middle, &actor->forward, &actor->up);
            for (unsigned int i = 0; i < 50; i++) {
                float rate;
                float turn;
                float spin;
                float size;
                unsigned int tint;

                if (p->scattered) {
                    Copy(&offset, &D_00239098);
                    AddScaled(&offset, &offset, (Vec3 *)&actor->right, RandomFloat(2.0f, -2.0f));
                    AddScaled(&offset, &offset, &middle, RandomFloat(2.0f, -2.0f));
                } else {
                    Copy(&offset, &D_00239088);
                    AddScaled(&offset, &offset, (Vec3 *)&actor->right, RandomFloat(2.0f, -2.0f));
                    offset.y += RandomFloat(4.699999809265137f, -4.699999809265137f);
                }
                func_128E80(&offset, actor, &offset);
                Scale(&velocity, &actor->forward, (0.05000000447034836f * STEP));
                velocity.y += RandomFloat((0.10000000894069672f * STEP), -(0.10000000894069672f * STEP));
                tint = 0xFFFFFFFF;
                rate = RandomFloat(0.0f, -0.0f);
                turn = RandomFloat((0.20000001788139343f * STEP), -(0.20000001788139343f * STEP));
                spin = RandomFloat(0.0f, -0.0f);
                size = RandomFloat(1.0f, -1.0f);
                func_0E6170(0, &offset, &velocity, size, (0.003000000026077032f * STEP * STEP), (90.00179290771484f / STEP), 12.500249f, turn, spin,
                            0x55FFAAAA, 1.0f, 1, (i & 1) ? 0x11 : 0x12, rate, 0, 1, 0, tint);
            }
            Unlink(&data->node);
        } else {
            UpdateNode(&data->node, NodeFlags(actor) | 0x1000);
        }
    } else if (state == 2) {
        int steps;
        int limit;

        p->glass->position.y = actor->position.y;
        UpdateActor(p->glass);
        actor->timer += (1.0f / 25.0f);
        if (actor->finished == 0) {
            if (actor->timer >= 6.0f)
                actor->finished = 2;
        } else {
            for (unsigned int i = 0; i < 5; i++) {
                if (p->panes[i] != 0) {
                    func_07E7F0(p->panes[i], 1);
                    p->panes[i] = 0;
                }
            }
            actor->state = 3;
            return;
        }
        steps = (int)(D_0020359C * 59.998802185058594f);
        limit = 2;
        StepSpring(&data->push, &data->push_speed, (1.0f / 25.0f), D_002209C8.stiffness, D_002209C8.damping, D_002209C8.limit, *Min(&steps, &limit));
        data->fall_speed -= (0.003000000026077032f * STEP * STEP);
        for (unsigned int i = 0; i < 5; i++) {
            Actor *pane = p->panes[i];

            if (pane != 0) {
                Matrix3 rotation;

                MoveFlat(&pane->position, &actor->forward, -data->push);
                pane->position.y += data->fall_speed;
                func_127410(&rotation, &actor->forward, data->drift[i]);
                func_1289F8(pane, pane, &rotation);
            }
        }
    } else if (state == 3) {
        p->glass->position.y = actor->position.y;
        UpdateActor(p->glass);
    }
}
