/* RAC5 role
 * Symbol: func_1C1FA0
 * Name: UpdateChargeState
 * Kind: inferred
 * Subsystem: Moby / Group attacker states
 * Confidence: medium
 * Behavior: Runs one frame of a state that moves an actor toward the player.
 *   It leaves the state when the zone test fails or the timer has run out,
 *   otherwise steers to the player position, registers the two corners of the
 *   actor box in the spatial pool again and tests for a hit. After the move it
 *   switches state when the hit test succeeds, when the player is behind the
 *   actor, or when another member of the group with the same model and in
 *   state 15 stands within 2.5 units in front of it.
 * Evidence: func_01ACA0 returns the player position copied to the steering
 *   record, func_0308E8 and func_030FC0 are the two movement steps,
 *   func_09D778 and func_09D190 remove and add the box in the pool D_0027E978,
 *   and func_1C1258 is the state change with the old and the new state. The
 *   meaning of states 3, 10, 11, 15 and 17 and the class name are not proven.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1C1FA0; one complete USA placement
 */

/* LEVEL_08.REL:0x1C1FA0 */
typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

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

typedef struct {
    unsigned short handle;
    char pad02;
    unsigned char pool;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char newPool;
    char pad21;
    unsigned short extraFlags;
} Node;

typedef struct {
    Object *object;
    char pad04[0x18];
} Member;

typedef struct {
    char pad00[0x58];
    Member *members;
} Group;

typedef struct {
    float x;
    float z;
    char pad08[0x28];
    Group *group;
    char pad34[9];
    unsigned char direct;
    char pad3E[2];
    void *target;
    int zone;
} Steering;

struct Object {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    Model *model;
    unsigned char index;
    unsigned char state;
    char pad46[0x0E];
    Steering *steering;
    Node *node;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad[0x68];
} Pool;

extern Pool D_0027E978[];
extern char D_002716D8[];
extern char D_00251E68[];
extern float D_002574C0;

extern float sqrtf(float x);
extern unsigned char func_01AE08(int zone);
extern Vec3 *func_01ACA0(void);
extern int func_1C10C8(Object *object);
extern void func_1C1258(Object *object, int state, int next);
extern int func_1C1E88(Object *object);
extern int func_0308E8(float amount, Steering *steering, Object *object, char *settings, unsigned int flags);
extern int func_030FC0(Steering *steering, Object *object, char *settings, Vec3 *direction, int flags);
extern void func_09D778(Pool *pool, unsigned int index);
extern void func_09D190(Pool *pool, Node *node, float *low, float *high, unsigned int flags);

static __inline__ void SetState(Object *object, int next)
{
    func_1C1258(object, object->state, next);
}

static __inline__ unsigned char IsOutsideZone(int zone)
{
    return func_01AE08(zone) ^ 1;
}

static __inline__ void Add3(float *d, const Vec3 *a, const Vec3 *b)
{
    d[0] = a->x + b->x;
    d[1] = a->y + b->y;
    d[2] = a->z + b->z;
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

static __inline__ void Release(Pool *pool, Node *node)
{
    if (node->handle != 0xFFFF) {
        func_09D778(pool, node->handle);
        node->handle = 0xFFFF;
    }
}

static __inline__ void Relink(Node *node, int pool, float *low, float *high, unsigned int flags)
{
    Release(&D_0027E978[node->pool], node);
    node->pool = pool;
    func_09D190(&D_0027E978[pool], node, low, high, flags);
}

static __inline__ void UpdateBox(Node *node)
{
    float low[4];
    float high[4];
    Object *owner = node->owner;

    Add3(low, &node->low, &owner->position);
    Add3(high, &node->high, &owner->position);
    Relink(node, node->newPool, low, high, NodeFlags(owner) | node->extraFlags);
}

static __inline__ void OffsetXZ(Vec2 *d, const Vec3 *to, const Vec3 *from)
{
    d->x = to->x - from->x;
    d->z = to->z - from->z;
}

static __inline__ float DotXZ(const Vec2 *a, const Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float Normalize2(Vec2 *v)
{
    float sq = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float s;
    float r;

    if (sq < 2.3841858e-07f) {
        r = 0.0f;
    } else {
        s = sqrtf(sq);
        sq = one / s;
        v->x = sq * v->x;
        v->z = sq * v->z;
        r = s;
    }
    return r;
}

void func_1C1FA0(Object *object)
{
    Steering *steering = object->steering;
    Node *node = object->node;
    Vec3 *player;
    Group *group;

    if (IsOutsideZone(steering->zone)) {
        if (steering->target)
            SetState(object, 0x11);
        else
            SetState(object, 3);
        return;
    }
    if (object->timer <= 0.0f) {
        SetState(object, func_1C10C8(object));
        return;
    }
    player = func_01ACA0();
    steering->x = player->x;
    steering->z = player->z;
    if (steering->direct)
        func_0308E8(D_002574C0, steering, object, D_002716D8, 0);
    else
        func_030FC0(steering, object, D_00251E68, &object->forward, 0);
    UpdateBox(node);
    if (func_1C1E88(object)) {
        SetState(object, 0xB);
        return;
    }
    {
        Vec2 to;

        OffsetXZ(&to, func_01ACA0(), &object->position);
        Normalize2(&to);
        if (DotXZ(&to, &object->forward) <= 0.0f)
            SetState(object, 0xA);
    }
    group = steering->group;
    if (group) {
        Model *model = object->model;
        unsigned int i;

        for (i = 0; i < 12; ++i) {
            Member *member = &group->members[i];
            Object *other = member->object;

            if (other && other->model == model && other->state == 0xF) {
                Vec2 away;

                OffsetXZ(&away, &other->position, &object->position);
                if (Normalize2(&away) < 2.5f && DotXZ(&away, &object->forward) >= 0.7f) {
                    SetState(object, 0xA);
                    return;
                }
            }
        }
    }
}
