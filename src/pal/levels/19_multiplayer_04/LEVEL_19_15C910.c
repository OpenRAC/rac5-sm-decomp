/* RAC5 role
 * Symbol: func_15C910
 * Name: UpdateMP04Truck
 * Kind: descriptive
 * Subsystem: Moby classes / MP04Truck
 * Confidence: high
 * Behavior: Per-frame update of the truck. In state 0 it waits and bobs a
 *   quarter unit around its stored height once every 50 frames. In state 1 it
 *   drives along the points of its path: it turns a smoothed direction by a
 *   tenth toward the next point, turns its forward axis by a tenth toward that
 *   direction on the ground plane, rebuilds its other two axes, speeds up to a
 *   limit, moves and updates its place in the grid. After the last point the
 *   object is destroyed. An engine sound is started when none is playing.
 * Evidence: The function is the update slot of the MP04Truck class. The path
 *   record holds points of 16 bytes and a count at 0x14, func_0749E8 gives the
 *   bounding box, func_086608 is the grid insertion, func_06F9A8 destroys an
 *   object and func_073660 starts a positional sound. One marked statement of
 *   the source is a guess and has no effect.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x15DC78
 */

/* LEVEL_19.REL:0x15DC78 */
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
    char pad00[4];
    Vec4 *points;
    char pad08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    char pad00[4];
    Path *path;
} TruckParams;

typedef struct Node {
    struct Node *next;
    char pad04[0x0B];
    unsigned char far;
    struct Moby *owner;
    struct Node **link;
} Node;

typedef struct {
    Node node;
    Vec3 direction;
    char pad24[8];
    float speed;
    float phase;
    float height;
    void *sound;
    unsigned char point;
} TruckData;

typedef struct Moby {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Model *model;
    unsigned char index;
    unsigned char state;
    char pad46[0x0E];
    TruckParams *params;
    TruckData *data;
    char pad5C[8];
    unsigned int flags;
} Moby;

typedef struct {
    char pad00[0x14];
    float values[4];
} Sound;

typedef struct {
    char pad00[0x68];
} Grid;

extern Sound *D_001BF024;
extern Vec4 D_001CDF48;
extern Grid D_001DE578[];

extern float cosf(float x);
extern float sqrtf(float x);
extern void func_06F9A8(Moby *moby, int notify);
extern void func_073660(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern int func_0749E8(Vec4 *low, Vec4 *high, Moby *moby);
extern void func_086608(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);

static __inline__ float WrapAngle(float angle)
{
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ unsigned int NodeFlags(Moby *moby)
{
    ModelEntry *entry = &moby->model->entries[moby->index];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (entry->flag0C == 0)
        flags = plain;
    if (entry->flag10 != 0)
        flags |= 0x100;
    if (entry->flag14 != 0)
        flags |= 0x200;
    if (moby->model->kind == 1)
        flags |= 0x800;
    if ((moby->flags >> 3) & 1)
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

static __inline__ void Unlink(Node *node)
{
    if (node->link) {
        *node->link = node->next;
        if (node->next)
            node->next->link = node->link;
        node->link = 0;
    }
}

static __inline__ void Relink(Node *node, int far, Vec4 *low, Vec4 *high, unsigned int flags)
{
    int index = far;

    Unlink(node);
    node->far = far;
    func_086608(&D_001DE578[index], node, low, high, flags);
}

static __inline__ void MoveNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0749E8(&low, &high, node->owner)) {
        int far = IsFar(&low, &high);

        Relink(node, far, &low, &high, flags);
    } else {
        Unlink(node);
    }
}

void func_15C910(Moby *moby)
{
    TruckParams *params = moby->params;
    TruckData *data = moby->data;
    Vec4 toward;
    float height;

    if (D_001BF024 && data->sound == 0)
        func_073660(moby, D_001BF024, &data->sound, 0, 0, 0, 0, 1, D_001BF024->values[0], D_001BF024->values[1],
                    D_001BF024->values[2], D_001BF024->values[3]);

    switch (moby->state) {
    case 0:
        data->phase += 1.0f;
        if (data->phase >= 50.0f)
            data->phase -= 50.0f;
        {
            float angle = data->phase * 6.2831855f / 50.0f;
            float shifted = angle - 3.1415927f;

            /* FAKEMATCH: brings the angle into the range of a turn and nobody reads the result. The registers in retail
             * show a branch on this value that leaves no instruction. Limits and wording are a guess, after the
             * helper whose result LEVEL_01:0x199710 ignores in the same way. */
            WrapAngle(shifted);
            height = data->height + cosf(shifted) * 0.25f;
            moby->position.y = height;
        }
        break;
    case 1:
        Subtract((Vec3 *)&toward, (Vec3 *)&params->path->points[data->point], (Vec3 *)&moby->position);
        if (Dot((Vec3 *)&toward, &data->direction) < 1.0f) {
            if (data->point >= params->path->count - 1) {
                func_06F9A8(moby, 1);
                return;
            }
            data->point++;
            Subtract((Vec3 *)&toward, (Vec3 *)&params->path->points[data->point], (Vec3 *)&moby->position);
        }
        Normalize((Vec3 *)&toward);
        Subtract((Vec3 *)&toward, (Vec3 *)&toward, &data->direction);
        AddScaled(&data->direction, (Vec3 *)&toward, 0.1f);
        Normalize(&data->direction);

        Subtract((Vec3 *)&toward, &data->direction, (Vec3 *)&moby->forward);
        toward.y = 0.0f;
        AddScaled((Vec3 *)&moby->forward, (Vec3 *)&toward, 0.1f);
        Normalize((Vec3 *)&moby->forward);
        Cross((Vec3 *)&moby->right, (Vec3 *)&D_001CDF48, (Vec3 *)&moby->forward);
        Cross((Vec3 *)&moby->up, (Vec3 *)&moby->forward, (Vec3 *)&moby->right);

        data->speed += (0.005555556f * STEP * STEP);
        if (data->speed > 2.0f)
            data->speed = 2.0f;
        AddScaled((Vec3 *)&moby->position, &data->direction, data->speed);
        MoveNode(&data->node, NodeFlags(moby) | 0x10);
        break;
    }
}
