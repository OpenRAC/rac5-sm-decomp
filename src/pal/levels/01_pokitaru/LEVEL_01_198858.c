/* RAC5 role
 * Symbol: func_198858
 * Name: PathAnimal_Update
 * Kind: descriptive
 * Subsystem: Creatures / Path animal
 * Confidence: high
 * Behavior: Per-frame update of an animal that follows a closed list of path
 *   points. In the two walking states it turns to the next point, moves
 *   forward while it sinks or rises a little, goes on to the next point when
 *   it is close enough, renews its collision proxy and changes to the other
 *   walking state at random. The fall state removes the proxy, measures the
 *   height above the ground and tells water from solid ground. The object then
 *   falls with a growing speed until it lands, where it either splashes and is
 *   removed or plays the landing sound and stays.
 * Evidence: The function is the update callback of the PathAnimal class. The
 *   state byte at 0x45 indexes a five entry jump table, the point index at
 *   0x2C of the instance data wraps at the count of the path record, and the
 *   rise per frame is 0.005 in state 0 and -0.008 in state 1. func_015EE8 and
 *   func_020570 return the ground height and the drop distance; flag 8 of the
 *   hit record clears the solid flag, which leads to the splash and the
 *   removal by func_07C670.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x199CF8
 */

/* LEVEL_01.REL:0x199CF8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x0C];
    int w0C;
    int w10;
    int w14;
    char pad18[0x1C];
} Shape;

typedef struct {
    char pad00[4];
    Shape *shapes;
    char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct {
    char pad00[0x68];
} Pool;

struct Moby;

typedef struct Node {
    struct Node *next;
    char pad04[0x0B];
    unsigned char large;
    struct Moby *owner;
    struct Node **previous;
} Node;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    float speed;
} Vars;

typedef struct {
    Node node;
    float soundTimer;
    float turn[3];
    float fallSpeed;
    unsigned char point;
    unsigned char falling;
} Data;

typedef struct {
    char pad00[8];
    float frame;
} Clip;

typedef struct {
    char pad00[8];
    float frame;
    char pad0C[8];
    Clip *clip;
} Animation;

typedef struct Moby {
    char pad00[0x20];
    Vec4 front;
    Vec4 pos;
    Model *model;
    unsigned char shape;
    unsigned char state;
    unsigned char solid;
    char pad47[1];
    Animation *animation;
    char pad4C[8];
    Vars *vars;
    Data *data;
    char pad5C[8];
    int flags;
    char pad68[8];
    float height;
} Moby;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[0x0C];
    unsigned short flags;
    char pad0E[2];
} Hit;

extern int D_0020F398;
extern Vec3 D_00217E88;
extern float D_00224E38[];
extern Pool D_0022F6F8[];
extern float D_0022F704;
extern Sound *D_00396E48;
extern Sound *D_00396E4C;
extern Sound *D_00396E50;

extern int rand(void);
extern float sqrtf(float x);
extern void func_013AB8(Moby *moby, float *turn, Vec3 *direction, float *settings, Vec3 *up);
extern int func_015EE8(float *height);
extern int func_020570(float *drop, Hit *hit, Vec4 *from, int mask, int flags, float depth);
extern void func_073F18(Moby *moby);
extern void func_073F78(Moby *moby, int amount);
extern void func_07C670(Moby *moby, int notify);
extern int func_07CAB8(Moby *moby, int flag);
extern void func_07CD28(Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_0809D0(Moby *moby, Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f,
                        float volume, float pitch, float near, float far);
extern int func_081D90(Vec4 *low, Vec4 *high, Moby *owner);
extern void func_095570(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int bits);
extern void *func_1B2880(Vec4 *position, Vec3 *up, int flags, float a, float b, float c, float d);

static __inline__ unsigned int ProxyBits(Moby *moby)
{
    Model *model = moby->model;
    Shape *shape = model->shapes + moby->shape;
    unsigned int base = moby->flags & 0x1420;
    unsigned int bits = base | 1;

    if (shape->w0C)
        bits = base | 0x81;
    if (shape->w10)
        bits |= 0x100;
    if (shape->w14)
        bits |= 0x200;
    if (model->kind == 1)
        bits |= 0x800;
    if (((unsigned int)moby->flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous) {
        *node->previous = node->next;
        if (node->next)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ int IsLarge(Vec4 *low, Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Insert(Node *node, Vec4 *low, Vec4 *high, unsigned int bits, unsigned int large)
{
    Unlink(node);
    node->large = large;
    func_095570(&D_0022F6F8[large], node, low, high, bits);
}

static __inline__ void UpdateProxy(Node *node, unsigned int bits)
{
    Vec4 low;
    Vec4 high;

    if (func_081D90(&low, &high, node->owner))
        Insert(node, &low, &high, bits, IsLarge(&low, &high));
    else
        Unlink(node);
}

static __inline__ float RandomFloat(float range, float low)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ void PlaySound(Moby *moby, Sound *sound)
{
    if (sound)
        func_0809D0(moby, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void SetTimer(float *timer, float range, float low)
{
    *timer = RandomFloat(range, low);
}

static __inline__ void Vec3_Sub(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ void Vec3_Scale(Vec3 *r, float scale)
{
    r->x *= scale;
    r->y *= scale;
    r->z *= scale;
}

static __inline__ void Vec3_AddScaled(Vec3 *r, Vec3 *a, float scale)
{
    r->x += a->x * scale;
    r->y += a->y * scale;
    r->z += a->z * scale;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Vec3_Normalize(Vec3 *r)
{
    float length2 = r->x * r->x + r->y * r->y + r->z * r->z;
    float length;

    if (length2 < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(length2);
    Vec3_Scale(r, 1.0f / length);
    return length;
}

static __inline__ void MoveForward(Moby *moby, float speed, float rise)
{
    Vec3_AddScaled((Vec3 *)&moby->pos, (Vec3 *)&moby->front, speed);
    moby->pos.y += rise;
}

static __inline__ void FollowPath(Moby *moby, Vars *vars, Data *data, int hop)
{
    Path *path = vars->path;
    Vec3 direction;
    float distance;

    Vec3_Sub(&direction, (Vec3 *)&path->points[data->point], (Vec3 *)&moby->pos);
    distance = Vec3_Normalize(&direction);
    func_013AB8(moby, data->turn, &direction, D_00224E38, &D_00217E88);
    MoveForward(moby, vars->speed, hop ? 0.005f : -0.008f);
    if (distance <= vars->speed + 0.2f) {
        data->point++;
        if (data->point == path->count)
            data->point = 0;
    }
    UpdateProxy(&data->node, ProxyBits(moby));
}

static __inline__ int FindGround(float *drop, Hit *hit, Vec4 *from, int mask, int flags)
{
    return func_020570(drop, hit, from, mask, flags, from->y - D_0022F704);
}

static __inline__ void RemoveProxy(Moby *moby)
{
    Unlink(&moby->data->node);
}

void func_198858(Moby *moby, float elapsed)
{
    Vars *vars = moby->vars;
    Data *data = moby->data;

    switch (moby->state) {
    case 1:
        if (moby->animation->clip->frame < 0.1f)
            moby->animation->frame = 0.0f;
        FollowPath(moby, vars, data, 0);
        if (rand() % 50U == 0) {
            moby->animation->frame = RandomFloat(0.5f, 1.8f);
            moby->state = 0;
        }
        data->soundTimer -= elapsed;
        if (data->soundTimer <= 0.0f) {
            SetTimer(&data->soundTimer, 12.0f, 3.0f);
            PlaySound(moby, D_00396E4C);
        }
        break;
    case 0:
        FollowPath(moby, vars, data, 1);
        if (rand() % 80U == 0)
            moby->state = 1;
        break;
    case 2: {
        Hit hit;
        float ground;
        float height;
        int found;

        RemoveProxy(moby);
        height = 20.0f;
        found = func_015EE8(&ground);
        if (found)
            height = moby->pos.y - ground;
        if ((unsigned char)FindGround(&moby->height, &hit, &moby->pos, 0x29, 0)) {
            if (hit.flags & 8)
                moby->solid = 0;
            else
                moby->solid = 1;
        } else {
            if (found)
                moby->solid = 0;
            else
                moby->solid = 1;
            moby->height = height;
        }
    }
    case 3:
        if (!data->falling && func_07CAB8(moby, 0)) {
            func_07CD28(moby, 2, 0.15f, 0, 1, 0.0f);
            data->falling = 1;
        }
        data->fallSpeed += (0.011111112f * STEP * STEP);
        if (moby->height <= data->fallSpeed) {
            moby->pos.y -= moby->height;
            if (!moby->solid) {
                PlaySound(moby, D_00396E50);
                func_1B2880(&moby->pos, &D_00217E88, 0, 0.5f, RandomFloat(0.03999999f, 0.16f), 0.34906587f, 0.43633232f);
                func_07C670(moby, 1);
            } else {
                PlaySound(moby, D_00396E48);
                moby->state = 4;
                func_073F18(moby);
            }
        } else {
            moby->pos.y -= data->fallSpeed;
            moby->height -= data->fallSpeed;
        }
        break;
    case 4:
        func_073F78(moby, D_0020F398);
        break;
    }
}
