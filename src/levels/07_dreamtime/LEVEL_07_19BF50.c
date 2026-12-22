/* RAC5 role
 * Symbol: func_19BF50
 * Name: Lvl07Platform_Update
 * Kind: descriptive
 * Subsystem: Moby / Lvl07Platform
 * Confidence: high
 * Behavior: Runs one frame of the platform. When the finished flag is set it
 *   only releases the attached objects once the player is inside the platform
 *   volume. Otherwise it moves to the next stage when the platform has reached
 *   the start height of that stage, steps a damped spring toward the stage
 *   speed, moves the platform and records the lift for the player, calls the
 *   stage callback, registers the platform in the grid again, gives the height
 *   to the attached objects, and shows a message when the platform is more
 *   than 2 units above the player on an end stage.
 * Evidence: The module names this callback Lvl07Platform::update; D_00239850
 *   is the stage table with the enter and update callbacks, D_002398B8 holds
 *   the spring constants, func_0976E0 and func_0970F8 remove and add the node
 *   in D_00244FF8, and func_03CB68 receives the id 0x2C. The names of the
 *   stage fields and of the message are not proven.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19BF50; one complete USA placement
 */

/* LEVEL_07.REL:0x19BF50 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
    int flag0C;
    int flag10;
    int flag14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;
typedef struct Platform Platform;
typedef struct Stage Stage;

typedef struct Actor {
    char pad00[0x30];
    Vec4 position;
    char pad40[0x24];
    unsigned int flags;
    char pad68[0x18];
} Actor;

typedef struct {
    char pad00[0x0C];
    Actor *actors;
    char pad10[0x20];
    int count;
} ActorList;

typedef struct {
    Object *object;
    char pad04[0x18];
} Member;

typedef struct {
    Member members[12];
} Group;

typedef struct {
    unsigned short handle;
    unsigned char kind;
    unsigned char far;
    Object *owner;
    float step;
    float velocity;
    float scale;
    ActorList *actors;
    void *sound;
    unsigned char stage;
} Node;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Model *model;
    unsigned char index;
    char pad45[0x0F];
    Platform *platform;
    void *node;
    char pad5C[8];
    unsigned int flags;
};

struct Platform {
    char pad00[0x14];
    Object *leader;
    Object *first[2];
    Object *second[2];
    char pad28[4];
    Object *target;
    const struct TriggerVolume *volume;
};

struct Stage {
    float start;
    float speed;
    void (*update)(Object *object, Node *node, Platform *platform, Stage *stage);
    void (*enter)(Object *object, Node *node, Platform *platform, Stage *stage);
    unsigned char last;
    unsigned char carries;
    unsigned char ends;
};

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    char pad00[0x68];
} Grid;

typedef struct {
    char pad000[0x30];
    Vec4 position;
    char pad040[0x920];
    unsigned long flags;
    char pad968[0x140];
    float lift;
} Hero;

extern Stage D_00239850[];
extern SpringSettings D_002398B8;
extern Grid D_00244FF8[];
extern Hero D_0024AA40;
extern float D_0020359C;
extern unsigned int D_0021D074;
extern unsigned char D_0021D080;
extern unsigned char D_0021D081;

extern int func_086800(const struct TriggerVolume *volume, const Vec4 *point);
extern void func_07E7F0(Object *object, int notify);
extern int func_083F28(Vec4 *low, Vec4 *high, Object *object);
extern void func_0976E0(Grid *grid, unsigned int handle);
extern void func_0970F8(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_174AC8(Actor *actor, float height);
extern void func_03CB68(int id);

static __inline__ int IsInside(const struct TriggerVolume *volume, Hero *hero)
{
    return func_086800(volume, &hero->position);
}

static __inline__ int *Min(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, SpringSettings *s)
{
    float stiffness = s->stiffness;
    float damping = s->damping;
    float limit = s->limit;
    int most = 2;
    int wanted = (int)(D_0020359C * 59.998802f);
    int steps = *Min(&wanted, &most);

    if (steps > 0) {
        do {
            *vel = (target - *pos) * stiffness - *vel * damping;
            if (*vel > limit) {
                *vel = limit;
            } else if (*vel < -limit) {
                *vel = -limit;
            }
            *pos += *vel;
        } while (--steps != 0);
    }
}

static __inline__ int IsZero(float value)
{
    return __builtin_fabsf(value) <= 1e-05f;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    ModelEntry *entry = &object->model->entries[object->index];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->flag0C == 0)
        flags = plain;
    if (entry->flag10 != 0)
        flags |= 0x100;
    if (entry->flag14 != 0)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Release(Grid *grid, Node *node)
{
    if (node->handle != 0xFFFF) {
        func_0976E0(grid, node->handle);
        node->handle = 0xFFFF;
    }
}

static __inline__ void Relink(Node *node, int far, Vec4 *low, Vec4 *high, unsigned int flags)
{
    Release(&D_00244FF8[node->far], node);
    node->far = far;
    func_0970F8(&D_00244FF8[far], node, low, high, flags);
}

static __inline__ void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_083F28(&low, &high, node->owner)) {
        int far = IsFar(&low, &high);

        Relink(node, far, &low, &high, flags);
    } else {
        Release(&D_00244FF8[node->far], node);
    }
}


void func_19BF50(Object *object)
{
    Node *node = object->node;
    Platform *platform = object->platform;
    Stage *stage = &D_00239850[node->stage];

    if (D_0021D081) {
        unsigned int i;

        if (IsInside(platform->volume, &D_0024AA40))
            D_0021D080 = 1;
        if (!D_0021D080)
            return;
        func_07E7F0(platform->target, 1);
        for (i = 0; i < D_0021D074; ++i) {
            func_07E7F0(platform->first[i], 1);
            func_07E7F0(platform->second[i], 1);
        }
        func_07E7F0(object, 1);
        return;
    }
    if (!stage->last && D_00239850[node->stage + 1].start <= object->position.y) {
        node->scale = 1.0f;
        stage = &D_00239850[++node->stage];
        if (stage->enter)
            stage->enter(object, node, platform, stage);
    }
    StepSpring(&node->step, &node->velocity, stage->speed * node->scale, &D_002398B8);
    if (!(unsigned char)IsZero(node->step)) {
        object->position.y += node->step;
        D_0024AA40.lift += node->step;
        D_0024AA40.flags |= 0x80000000000000;
    }
    if (stage->update)
        stage->update(object, node, platform, stage);
    MoveNode(node, NodeFlags(object) | 0x1000);
    if (stage->carries) {
        Actor *actor;
        Actor *end;
        unsigned int i;

        for (i = 0; i < 12; ++i) {
            Member *member = &((Group *)platform->leader->node)->members[i];

            if (member->object)
                member->object->position.y = object->position.y;
        }
        actor = node->actors->actors;
        end = actor + node->actors->count;
        for (; actor != end; ++actor) {
            if (actor->flags & 1)
                func_174AC8(actor, object->position.y);
        }
    }
    if (stage->ends && object->position.y - D_0024AA40.position.y > 2.0f)
        func_03CB68(0x2C);
}
