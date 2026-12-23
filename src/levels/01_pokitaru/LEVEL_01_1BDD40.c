/* RAC5 role
 * Symbol: func_1BDD40
 * Name: SetEnemyState
 * Kind: descriptive
 * Subsystem: Enemies / State machine
 * Confidence: high
 * Behavior: Switches an enemy to a new state unless it is already in it.
 *   Starts the animation of the state and prepares what the state needs: a
 *   random wait time, the aim range, a sight test from both muzzles to the
 *   player with a fallback to the chase state, a new walk target near the
 *   enemy, a retreat of three units, or the death setup with its sound
 *   stopped.
 * Evidence: func_07CD28 and func_07CB58 start animations, func_026D38 tests
 *   the line between two points while the enemy's own grid entry in D_0022F6F8
 *   is flagged, func_1BEFC8 picks a point on a ring around the enemy, and
 *   func_030AB8 corrects a position. The accepted update functions
 *   LEVEL_01:0x1BC688 and LEVEL_01:0x1BDAB0 call it with state numbers. The
 *   class of the enemy is not named.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1BDD40; one complete USA placement
 */

/* LEVEL_01.REL:0x1BDD40 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned short index;
    char pad02;
    unsigned char group;
} Handle;

typedef struct {
    char pad00[8];
    unsigned short flags;
    char pad0A[6];
} Item;

typedef struct {
    char pad00[0x64];
    Item *items;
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
} Path;

typedef struct {
    void *spawner;
    Path path;
    char pad2C[0x18];
    float range;
    void *link;
    char pad4C[0x0C];
    unsigned char armed;
    char pad59[3];
    unsigned char step;
} Config;

typedef struct {
    Handle handle;
    char pad04[0x40];
    Vec4 eye;
    char pad54[0x1C];
    void *sound;
} Data;

typedef struct {
    char pad00[8];
    float rate;
} Animator;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
    char pad40[5];
    unsigned char state;
    unsigned char visible;
    char pad47;
    Animator *animator;
    char pad4C[8];
    Config *config;
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
} Moby;

extern Group D_0022F6F8[];

extern int rand(void);
extern void SND_StopPositionalSound__FP14SND_Positionalb(void *sound, int now);
extern void func_01A338(Vec4 *eye);
extern int func_026D38(Vec4 *from, Vec4 *to);
extern int func_030AB8(Path *path, Vec4 *position, int check);
extern float func_07CA10(Moby *moby, unsigned int animation);
extern void func_07CB58(Moby *moby, float blend, unsigned int animation);
extern void func_07CD28(Moby *moby, unsigned int animation, int a, int b, float blend, float start);
extern int func_07CE40(Moby *moby);
extern void func_125E78(Vec4 *out, Moby *moby, Vec4 *point);
extern void func_15A2F8(void *link, Moby *moby);
extern void func_1BEFC8(float near, float far, Moby *moby, Vec4 *out);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void Play(Moby *moby, unsigned int animation)
{
    func_07CD28(moby, animation, 0, 1, 0.125f, 0.0f);
}

static __inline__ void Mark(Handle *handle)
{
    if (handle->index != 0xFFFF) {
        Item *item = &D_0022F6F8[handle->group].items[handle->index];

        item->flags |= 8;
    }
}

static __inline__ void Unmark(Handle *handle)
{
    if (handle->index != 0xFFFF) {
        Item *item = &D_0022F6F8[handle->group].items[handle->index];

        item->flags &= ~8;
    }
}

static __inline__ unsigned char IsClear(Handle *handle, Vec4 *from, Vec4 *to)
{
    int clear;

    Mark(handle);
    clear = func_026D38(from, to);
    Unmark(handle);
    return clear;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Stop(Path *path)
{
    path->distance = 0;
    path->turn = 0;
    path->speed = 0;
    path->turnX = 0.0f;
    path->turnZ = 0.0f;
}

void func_1BDD40(Moby *moby, int state)
{
    Config *config = moby->config;
    Data *data = moby->data;
    Vec4 point;
    Vec4 eye;

    if (state == moby->state)
        return;
    switch (state) {
    case 9:
        func_07CB58(moby, 0.0f, 6);
        break;
    case 6:
        if (config->armed)
            func_07CB58(moby, func_07CA10(moby, 0x10), 0x10);
        else
            func_07CB58(moby, func_07CA10(moby, 0xF), 0xF);
        break;
    case 7:
        config->range *= 1.5f;
        if (config->armed)
            Play(moby, 9);
        else
            Play(moby, 8);
        break;
    case 10:
        moby->timer = RandomFloat(2.0f, 4.0f);
        Play(moby, 4);
        break;
    case 11:
        Play(moby, 0xD);
        break;
    case 12:
        config->range *= 1.5f;
        Play(moby, 0xE);
        moby->animator->rate = RandomFloat(0.8f, 1.2f);
        break;
    case 13:
        if (func_07CE40(moby) != 5)
            func_07CD28(moby, 5, 0, 1, 0.05f, 0.0f);
        break;
    case 15: {
        unsigned char clear;

        point.x = -0.608f;
        point.y = 1.304f;
        point.z = 1.149f;
        func_125E78(&point, moby, &point);
        func_01A338(&eye);
        clear = IsClear(&data->handle, &point, &eye);
        if (clear) {
            point.x = 0.588f;
            point.y = 1.274f;
            point.z = 1.149f;
            func_125E78(&point, moby, &point);
            clear = IsClear(&data->handle, &point, &eye);
        }
        if (!clear) {
            moby->state = 0xF;
            func_1BDD40(moby, 0x11);
            return;
        }
        Play(moby, 0);
        break;
    }
    case 16:
        func_01A338(&data->eye);
        config->step = 0;
        Play(moby, 1);
        break;
    case 18:
        Play(moby, 2);
        break;
    case 17: {
        float blend;

        func_1BEFC8(2.5f, 4.0f, moby, &point);
        config->path.x = point.x;
        config->path.z = point.z;
        moby->timer = 1.0f;
        blend = 0.125f;
        if (moby->state == 0x13)
            blend = 0.5f;
        func_07CD28(moby, 5, 0, 1, blend, 0.0f);
        break;
    }
    case 19:
        moby->visible = 0;
        Play(moby, 7);
        break;
    case 21:
        if (moby->state != 6)
            Play(moby, 0xC);
        break;
    case 22:
        SND_StopPositionalSound__FP14SND_Positionalb(data->sound, 1);
        moby->flags |= 8;
        if (rand() & 1)
            Play(moby, 0xB);
        else
            Play(moby, 0xA);
        break;
    case 23:
        moby->timer = 3.0f;
        Play(moby, 4);
        break;
    case 24:
        Play(moby, 5);
        break;
    case 25:
        func_07CB58(moby, 0.0f, 0x13);
        break;
    case 26:
        Play(moby, 0);
        func_15A2F8(config->link, moby);
        break;
    case 27:
        config->step = 0;
        Play(moby, 1);
        break;
    case 29:
        config->step = 0;
        Play(moby, 1);
        break;
    case 20:
    case 30:
        Play(moby, 0x11);
        moby->timer = 2.0f;
        break;
    case 28:
    case 31:
        Play(moby, 0);
        break;
    case 32: {
        Path *path = &config->path;
        Vec4 position;

        config->step = 0;
        Stop(path);
        /* a step of three units backward on the ground: x and z */
        point.x = moby->front.x * -3.0f;
        point.y = moby->front.z * -3.0f;
        Copy(&position, &moby->position);
        position.x += point.x;
        position.z += point.y;
        func_030AB8(path, &position, 1);
        path->x = position.x;
        path->z = position.z;
        moby->timer = 0.0f;
        func_07CD28(moby, 1, 0, 1, 0.125f, moby->timer);
        break;
    }
    }
    moby->state = state;
}
