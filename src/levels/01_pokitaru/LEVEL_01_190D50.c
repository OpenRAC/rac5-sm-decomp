/* RAC5 role
 * Symbol: func_190D50
 * Name: UpdateElevator
 * Kind: descriptive
 * Subsystem: Moving platforms / Elevator
 * Confidence: high
 * Behavior: Update of an elevator that travels between the two points of its
 *   path. In mode 0 it waits until its partner object is moving, or until the
 *   player stands on it when that is required. In mode 1 it eases its position
 *   between the two points, registers its collision node again and moves the
 *   player by the same amount; a flag makes it stop when it would come down on
 *   a player who stands below and near. At the end it either stays there and
 *   stores a progress byte for one special model, or rests in mode 3. After
 *   the rest time, or when the camera height shows that the player is on the
 *   other side, it reverses its direction and starts again.
 * Evidence: The class callback table names Lvl3Elevator::update. func_1915C0
 *   and func_1916C8 are the tests for the player on the platform, func_191758
 *   and func_191790 return the start and end point for the current direction,
 *   func_1917D0 and func_191828 start and stop the sound. The related function
 *   LEVEL_01:0x1909C8 activates the same class. What the partner object is was
 *   not established beyond its mode byte.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x190D50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x190D50 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[8];
    int kind;
    char pad24[0x10];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Obj Obj;
typedef struct Node Node;

struct Node {
    Node *next;
    char pad04[0xB];
    unsigned char far;
    Obj *owner;
    Node *prev;
};

typedef struct {
    Node node;
    Obj *partner;
    void *record;
    unsigned char left;
} State;

typedef struct {
    void *path;
    float duration;
    float progress;
    float step;
    float pause;
    float radius;
    int sound;
    float tolerance;
    float reach;
    unsigned char single;
    unsigned char reversed;
    unsigned char guarded;
    unsigned char locked;
    unsigned char follows;
    unsigned char careful;
    unsigned char paired;
} Params;

struct Obj {
    char pad00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char index;
    unsigned char mode;
    unsigned char phase;
    char pad47[0xD];
    Params *params;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad000[0x30];
    Vec4 pos;
    char pad040[0x2F4];
    Obj *ground;
    char pad338[0x628];
    unsigned long flags960;
    char pad968[0x13C];
    Vec3 push;
} Player;

typedef struct {
    char pad00[0x68];
} Grid;

extern Player D_00235140;
extern Grid D_0022F6F8[];

extern Obj *func_135E20(void);
extern int func_135E28(void *partner);
extern int func_1915C0(Obj *obj);
extern int func_1916C8(Obj *obj);
extern void func_191758(Obj *obj, Vec3 *out);
extern void func_191790(Obj *obj, Vec3 *out);
extern void func_1917D0(Obj *obj);
extern void func_191828(Obj *obj);
extern int func_081D90(Vec4 *min, Vec4 *max, Obj *obj);
extern void func_095570(Grid *grid, Node *node, Vec4 *min, Vec4 *max, unsigned int flags);
extern void func_027480(int index, unsigned char set, unsigned char clear);
extern void func_01A2A0(Vec4 *out);
extern float func_014858(void);
extern float fabsf(float x);

static inline void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Copy3(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Add(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static inline float FlatDistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static inline float Ease(const float *a, const float *b, float t)
{
    if (t <= 9.999999747378752e-05f)
        return *a;
    if (t >= 0.9990000128746033f)
        return *b;
    return (*b - *a) * (t * t * -2.0f * t + t * t * 3.0f) + *a;
}

static inline void EasePoint(Vec4 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = Ease(&a->x, &b->x, t);
    out->y = Ease(&a->y, &b->y, t);
    out->z = Ease(&a->z, &b->z, t);
}

static inline int IsMoving(const Obj *obj)
{
    return obj->mode == 1;
}

static inline int IsFar(const Vec4 *min, const Vec4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline unsigned int NodeFlags(const Obj *obj)
{
    const ModelEntry *entry = &obj->model->entries[obj->index];
    unsigned int base = obj->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option0C == 0)
        flags = plain;
    if (entry->option10 != 0)
        flags |= 0x100;
    if (entry->option14 != 0)
        flags |= 0x200;
    if (obj->model->mode == 1)
        flags |= 0x800;
    if ((obj->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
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

static inline void Relink(Node *node, int far, Vec4 *min, Vec4 *max, unsigned int flags)
{
    int index = far;

    Unlink(node);
    node->far = far;
    func_095570(&D_0022F6F8[index], node, min, max, flags);
}

static inline void MoveNode(Node *node, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_081D90(&min, &max, node->owner)) {
        int far = IsFar(&min, &max);

        Relink(node, far, &min, &max, flags);
    } else {
        Unlink(node);
    }
}

static inline void Reverse(Obj *obj, Params *params, State *state)
{
    params->progress = 0.0f;
    params->reversed = !params->reversed;
    obj->mode = 1;
    state->left = 0;
    func_1917D0(obj);
}

static inline void Move(Obj *obj, Params *params, State *state)
{
    Player *player = &D_00235140;
    Vec4 old;
    Vec3 from;
    Vec3 to;

    Copy4(&old, &obj->pos);
    if (player->ground == obj || (state->partner != 0 && func_135E28(state->partner)))
        player->flags960 |= 0x80000000000000UL;
    func_191758(obj, &from);
    func_191790(obj, &to);
    EasePoint(&obj->pos, &from, &to, params->progress);
    MoveNode(&state->node, NodeFlags(obj) | 0x2000);
    {
        Vec3 delta;

        Sub(&delta, &obj->pos, &old);
        if (params->careful && delta.y < 0.0f && obj->pos.y > player->pos.y) {
            if (FlatDistanceSquared(&player->pos, &obj->pos) < params->reach * params->reach) {
                Copy3(&obj->pos, &old);
                return;
            }
        }
        if (func_1916C8(obj))
            Add(&player->push, &delta);
    }
    if (!func_1915C0(obj))
        state->left = 1;
    params->progress += params->step;
    if (params->progress > 1.0f) {
        if (params->single) {
            obj->mode = 2;
            func_191828(obj);
            if (obj->model->entries[obj->index].kind == 0x2A6C81F8)
                func_027480(0x1A, 1, 0xFF);
        } else {
            if (!func_1915C0(obj))
                state->left = 1;
            obj->mode = 3;
            obj->timer = 0.0f;
            obj->phase = 0;
            func_191828(obj);
        }
    }
}

static inline void Rest(Obj *obj, Params *params, State *state, float dt)
{
    obj->timer += dt;
    if (params->guarded) {
        if (func_1915C0(obj))
            obj->timer -= dt;
    } else if (params->follows) {
        if (obj->phase == 0) {
            if (!func_1915C0(obj)) {
                Vec4 view;
                Vec3 end;
                Vec3 begin;
                float height;
                int upward;

                state->left = 1;
                func_01A2A0(&view);
                height = func_014858();
                if (fabsf(obj->pos.y - height) <= params->tolerance)
                    return;
                func_191790(obj, &end);
                func_191758(obj, &begin);
                upward = end.y >= begin.y;
                if (upward ? obj->pos.y > height : obj->pos.y < height) {
                    Reverse(obj, params, state);
                    return;
                }
            } else {
                if (state->partner != 0) {
                    if (!IsMoving(state->partner))
                        obj->phase = 2;
                } else if (state->left) {
                    obj->phase = 1;
                }
                return;
            }
        } else if (obj->phase == 1) {
            Reverse(obj, params, state);
            return;
        } else if (obj->phase == 2) {
            if (IsMoving(state->partner))
                obj->phase = 1;
            else if (!func_1915C0(obj))
                obj->phase = 0;
            return;
        }
    } else if (state->partner != 0) {
        if (obj->phase == 0) {
            if (!IsMoving(state->partner))
                obj->phase = 1;
            return;
        }
        if (!IsMoving(state->partner))
            return;
    }
    if (obj->timer >= params->pause) {
        if (state->partner != 0 && !IsMoving(state->partner))
            return;
        params->progress = 0.0f;
        params->reversed = !params->reversed;
        if (params->guarded && params->reversed == 1) {
            obj->mode = 0;
            func_191828(obj);
        } else {
            obj->mode = 1;
            state->left = 0;
            func_1917D0(obj);
        }
    }
}

void func_190D50(Obj *obj, float dt)
{
    Params *params = obj->params;
    State *state = obj->state;

    if (params->paired && state->partner == 0)
        state->partner = ((Obj * (*)(Obj *obj, Obj *owner, int kind))func_135E20)(obj, obj, 1);
    if (obj->mode == 0) {
        int start;

        if (params->locked)
            return;
        start = 0;
        if (state->partner != 0) {
            if (!IsMoving(state->partner))
                return;
            start = 1;
        } else if (params->follows) {
            start = func_1915C0(obj) != 0;
        } else if (params->guarded == 0 || func_1915C0(obj)) {
            start = 1;
        }
        if (start) {
            obj->mode = 1;
            func_1917D0(obj);
        }
    } else if (obj->mode == 1) {
        Move(obj, params, state);
    } else if (obj->mode == 3) {
        Rest(obj, params, state, dt);
    }
}
