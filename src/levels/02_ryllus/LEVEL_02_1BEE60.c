/* RAC5 role
 * Symbol: func_1BEE60
 * Name: SetEnemyState
 * Kind: descriptive
 * Subsystem: Enemies / State machine
 * Confidence: high
 * Behavior: Moves an enemy from one state to the next; the same state
 *   changes nothing. It stops the walk, clears a flag of the path node when
 *   states 4 or 9 end, and lets a waiting enemy join its group, or runs
 *   func_1BEC90 when there is no group. Then it starts the animation and timer
 *   of the new state: a random wait, a jump from the first to the second point
 *   of a path with the speed taken from the height and gravity, a random walk
 *   target, a sidestep, hiding the collision entry, or the end of the enemy.
 *   Except in state 14 the remembered sidestep side is reset.
 * Evidence: The accepted update functions call it with the current state
 *   byte and a new number. func_083710, func_0835F8 and func_0834F8 read and
 *   start animations, func_08B820 picks a random point of an area, func_1BFCB8
 *   picks a sidestep target, and func_09BF28 removes the entry from a pool of
 *   D_00246BF8. The class of the enemy is not named.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1BEE60; one complete USA placement
 */

/* LEVEL_02.REL:0x1BEE60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
} Node;

typedef struct {
    char pad00[0x58];
    Node *nodes;
} Route;

typedef struct {
    char pad00[0x60];
    unsigned char count;
} GroupInfo;

typedef struct {
    char pad00[0x40];
    int ready;
    char pad44[0x14];
    GroupInfo *info;
} Group;

typedef struct {
    float x;
    float z;
    float turnX;
    float turnZ;
    char pad10[0x0C];
    int distance;
    int speed;
    int turn;
    char pad28[4];
    void *home;
    Path *path;
    Route *route;
    int group;
    char pad3C[4];
    void *area;
    unsigned char waiting;
} Walk;

typedef struct {
    unsigned short index;
    char pad02;
    unsigned char pool;
} Handle;

typedef struct {
    char pad00[0x44];
    Handle handle;
    char pad48[0x30];
    Vec3 velocity;
    char pad84[4];
    int timer;
    char pad8C[4];
    unsigned char node;
    unsigned char placed;
    unsigned char sidestep;
    unsigned char side;
} Data;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char previous;
    char pad47[0x0D];
    Walk *walk;
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
} Moby;

typedef struct {
    char pad00[0x68];
} Pool;

extern int D_0021BD54;
extern Vec3 D_0022CE08;
extern Pool D_00246BF8[];

extern int rand(void);
extern float sqrtf(float x);
extern float ceilf(float x);
extern void func_031CC0(Walk *walk, Moby *moby, Path *path, unsigned char *placed);
extern void func_07A800(Moby *moby);
extern float func_0834F8(Moby *moby, unsigned int animation);
extern void func_0835F8(Moby *moby, unsigned int animation, float blend, int a, int b, float start);
extern int func_083710(Moby *moby);
extern void func_08B820(void *area, Vec3 *out);
extern void func_09BF28(Pool *pool, unsigned int index);
extern void func_183A70(Group *group, Moby *moby, void (*alone)(Moby *moby));
extern void func_1BEC90(Moby *moby);
extern void func_1BFCB8(Moby *moby);

static __inline__ void Play(Moby *moby, unsigned int animation)
{
    func_0835F8(moby, animation, 0.15f, 0, 1, 0.0f);
}

static __inline__ int RandomRange(int low, int high)
{
    int range = high - low;

    return rand() % range + low;
}

static __inline__ void Stop(Walk *walk)
{
    walk->distance = 0;
    walk->turn = 0;
    walk->speed = 0;
    walk->turnX = 0.0f;
    walk->turnZ = 0.0f;
}

static __inline__ int Resolve(int *group)
{
    Group *found;

    if (*group == 0)
        return 0;
    found = (Group *)(D_0021BD54 + *group);
    if (found->ready == 0) {
        *group = 0;
        return 0;
    }
    *group = (int)found;
    return 1;
}

static __inline__ void Join(int *group, Moby *moby, void (*alone)(Moby *moby))
{
    if (Resolve(group)) {
        if (((Group *)*group)->info->count < 12)
            func_183A70((Group *)*group, moby, alone);
    } else if (alone) {
        alone(moby);
    }
}

static __inline__ void Release(Pool *pool, unsigned short *index)
{
    if (*index != 0xFFFF) {
        func_09BF28(pool, *index);
        *index = 0xFFFF;
    }
}

static __inline__ void Hide(Moby *moby, Data *data)
{
    moby->flags |= 8;
    Release(&D_00246BF8[data->handle.pool], &data->handle.index);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / sqrtf(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float SetLength(Vec3 *v, float size)
{
    float scale;
    float length;

    scale = v->x * v->x + v->z * v->z;
    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = size / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

static __inline__ void Throw(Data *data, const Vec3 *direction, float speed)
{
    data->velocity.x = speed * direction->x;
    data->velocity.z = speed * direction->z;
    data->velocity.y = -0.01388889f;
}

static __inline__ void Leap(Moby *moby, Data *data, Path *path)
{
    float drop;
    float distance;

    Copy((Vec3 *)&moby->position, (Vec3 *)&path->points[0]);
    Subtract((Vec3 *)&moby->forward, (Vec3 *)&path->points[1], (Vec3 *)&path->points[0]);
    drop = moby->forward.y;
    moby->forward.y = 0.0f;
    distance = SetLength((Vec3 *)&moby->forward, 1.0f);
    Cross((Vec3 *)&moby->right, &D_0022CE08, (Vec3 *)&moby->forward);
    moby->right.w = 0.0f;
    Normalize((Vec3 *)&moby->right);
    Cross((Vec3 *)&moby->up, (Vec3 *)&moby->forward, (Vec3 *)&moby->right);
    moby->up.w = 0.0f;
    Throw(data, (Vec3 *)&moby->forward, distance / ceilf(sqrtf(2.0f * drop / -0.02777778f)));
}

void func_1BEE60(Moby *moby, unsigned char from, unsigned char to)
{
    Walk *walk;
    Data *data;

    if (to == from)
        return;
    walk = moby->walk;
    data = moby->data;
    Stop(walk);
    if (from == 4 || from == 9) {
        if (walk->route) {
            Node *node = &walk->route->nodes[data->node];

            node->flags &= ~4;
        }
    }
    if (to >= 5 && walk->waiting == 1) {
        moby->flags &= ~0x20;
        walk->waiting = 0;
        Join(&walk->group, moby, func_1BEC90);
    }
    switch (to) {
    case 0:
        to = 5;
        data->timer = RandomRange(30, 90);
        func_0834F8(moby, 8);
        break;
    case 1:
    case 3:
        Leap(moby, data, walk->path);
        func_0834F8(moby, 0xC);
        break;
    case 2:
        break;
    case 4:
        func_031CC0(walk, moby, walk->path, &data->placed);
        func_0834F8(moby, 0xB);
        break;
    case 5:
        data->timer = RandomRange(30, 90);
        if (func_083710(moby) != 8)
            Play(moby, 8);
        break;
    case 6:
        Play(moby, 9);
        break;
    case 7: {
        Vec3 target;

        if (walk->area)
            func_08B820(walk->area, &target);
        else
            func_08B820(walk->home, &target);
        walk->x = target.x;
        walk->z = target.z;
        moby->timer = RandomRange(90, 150);
        break;
    }
    case 8:
        data->timer = RandomRange(60, 90);
        if (func_083710(moby) != 0x10)
            Play(moby, 0x10);
        break;
    case 9:
        Play(moby, 0xE);
        break;
    case 10:
        Play(moby, 0xF);
        break;
    case 11:
        Play(moby, 0xB);
        break;
    case 12:
        Play(moby, 0);
        break;
    case 13:
    case 19:
        if (func_083710(moby) != 0xB)
            Play(moby, 0xB);
        break;
    case 14:
        func_1BFCB8(moby);
        break;
    case 15:
        moby->previous = 0;
        Play(moby, 2);
        break;
    case 16:
        Play(moby, 3);
        break;
    case 17:
        data->timer = 0;
        Play(moby, 4);
        break;
    case 18:
        Play(moby, 1);
        break;
    case 22:
        Hide(moby, data);
        Play(moby, 5);
        break;
    case 20:
        moby->timer = 0.0f;
        func_0835F8(moby, 7, 0.15f, 0, 1, moby->timer);
        break;
    case 21:
        Play(moby, 7);
        moby->previous = from;
        break;
    case 23:
        Hide(moby, data);
        Play(moby, 6);
        break;
    case 24:
        func_07A800(moby);
        break;
    }
    moby->state = to;
    if (to != 14)
        data->side = 0;
}
