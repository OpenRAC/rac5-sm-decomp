/* RAC5 role
 * Symbol: func_14CEC0
 * Name: UpdateBustyNurse
 * Kind: descriptive
 * Subsystem: Enemies / Nurse robot
 * Confidence: high
 * Behavior: Per-frame update of the nurse enemy, driven by the state byte.
 *   It waits or wanders between random points while the player is outside its
 *   volume, starts to chase when the start check changes, follows the player
 *   along its path and attacks at close range, walks sideways for a random
 *   time in the strafe state, and breaks up with a sound and an effect after
 *   it was destroyed. While it moves, it is registered again in the near or
 *   far visibility pool.
 * Evidence: The class table of BustyNurse holds this address as its update
 *   entry, between the start function LEVEL_06:0x14CBE0 and the hit function
 *   LEVEL_06:0x14D9C8. LEVEL_06:0x14DBD8 sets the state and its animation,
 *   LEVEL_06:0x14DE00 picks a random goal around the actor, LEVEL_06:0x14DF10
 *   returns the next state from the volume test, and LEVEL_06:0x018CB0 is
 *   called with the position and forward vector for the attack.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x14CEC0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x14CEC0 */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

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

typedef struct Actor Actor;

typedef struct Proxy {
    struct Proxy *next;
    char pad04[0xB];
    unsigned char far;
    Actor *owner;
    struct Proxy *prev;
    float since_hit;
} Proxy;

typedef struct Path Path;
typedef struct Volume Volume;

typedef struct {
    int parts;
} Wreck;

typedef struct {
    Vec2 goal;
    char pad08[0x24];
    Path *path;
    Volume *volume;
    char pad34[8];
    unsigned char provoked;
    unsigned char armed;
    unsigned char index;
    unsigned char side;
    Wreck wreck;
} Nurse;

struct Actor {
    Matrix matrix;
    Model *model;
    unsigned char model_index;
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    Nurse *nurse;
    Proxy *proxy;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    float speed;
    float turn;
    float range;
    float slow;
} Motion;

typedef struct {
    char pad00[0x68];
} Pool;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct Voice Voice;

extern const float D_001FC6C0;
extern const Motion D_0020C9F0;
extern const Motion D_0020CA20;
extern Pool D_0021C478[];
extern Sound *D_00380668;

extern int rand(void);
extern int func_0141D0(Actor *actor, float height, float range, float threshold);
extern int func_018CB0(int kind, int count, Vec3 *origin, Vec3 *direction, Actor *source, float amount, float raise);
extern float func_025378(void);
extern int func_02E2E0(float amount, Nurse *nurse, Actor *actor, const Motion *motion, unsigned int flags);
extern int func_02EF38(Nurse *nurse, Actor *actor, const Motion *motion, unsigned int flags);
extern int func_02F5B0(Nurse *nurse, Actor *actor, Path *path, int index, float slack, float range, int flags);
extern void func_076268(Actor *actor, int notify);
extern float func_076688(Actor *actor);
extern int func_0766B0(Actor *actor, int mode);
extern void func_076908(Actor *actor, unsigned int animation, float blend, int c, int d, float start);
extern void func_07A5B0(Actor *actor, Sound *sound, Voice **voice, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near, float far);
extern int func_07B530(Vec4 *min, Vec4 *max, Actor *actor);
extern void func_08E1C0(Pool *pool, Proxy *proxy, Vec4 *min, Vec4 *max, unsigned int flags);
extern void func_0E89F0(unsigned int index, Vec3 *position);
extern void func_14DBD8(Actor *actor, int state);
extern void func_14DE00(Actor *actor);
extern int func_14DF10(Actor *actor);
extern int func_1BA290(Wreck *wreck, Actor *actor, float raise);

static __inline__ unsigned int ProxyFlags(Actor *actor)
{
    Model *model = actor->model;
    ModelEntry *entry = &model->entries[actor->model_index];
    unsigned int base = actor->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->option0C == 0)
        flags = plain;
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

static __inline__ void Unlink(Proxy *proxy)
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
    Unlink(proxy);
    proxy->far = far;
    func_08E1C0(&D_0021C478[far], proxy, min, max, flags);
}

static __inline__ void MoveProxy(Proxy *proxy, unsigned int flags)
{
    Vec4 min;
    Vec4 max;

    if (func_07B530(&min, &max, proxy->owner) != 0) {
        InsertProxy(proxy, &min, &max, IsFar(&min, &max), flags);
    } else {
        Unlink(proxy);
    }
}

static __inline__ float Random(float range, float low)
{
    return rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ int RandomBelow(int limit)
{
    return rand() % limit;
}

static __inline__ void Play(Actor *actor, Sound *sound)
{
    if (sound)
        func_07A5B0(actor, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void Animate(Actor *actor, unsigned int animation)
{
    func_076908(actor, animation, 0.125f, 0, 1, 0.0f);
}

void func_14CEC0(Actor *actor)
{
    Proxy *proxy = actor->proxy;
    Nurse *nurse = actor->nurse;

    proxy->since_hit += 0.033333335f;
    switch (actor->state) {
    case 0:
        nurse->provoked = 0;
        if (nurse->armed)
            func_14DBD8(actor, 4);
        else
            func_14DBD8(actor, 3);
        break;
    case 1:
        nurse->provoked = 1;
        if (nurse->armed)
            func_14DBD8(actor, 4);
        else
            func_14DBD8(actor, 3);
        break;
    case 2:
        break;
    case 3:
        if (func_14DF10(actor) != 3)
            func_14DBD8(actor, 5);
        break;
    case 4:
        if (func_14DF10(actor) != 4)
            func_14DBD8(actor, 5);
        if (actor->phase == 0) {
            int result = func_02E2E0(D_001FC6C0, nurse, actor, &D_0020C9F0, 0);

            if (result == 0) {
                actor->timer = Random(4.0f, 1.0f);
                actor->phase = 1;
                Animate(actor, 0);
                break;
            }
            if (result == 2)
                func_14DE00(actor);
            MoveProxy(actor->proxy, ProxyFlags(actor) | 0x10);
        } else {
            actor->timer -= 0.033333335f;
            if (actor->timer <= 0.0f) {
                actor->phase = 0;
                Animate(actor, 5);
                func_14DE00(actor);
            }
        }
        break;
    case 5:
        if (func_0766B0(actor, 0))
            func_14DBD8(actor, func_14DF10(actor));
        break;
    case 6: {
        int result = func_02F5B0(nurse, actor, nurse->path, nurse->index, 0.9f, 2.0f, 0);

        if (result == 0) {
            if (actor->phase == 4 && actor->timer >= 1.5f) {
                actor->phase = 0;
                Animate(actor, 4);
            }
        } else if (result == 2) {
            if (actor->phase == 0) {
                actor->phase = 1;
                Animate(actor, 7);
            }
        } else if (result == 1) {
            if (actor->phase != 4) {
                actor->phase = 4;
                Animate(actor, 0);
            }
        }
        switch (actor->phase) {
        case 0:
            MoveProxy(actor->proxy, ProxyFlags(actor) | 0x10);
            func_02EF38(nurse, actor, &D_0020CA20, 0);
            break;
        case 1:
            if (func_0766B0(actor, 0)) {
                actor->phase = 2;
                Animate(actor, 2);
            }
            break;
        case 2:
            if (func_076688(actor) >= 0.16666667f) {
                if (func_0141D0(actor, 0.25f, 4.0f, 0.9f))
                    func_018CB0(2, 1, (Vec3 *)&actor->matrix.position, (Vec3 *)&actor->matrix.forward, actor, 4.0f, 1.0f);
                actor->phase = 3;
            }
            break;
        case 3:
            if (func_0766B0(actor, 0)) {
                actor->phase = 4;
                func_076908(actor, 0, 0.125f, 0, 1, 0.0f);
                actor->timer = 0.0f;
            }
            break;
        case 4:
            actor->timer += 0.033333335f;
            if (result == 2) {
                if (actor->timer >= func_025378() * 1.5f) {
                    actor->phase = 1;
                    Animate(actor, 7);
                }
            }
            break;
        }
        break;
    }
    case 7: {
        int result;

        if (actor->phase == 0) {
            result = func_02E2E0(D_001FC6C0, nurse, actor, &D_0020CA20, 0);
            if (result == 0) {
                actor->timer = Random(6.0f, 4.0f);
                actor->phase = 1;
                break;
            }
        } else {
            if (nurse->side) {
                nurse->goal.x = actor->matrix.position.x + actor->matrix.right.x;
                nurse->goal.y = actor->matrix.position.z + actor->matrix.right.z;
            } else {
                float x = -actor->matrix.right.x;
                float z;

                nurse->goal.x = actor->matrix.position.x + x;
                z = -actor->matrix.right.z;
                nurse->goal.y = actor->matrix.position.z + z;
            }
            result = func_02E2E0(D_001FC6C0, nurse, actor, &D_0020CA20, 0);
            actor->timer -= 0.033333335f;
            if (actor->timer <= 0.0f) {
                func_14DE00(actor);
                actor->phase = 0;
                nurse->side = RandomBelow(2);
            }
        }
        if (result == 2) {
            func_14DE00(actor);
            actor->phase = 0;
            nurse->side = RandomBelow(2);
        }
        MoveProxy(actor->proxy, ProxyFlags(actor) | 0x10);
        func_14DBD8(actor, func_14DF10(actor));
        break;
    }
    case 8:
        if (func_1BA290(&nurse->wreck, actor, 1.0f)) {
            Vec3 position;

            Play(actor, D_00380668);
            position.x = actor->matrix.position.x;
            position.y = actor->matrix.position.y + 1.5f;
            position.z = actor->matrix.position.z;
            func_0E89F0(0x16, &position);
            func_076268(actor, 1);
        }
        break;
    case 9:
        if (func_0766B0(actor, 0))
            func_14DBD8(actor, 6);
        break;
    }
}
