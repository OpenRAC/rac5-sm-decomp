/* RAC5 role
 * Symbol: func_19BAE8
 * Name: HeavyTorso01::update
 * Kind: descriptive
 * Subsystem: Enemies / HeavyTorso01
 * Confidence: high
 * Behavior: Per-frame update of the enemy HeavyTorso01, a switch over its
 *   mode. The entry modes 0, 1, 2 and 4 store a home point and a home
 *   direction, either from the current pose or after placing the enemy at the
 *   start of its route or path, and select the first active mode. The other
 *   modes follow the route or the path, wait for the hero to come into range,
 *   move and turn during the fight while the gun runs, and walk back to the
 *   home point and turn to the home direction. At the end the bounding box of
 *   the enemy is entered again in the collision grid, except in modes 6 and 15
 *   and right after the fight ends.
 * Evidence: The class callback table names it HeavyTorso01::update.
 *   func_19C7E8 changes the mode, func_19CF98 tests the range of the hero,
 *   func_031438 and func_031380 follow a path, func_19CB00 runs the firing
 *   cycle and func_09D490 inserts the box. Which animation belongs to which
 *   number is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19BAE8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x19BAE8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float x, z;
} Vec2;

typedef struct Actor Actor;
typedef struct Volume Volume;

typedef struct {
    unsigned char c[4];
} Color;

typedef struct {
    float acceleration;
    float damping;
    float limit;
} Turn;

typedef struct {
    Vec3 position;
    float value;
} PathPoint;

typedef struct {
    char pad00[4];
    PathPoint *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct {
    Proxy proxy;
    Vec2 home;
    Vec2 home_direction;
    char pad28[0x60];
    float heat;
    char pad8C[4];
    unsigned char next;
    unsigned char previous;
    char pad92[2];
    unsigned char alarm;
    unsigned char point;
} State;

typedef struct {
    Vec2 target;
    Vec2 direction;
    char pad10[0x28];
    Path *route;
    Path *path;
    Volume *volume;
    char pad44[0xD];
    unsigned char fast;
} Settings;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    unsigned char phase;
    char pad47[0xD];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern float D_00251000[];
extern Turn D_0025100C;
extern float D_00251030[];
extern Turn D_0025103C;
extern const float D_002574C0;
extern Vec4 D_00261B08;
extern Color D_0026DC70;
extern Pool D_0027E978[];

extern "C" {
extern int rand(void);
extern float sqrtf(float x);
extern float func_013770(Actor *actor, float *x, float *z, Turn *turn);
extern void func_0142B0(Actor *actor, Vec4 *speed, Vec4 *target, Turn *turn, Vec4 *up);
extern void func_01AC70(Vec4 *point);
extern int func_030678(float amount, Settings *settings, Actor *actor, float *turn, unsigned int flags);
extern int func_031380(Settings *settings, Actor *actor, float *turn, Path *path, unsigned char *index, Color color, int flags);
extern int func_031438(Settings *settings, Actor *actor, float *turn, Path *path, unsigned char *index, int flags);
extern int func_084A40(Actor *actor, int early);
extern void func_084C98(Actor *actor, unsigned int animation, float blend, int a, int b, float start);
extern int func_084DB0(Actor *actor);
extern int func_089D30(void *min, void *max, void *owner);
extern int func_08C780(const Volume *volume, const Vec4 *point);
extern void func_09D490(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern void func_19C7E8(Actor *actor, int mode);
extern void func_19CB00(Actor *actor, Vec4 *target);
extern int func_19CF98(Actor *actor);
extern int func_19D080(Actor *actor, int side);
void func_19BAE8(Actor *actor, float dt);
}

inline void Cross(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

inline void Normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 2.384185791015625e-07f)) {
        float scale = 1.0f / sqrtf(length);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

inline void NormalizeForward(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length < 2.384185791015625e-07f)) {
        float scale;

        length = sqrtf(length);
        scale = 1.0f / length;
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

inline void CompleteBasis(Actor *actor, const Vec4 *up)
{
    Cross(&actor->right, up, &actor->forward);
    actor->right.w = 0.0f;
    Normalize(&actor->right);
    Cross(&actor->up, &actor->forward, &actor->right);
    actor->up.w = 0.0f;
}

inline void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

inline void FromFlat(Vec4 *out, const Vec2 *in)
{
    out->x = in->x;
    out->z = in->z;
    out->y = 0.0f;
}

inline void CopyFlat(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

inline void SubFlat(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

template <class T> inline void ToFlat(Vec2 *out, const T *in)
{
    out->x = in->x;
    out->z = in->z;
}

inline void SubToFlat(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

inline void SetHome(State *state, const Vec4 *position, const Vec4 *direction)
{
    ToFlat(&state->home, position);
    ToFlat(&state->home_direction, direction);
}

inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

inline unsigned int ProxyFlags(Actor *o)
{
    Model *model = o->model;
    ModelEntry *entry = &model->entries[o->model_index];
    unsigned int base = o->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int fl = base | 0x81;

    if (entry->option0C == 0)
        fl = alt;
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

inline int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

inline void Unlink(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    Unlink(proxy);
    proxy->far = far;
    func_09D490(&D_0027E978[far], proxy, min, max, flags);
}

inline void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_089D30(&min, &max, proxy->owner) != 0) {
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    } else {
        Unlink(proxy);
    }
}

void func_19BAE8(Actor *actor, float dt)
{
    State *state = actor->state;
    Settings *settings = actor->settings;

    state->heat += dt;
    switch (actor->mode) {
    case 0:
        SetHome(state, &actor->position, &actor->forward);
        func_19C7E8(actor, 10);
        break;
    case 1: {
        Path *path = settings->route;

        CopyFlat(&actor->position, &path->points[0].position);
        SubFlat(&actor->forward, &path->points[1].position, &path->points[0].position);
        actor->forward.y = actor->forward.w = 0.0f;
        NormalizeForward(&actor->forward);
        CompleteBasis(actor, &D_00261B08);
        ToFlat(&state->home, &path->points[path->count - 1].position);
        SubToFlat(&state->home_direction, &path->points[path->count - 1].position, &path->points[path->count - 2].position);
        func_19C7E8(actor, 8);
        break;
    }
    case 2: {
        Path *path = settings->path;

        CopyFlat(&actor->position, &path->points[0].position);
        SubFlat(&actor->forward, &path->points[1].position, &path->points[0].position);
        actor->forward.y = actor->forward.w = 0.0f;
        NormalizeForward(&actor->forward);
        CompleteBasis(actor, &D_00261B08);
        SetHome(state, &actor->position, &actor->forward);
        func_19C7E8(actor, 9);
        break;
    }
    case 4:
        state->alarm = 2;
        SetHome(state, &actor->position, &actor->forward);
        func_19C7E8(actor, 6);
        break;
    case 7:
        if (func_084A40(actor, 0))
            func_19C7E8(actor, state->next);
        break;
    case 8:
        if (actor->phase == 0) {
            Vec4 hero;

            func_01AC70(&hero);
            if (settings->volume && func_08C780(settings->volume, &hero))
                actor->phase = 1;
        } else {
            Vec4 hero;
            float dx, dz;

            func_01AC70(&hero);
            if (func_031438(settings, actor, settings->fast ? D_00251030 : D_00251000, settings->route, &state->point, 0x40)) {
                state->point = 0;
                func_19C7E8(actor, state->next);
                break;
            }
            dx = actor->position.x - hero.x;
            dz = actor->position.z - hero.z;
            if (dx * dx + dz * dz < 4.0f) {
                state->point = 0;
                func_19C7E8(actor, state->next);
            }
        }
        break;
    case 9:
        if (func_19CF98(actor)) {
            func_19C7E8(actor, 11);
        } else if (func_031380(settings, actor, D_00251000, settings->path, &state->point, D_0026DC70, 0)) {
            state->point = 0;
            ToFlat(&settings->target, &settings->path->points[0].position);
        }
        break;
    case 10:
        if (func_19CF98(actor))
            func_19C7E8(actor, 11);
        break;
    case 11:
        if (func_084A40(actor, 0))
            func_19C7E8(actor, 12);
        break;
    case 12: {
        Vec4 hero;

        if (!func_19CF98(actor)) {
            func_19C7E8(actor, 13);
            return;
        }
        func_01AC70(&hero);
        if (actor->phase) {
            Vec2 d;

            func_030678(D_002574C0, settings, actor, D_00251030, 0);
            d.x = settings->target.x - actor->position.x;
            d.z = settings->target.z - actor->position.z;
            if (d.x * d.x + d.z * d.z <= 1.0f) {
                actor->phase = 0;
                actor->timer = RandomRange(1.0f, 1.5f);
            }
        } else {
            actor->timer -= 0.03333333507180214f;
            if (actor->timer <= 0.0f) {
                if (func_19D080(actor, 0)) {
                    actor->phase = 1;
                    if (func_084DB0(actor) == 3)
                        func_084C98(actor, 7, 0.125f, 0, 1, 0.0f);
                } else {
                    actor->timer = RandomRange(1.0f, 1.5f);
                }
                break;
            }
            if (func_013770(actor, &settings->direction.x, &settings->direction.z, &D_0025103C) >= 0.95f)
                func_084C98(actor, 3, 0.125f, 0, 1, 0.0f);
        }
        func_19CB00(actor, &hero);
        break;
    }
    case 13:
        if (func_19CF98(actor)) {
            func_19C7E8(actor, 11);
        } else if (actor->phase == 0) {
            actor->timer -= dt;
            if (actor->timer <= 0.0f) {
                actor->phase = 1;
                func_084C98(actor, 7, 0.125f, 0, 1, 0.0f);
                settings->target.x = state->home.x;
                settings->target.z = state->home.z;
            }
        } else if (actor->phase == 1) {
            if (!func_030678(D_002574C0, settings, actor, D_00251030, 0)) {
                actor->phase = 2;
                func_084C98(actor, 8, 0.125f, 0, 1, 0.0f);
            }
        } else if (actor->phase == 2) {
            Vec4 speed;
            Vec4 target;

            FromFlat(&speed, &settings->direction);
            Set(&target, state->home_direction.x, 0.0f, state->home_direction.z);
            target.w = 0.0f;
            Normalize(&target);
            func_0142B0(actor, &speed, &target, &D_0025100C, &D_00261B08);
            if (target.x * actor->forward.x + target.z * actor->forward.z >= 0.96f)
                func_19C7E8(actor, state->next);
        }
        break;
    case 14:
        if (func_084A40(actor, 0))
            func_19C7E8(actor, state->previous);
        break;
    case 6:
    case 15:
        return;
    }
    {
        Proxy *proxy = &actor->state->proxy;

        if (proxy->prev)
            MoveProxy(proxy, ProxyFlags(actor) | 0x1010);
    }
}
