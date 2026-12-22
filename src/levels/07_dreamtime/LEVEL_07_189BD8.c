/* RAC5 role
 * Symbol: func_189BD8
 * Name: LadderSproutUpdate
 * Kind: descriptive
 * Subsystem: World objects / Ladder
 * Confidence: medium
 * Behavior: Updates a ladder that sprouts from the ground. In mode 0 it
 *   counts frames: for ten frames it pushes the player out of a box that grows
 *   with the frame count, on frame eleven it registers its bounds in one of
 *   two collision grids, and it enters mode 1 when the animation ends. In mode
 *   1 it waits until nobody has been near for a while, then starts the closing
 *   animation and removes its bounds. In mode 2 it removes itself when that
 *   animation ends.
 * Evidence: The class table names this slot LadderSprout update. func_1C97C8
 *   pushes a point out of a box, func_083F28 and func_0973F8 compute and
 *   insert the bounds, func_07EC38 reports the end of an animation,
 *   func_1C9708 runs the presence timer and func_07ECC0 starts animation 1.
 *   That the pushed point belongs to the player is taken from the callee.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x189BD8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x189BD8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct ModelEntry {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Actor Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct State {
    Proxy proxy;
    unsigned int frames;
} State;

typedef struct Parameters {
    unsigned char *timer;
} Parameters;

struct Actor {
    Matrix m;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    char pad46[0xE];
    Parameters *parameters;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern Vec3 D_00237F10;
extern Pool D_00244FF8[];

extern void func_1C97C8(Matrix *m, Vec3 *extent);
extern int func_083F28(void *min, void *max, void *owner);
extern void func_0973F8(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern int func_07EC38(Actor *o, int index);
extern void func_07E7F0(Actor *o, int notify);
extern int func_1C9708(Actor *o, unsigned char *timer);
extern void func_07ECC0(Actor *o, float time, unsigned int index);

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->pos.x = s->pos.x;
    d->pos.y = s->pos.y;
    d->pos.z = s->pos.z;
    d->pos.w = s->pos.w;
}

static inline void AddScaled(Vec4 *d, const Vec4 *a, const Vec4 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline unsigned int ProxyFlags(Actor *o)
{
    Model *model = o->model;
    ModelEntry *entry = &model->entries[o->model_index];
    unsigned int fl = (o->flags & 0x1420) | 1;

    if (entry->option0C != 0)
        fl |= 0x80;
    if (entry->option10 != 0)
        fl |= 0x100;
    if (entry->option14 != 0)
        fl |= 0x200;
    if (model->mode == 1)
        fl |= 0x800;
    if ((o->flags >> 3) & 1)
        fl |= 0x400;
    return fl;
}

static inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static inline void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_0973F8(&D_00244FF8[far], proxy, min, max, flags);
}

static inline void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_083F28(&min, &max, proxy->owner) != 0) {
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    } else {
        Unlink(proxy);
    }
}

static inline void PushAside(Actor *o, State *state)
{
    Matrix m;
    Vec3 extent;
    float part;

    CopyMatrix(&m, &o->m);
    AddScaled(&m.pos, &m.pos, &m.forward, -0.4f);
    part = (float)state->frames / 10.0f;
    extent.x = part * D_00237F10.x;
    extent.y = D_00237F10.y;
    extent.z = part * D_00237F10.z;
    func_1C97C8(&m, &extent);
}

void func_189BD8(Actor *o)
{
    Parameters *parameters = o->parameters;
    State *state = o->state;

    if (o->mode == 0) {
        state->frames++;
        if ((float)state->frames <= 10.0f) {
            PushAside(o, state);
        } else if ((float)state->frames == 11.0f) {
            MoveProxy(&state->proxy, ProxyFlags(o));
        }
        if (func_07EC38(o, 0) != 0)
            o->mode = 1;
    } else if (o->mode == 2) {
        if (func_07EC38(o, 0) != 0)
            func_07E7F0(o, 1);
    } else {
        if (func_1C9708(o, parameters->timer) != 0) {
            o->mode = 2;
            func_07ECC0(o, 0.0f, 1);
            Unlink(&state->proxy);
        }
    }
}
