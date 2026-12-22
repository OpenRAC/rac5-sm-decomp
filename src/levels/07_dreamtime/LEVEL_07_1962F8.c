/* RAC5 role
 * Symbol: func_1962F8
 * Name: Lvl06DoorActivate
 * Kind: descriptive
 * Subsystem: World objects / Door
 * Confidence: high
 * Behavior: Prepares a door when it is activated. It turns the stored
 *   offsets of its links into addresses and drops links to unused objects,
 *   checks that its path has two points, attaches itself to a controller, and
 *   maps the start mode to a running mode. The door is placed at the open or
 *   the closed end, its step per frame is computed from the duration, a
 *   material is chosen by the mesh identifier and the bounds are registered in
 *   one of two collision grids. It returns -1 for a removed door, 0 when
 *   something is missing and 1 on success.
 * Evidence: The class table names this slot Lvl06Door activate. D_0021B094
 *   is the base added to every stored offset, func_178540 registers the door
 *   and func_197598 with the controller, func_083F28 computes the bounds and
 *   func_0973F8 inserts the node. The meaning of each running mode is not
 *   proven.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1962F8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1962F8 */
typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct ModelEntry {
    char pad00[0xC];
    int option0C;
    int option10;
    int option14;
    char pad18[8];
    int mesh;
    char pad24[0x10];
} ModelEntry;

typedef struct Model {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct Path {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct Material {
    int mesh;
    int key;
    int handle;
} Material;

typedef struct Actor Actor;

typedef struct Door {
    Actor *partner;
    char *open_event;
    char *close_event;
    Path *path;
    float duration;
    float step;
    Material *material;
    char pad1C[0x1D];
    unsigned char closed;
    char pad3A[2];
    Actor *controller;
    Actor *trigger;
    char *trigger_event;
    Actor *counter;
    char *counter_event;
    Actor *camera;
    char *camera_event;
} Door;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct State {
    Proxy proxy;
    char pad18[4];
    int phase;
} State;

struct Actor {
    char pad00[0x30];
    Vec4 pos;
    Model *model;
    unsigned char model_index;
    unsigned char mode;
    unsigned char status;
    char pad47[0xD];
    Door *door;
    State *state;
    char pad5C[8];
    int flags;
    char pad68[8];
    float progress;
    char pad74[2];
    unsigned char shade;
    unsigned char light;
};

typedef struct Pool {
    char pad00[0x68];
} Pool;

extern char *D_0021B094;
extern Material D_0021CF38[7];
extern Pool D_00244FF8[];

extern void func_178540(Actor *controller, Actor *o, void (*callback)(Actor *o));
extern void func_197598(Actor *o);
extern int func_083F28(void *min, void *max, void *owner);
extern void func_0973F8(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);

static inline int ResolveData(void *slot)
{
    unsigned int offset = *(unsigned int *)slot;

    if (offset == 0)
        return 0;
    *(char **)slot = D_0021B094 + offset;
    return 1;
}

static inline int ResolveActor(Actor **slot)
{
    unsigned int offset = (unsigned int)*slot;
    Actor *target;

    if (offset == 0)
        return 0;
    target = (Actor *)(D_0021B094 + offset);
    if (target->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = target;
    return 1;
}

static inline void CopyVec3(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void InitProxy(Proxy *proxy, Actor *owner)
{
    proxy->kind = 2;
    proxy->owner = owner;
    proxy->prev = 0;
    proxy->next = 0;
}

static inline unsigned int ProxyFlags(Actor *o)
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
    if (((unsigned int)o->flags >> 3) & 1)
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

static inline void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    proxy->far = far;
    func_0973F8(&D_00244FF8[far], proxy, min, max, flags);
}

static inline void RegisterProxy(Proxy *proxy, Actor *o, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_083F28(&min, &max, o) != 0)
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
}

int func_1962F8(Actor *o)
{
    Door *door = o->door;
    State *state = o->state;
    Vec4 *point;
    int mesh;
    unsigned int i;

    if (o->flags & 0x200000)
        return -1;
    if (o->mode > 4)
        return 0;
    ResolveActor(&door->partner);
    ResolveData(&door->open_event);
    ResolveData(&door->close_event);
    ResolveData(&door->trigger_event);
    ResolveData(&door->counter_event);
    ResolveActor(&door->camera);
    ResolveData(&door->camera_event);
    if (!ResolveData(&door->path))
        return 0;
    if (door->path->count != 2)
        return 0;
    if (ResolveActor(&door->controller)) {
        func_178540(door->controller, o, func_197598);
        o->flags &= ~0x20;
    }
    if (o->mode == 3 && !ResolveActor(&door->trigger))
        return 0;
    if (o->mode == 4 && !ResolveActor(&door->counter))
        return 0;
    if (o->mode == 0) {
        point = &door->path->points[1];
        o->mode = 7;
        door->closed = 1;
    } else {
        point = &door->path->points[0];
        if (o->mode == 1)
            o->mode = 9;
        else if (o->mode == 2)
            o->mode = 10;
        else if (o->mode == 3)
            o->mode = 12;
        else if (o->mode == 4)
            o->mode = 13;
        door->closed = 0;
    }
    o->progress = 1.0f;
    door->step = 1.0f / door->duration * 0.033333335f;
    CopyVec3(&o->pos, point);
    o->light = 0x40;
    o->shade = door->close_event != 0 ? 0xFF : 0x40;
    o->flags |= 0x400;
    o->status = 0;
    mesh = o->model->entries[o->model_index].mesh;
    for (i = 0; i < 7; i++) {
        if (mesh == D_0021CF38[i].mesh) {
            door->material = &D_0021CF38[i];
            break;
        }
    }
    if (door->material == 0)
        return 0;
    state->phase = 0;
    InitProxy(&state->proxy, o);
    RegisterProxy(&state->proxy, o, ProxyFlags(o) | 0x10);
    return 1;
}
