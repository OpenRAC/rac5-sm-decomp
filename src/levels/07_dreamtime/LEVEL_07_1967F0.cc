/* RAC5 role
 * Symbol: func_1967F0
 * Name: Lvl06Door_Update
 * Kind: descriptive
 * Subsystem: Challax / Door
 * Confidence: high
 * Behavior: Update callback of the level 6 door. States 6 and 8 slide it
 *   between the two points of its path with an eased fraction, move its box in
 *   the collision grid and keep the movement sound playing; state 8 goes back
 *   to state 6 when a target or the reference point is in the way. State 7
 *   waits for a reason to leave, state 9 for a point inside its volume, and
 *   states 10 to 13 for the end of a group of spawned objects, of its partner
 *   object, of a trigger object or of a counter. Each of them then starts
 *   state 6, and the last two also store the side on which the reference point
 *   stands.
 * Evidence: The class callback table names this address Lvl06Door::update,
 *   and the accepted function at LEVEL_06:0x17CB80 is Lvl06DoorActivate, which
 *   fills the same door and state records and registers the same proxy.
 *   func_086800 is the accepted point in volume test. The object id 0x0DF700B4
 *   of the partner is not named.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1967F0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1967F0 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct TriggerVolume TriggerVolume;
typedef struct Voice Voice;
typedef struct Actor Actor;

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
    char pad08[0x1C];
    unsigned int id;
    char pad28[0x17];
    unsigned char mode;
} Model;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    int mesh;
    int key;
    Sound *sound;
} Material;

typedef struct {
    Actor *partner;
    TriggerVolume *open_volume;
    TriggerVolume *close_volume;
    Path *path;
    float duration;
    float step;
    Material *material;
    char pad1C[4];
    unsigned char once;
    char pad21[0x18];
    unsigned char closed;
    unsigned char leave_requested;
    unsigned char switch_requested;
    Actor *controller;
    Actor *trigger;
    TriggerVolume *trigger_volume;
    char *counter;
    TriggerVolume *counter_volume;
} Door;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xA];
    unsigned char kind;
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
} Proxy;

typedef struct {
    Proxy proxy;
    unsigned char side;
    char pad19[3];
    Voice *voice;
} State;

typedef struct {
    Actor *actor;
    char pad04[0x18];
} Member;

struct Actor {
    char pad00[0x20];
    Vec4 forward;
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
};

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
} Hero;

extern "C" {
extern Pool D_00244FF8[];
extern Hero D_0024AA40;

extern Hero *func_003450(void);
extern void func_01A9F0(Vec4 *out);
extern Vec4 *func_01AA20(void);
extern int func_01AB50(TriggerVolume *volume);
extern void func_082B38(Actor *actor, Sound *sound, Voice **handle, int loop, int a, int b, unsigned char priority, int c, float volume, float pitch, float near, float far);
extern void func_082CA0(Voice *voice);
extern int func_083F28(Vec4 *min, Vec4 *max, Actor *owner);
extern int func_086800(const TriggerVolume *volume, const Vec4 *point);
extern void func_0973F8(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern int func_186B60(char *counter);
extern void func_197398(Actor *actor);
extern void func_197530(Actor *actor);
extern int func_197628(Actor *actor);
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Ease(const float &from, const float &to, float t)
{
    float square;

    if (t <= 0.0001f)
        return from;
    if (t >= 0.999f)
        return to;
    square = t * t;
    return (to - from) * (square * -2.0f * t + square * 3.0f) + from;
}

static __inline__ void EaseVector(Vec4 *out, const Vec4 *from, const Vec4 *to, float t)
{
    out->x = Ease(from->x, to->x, t);
    out->y = Ease(from->y, to->y, t);
    out->z = Ease(from->z, to->z, t);
}

static __inline__ unsigned int ProxyFlags(Actor *actor)
{
    Model *model = actor->model;
    ModelEntry *entry = &model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option0C == 0)
        flags = alt;
    if (entry->option10 != 0)
        flags |= 0x100;
    if (entry->option14 != 0)
        flags |= 0x200;
    if (model->mode == 1)
        flags |= 0x800;
    if (((unsigned int)actor->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(const Vec4 *a, const Vec4 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void RemoveProxy(Proxy *proxy)
{
    if (proxy->prev) {
        proxy->prev->next = proxy->next;
        if (proxy->next)
            proxy->next->prev = proxy->prev;
        proxy->prev = 0;
    }
}

static __inline__ void InsertProxy(Proxy *proxy, Vec4 *min, Vec4 *max, int far, unsigned int flags)
{
    RemoveProxy(proxy);
    proxy->far = far;
    func_0973F8(&D_00244FF8[far], proxy, min, max, flags);
}

static __inline__ void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_083F28(&min, &max, proxy->owner) != 0)
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    else
        RemoveProxy(proxy);
}

static __inline__ void PlaySound(Actor *actor, Sound *sound, State *state)
{
    if (sound)
        func_082B38(actor, sound, &state->voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void StopSound(Voice **handle)
{
    if (*handle) {
        func_082CA0(*handle);
        *handle = 0;
    }
}

static __inline__ int CountMembers(const Actor *group)
{
    const Member *members = (const Member *)group->state;
    int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (members[i].actor)
            count++;
    }
    return count;
}

static __inline__ unsigned char IsInFront(const Actor *actor, const Vec4 *point)
{
    Vec4 offset;

    Subtract(&offset, point, &actor->pos);
    return Dot(&offset, &actor->forward) > 0.0f;
}

static __inline__ bool IsActive(const Actor *actor)
{
    return actor->flags & 1;
}

static __inline__ int IsGone(const Door *door)
{
    if (door->partner->model->id == 0x0DF700B4 && CountMembers(door->partner) == 0)
        return 1;
    return !IsActive(door->partner);
}

static __inline__ int IsHeroInside(const TriggerVolume *volume, const Hero *hero)
{
    return func_086800(volume, &hero->pos);
}

static __inline__ void Turn(Actor *actor, int mode)
{
    actor->mode = mode;
    actor->progress = 1.0f - actor->progress;
}

static __inline__ void Open(Actor *actor)
{
    actor->progress = 0.0f;
    actor->mode = 6;
}

extern "C" void func_1967F0(Actor *actor)
{
    Door *door = actor->door;
    State *state = actor->state;

    if (door->trigger_volume && func_01AB50(door->trigger_volume))
        door->switch_requested = 1;

    switch (actor->mode) {
    case 6:
        func_197530(actor);
        door->closed = 1;
        if (actor->progress < 1.0f) {
            EaseVector(&actor->pos, &door->path->points[0], &door->path->points[1], actor->progress);
            MoveProxy(&state->proxy, ProxyFlags(actor) | 0x10);
            actor->progress += door->step;
            if (state->voice == 0)
                PlaySound(actor, door->material->sound, state);
        } else {
            StopSound(&state->voice);
            actor->mode = 7;
        }
        break;
    case 7:
        func_197530(actor);
        if (door->leave_requested) {
            if (door->counter_volume && IsHeroInside(door->counter_volume, &D_0024AA40)) {
                Turn(actor, 8);
                door->leave_requested = 0;
            }
        } else if (door->switch_requested) {
            Turn(actor, 8);
        } else {
            Vec4 point;

            func_01A9F0(&point);
            if (actor->status == 1) {
                if (state->side == IsInFront(actor, &point))
                    break;
                actor->status = 0;
            }
            if (door->open_volume) {
                int inside = func_086800(door->open_volume, &point);

                if (func_086800(door->open_volume, &func_003450()->pos))
                    break;
                if (inside ? !door->once : door->once)
                    break;
                Turn(actor, 8);
                if (door->once)
                    door->open_volume = 0;
                StopSound(&state->voice);
            }
        }
        break;
    case 8:
        func_197530(actor);
        EaseVector(&actor->pos, &door->path->points[1], &door->path->points[0], actor->progress);
        MoveProxy(&state->proxy, ProxyFlags(actor) | 0x10);
        actor->progress += door->step;
        if (actor->progress > 1.0f) {
            StopSound(&state->voice);
            actor->mode = 9;
        } else {
            int blocked = func_197628(actor);
            Vec4 point;

            func_01A9F0(&point);
            if (blocked || (door->open_volume && func_086800(door->open_volume, &point) && !door->switch_requested)) {
                StopSound(&state->voice);
                Turn(actor, 6);
            } else {
                if (state->voice == 0)
                    PlaySound(actor, door->material->sound, state);
            }
        }
        break;
    case 9:
        func_197398(actor);
        if (door->switch_requested) {
            actor->mode = 11;
        } else if (!door->once || !door->closed) {
            int blocked = func_197628(actor);
            Vec4 point;

            func_01A9F0(&point);
            if ((door->open_volume && func_086800(door->open_volume, &point)) || blocked)
                Open(actor);
        }
        break;
    case 10:
        func_197398(actor);
        if ((door->partner && CountMembers(door->partner) == 0) || (door->counter_volume && IsHeroInside(door->counter_volume, &D_0024AA40)))
            Open(actor);
        break;
    case 11:
        func_197398(actor);
        if (door->partner && IsGone(door)) {
            Open(actor);
            door->trigger_volume = 0;
            door->switch_requested = 0;
        }
        break;
    case 12:
        func_197398(actor);
        if ((door->trigger->flags & 7) != 1) {
            actor->status = 1;
            Open(actor);
            state->side = IsInFront(actor, func_01AA20());
        }
        break;
    case 13:
        func_197398(actor);
        if (!func_186B60(door->counter)) {
            actor->status = 1;
            Open(actor);
            state->side = IsInFront(actor, func_01AA20());
        }
        break;
    }
}
