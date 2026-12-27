/* RAC5 role
 * Symbol: func_18E1F8
 * Name: LunaNPC_Update
 * Kind: descriptive
 * Subsystem: NPC / Luna
 * Confidence: high
 * Behavior: Per-frame update of the Luna NPC. It removes the object when the
 *   level flags ask for it, runs the behavior of the current state and picks
 *   the next state, keeps the collision proxy of a walking NPC up to date and
 *   turns the head toward the tracked position with a damped spring while
 *   state 1 is active. When the tracked position enters the volume of the next
 *   path point it advances to that point, and a change of the path segment
 *   starts the speed of the new segment.
 * Evidence: The function is the update callback of the LunaNPC class. The
 *   state byte at 0x45 indexes a 17 entry jump table and func_18EBB0 changes
 *   it; func_18EFC0 and func_18EF60 select the next state. The damped value at
 *   0x4F0 of the instance data goes to func_1230E8 with the head orientation
 *   at 0x4AC, and the point index at 0x4F8 selects the volume at 0x38 of the
 *   path record.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x18F670
 */

/* LEVEL_01.REL:0x18F670 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

extern "C" {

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
    char pad00[0x0C];
    float *speed;
} Segment;

typedef struct {
    char pad00[4];
    Segment *segments;
} Track;

typedef struct {
    char pad00[4];
    Vec4 *points;
} Path;

typedef struct {
    char pad00[0x64];
    int flags;
} Level;

typedef struct {
    char pad00[0x10];
    float speed;
    float lift;
    Track *track;
    char pad1C[0x10];
    unsigned char segment;
    char pad2D[0x0B];
    void *volumes[22];
    Path *path;
    Level *level;
    struct Moby *links[1];
} Vars;

typedef struct {
    char pad000[0x450];
    Node node;
    char pad468[0x34];
    float turnSpeed;
    char pad4A0[4];
    struct Moby *linked;
    char pad4A8[4];
    float head[4];
    char pad4BC[0x34];
    float turn;
    char pad4F4[4];
    unsigned char point;
    unsigned char moving;
    char pad4FA[1];
    unsigned char updated;
} Data;

typedef struct Moby {
    char pad00[0x20];
    Vec4 front;
    Vec4 pos;
    Model *model;
    unsigned char shape;
    unsigned char state;
    char pad46[0x0E];
    Vars *vars;
    Data *data;
    char pad5C[8];
    int flags;
} Moby;

extern Vec3 D_00217E98;
extern char D_00223E30[];
extern float D_00223E3C[];
extern Pool D_0022F6F8[];

extern void func_01A2A0(Vec4 *out);
extern Vec3 *func_01A2D0(void);
extern void func_0320E0(Vars *vars, Vec4 *point, Vec4 *from);
extern int func_0321B8(Vars *vars, Moby *moby, char *settings, int flags);
extern void func_032890(Vars *vars, Vec4 *pos, unsigned char segment);
extern float func_013708(Moby *moby, float *speed, float *lift, float *settings);
extern float func_013768(Moby *moby, float *speed, float *lift, Vec4 *target, float *settings);
extern float func_03BD88(void);
extern void func_07C670(Moby *moby, int notify);
extern float func_07CA90(Moby *moby);
extern int func_07CAB8(Moby *moby, int flag);
extern int func_081D90(Vec4 *low, Vec4 *high, Moby *owner);
extern int func_084708(void *volume, Vec4 *point);
extern void func_095570(Pool *pool, Node *node, Vec4 *low, Vec4 *high, unsigned int bits);
extern void func_1230E8(float *orientation, Vec3 *axis, float angle);
extern void func_18DA70(Moby *linked, unsigned char mode);
extern void func_18EBB0(Moby *moby, unsigned char from, unsigned char to);
extern int func_18EF60(Moby *moby);
extern int func_18EFC0(Moby *moby);
extern void func_18F3C8(Moby *moby, unsigned char segment, float speed);
extern void func_18F550(Moby *moby);
extern void func_18F5C8(Moby *moby);
extern void func_18FF78(Moby *moby);
extern long func_1908A0(Moby *link);
extern int func_1908F8(Moby *link);
extern int func_190928(Moby *link);
extern int func_190948(Moby *link);
extern float acosf(float x);
extern float sqrtf(float x);

static __inline__ unsigned int ProxyBits(Moby *moby)
{
    Model *model = moby->model;
    Shape *shape = model->shapes + moby->shape;
    unsigned int base = moby->flags & 0x1420;
    unsigned int alt = base | 1;
    unsigned int bits = base | 0x81;

    if (shape->w0C == 0)
        bits = alt;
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

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SubFlat(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = 0.0f;
    out->z = a->z - b->z;
}

static __inline__ void NormalizeFlat(Vec3 *v)
{
    float one = 1.0f;
    float len = v->x * v->x + v->z * v->z;

    if (len < 2.384185791015625e-07f)
        return;
    len = one / Sqrt(len);
    v->x = len * v->x;
    v->z = len * v->z;
}

static __inline__ void DirectionToTracked(Vec3 *out, Vec3 *from)
{
    SubFlat(out, func_01A2D0(), from);
    NormalizeFlat(out);
}

static __inline__ float DotFlat(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ float *ClampRef(float *v, float *lo, float *hi)
{
    if (*v < *lo)
        return lo;
    if (*hi < *v)
        return hi;
    return v;
}

static __inline__ float CrossFlat(Vec3 *a, Vec3 *b)
{
    return a->z * b->x - a->x * b->z;
}

static __inline__ void ChooseState(Moby *moby)
{
    int next = func_18EFC0(moby);

    func_18EBB0(moby, moby->state, next);
}

static __inline__ void Spring(float *value, float *speed, float target)
{
    float delta = *value - target;
    float push = (*speed + delta * (0.33333334f * STEP)) * 0.7165310f;
    float rest = push + delta * 0.7165310f;

    *value = rest + target;
    *speed = push - rest * (0.33333334f * STEP);
}

static __inline__ void SetPoint(Vec4 *out, Vec4 *point)
{
    out->x = point->x;
    out->y = point->y;
    out->z = point->z;
    out->w = 1.0f;
}

static __inline__ void GoToPoint(Moby *moby)
{
    Vars *vars = moby->vars;
    Data *data = moby->data;
    Vec4 target;

    SetPoint(&target, &vars->path->points[data->point]);
    func_0320E0(vars, &target, &moby->pos);
}

static __inline__ void AdvancePoint(Moby *moby, Vars *vars, Data *data)
{
    Vec4 position;

    if (data->point < 11) {
        func_01A2A0(&position);
        if (func_084708(vars->volumes[data->point], &position)) {
            data->point++;
            GoToPoint(moby);
            data->moving = 1;
        }
    }
}

void func_18E1F8(Moby *moby)
{
    Vars *vars = moby->vars;
    Data *data = moby->data;
    unsigned char start;
    float angle;

    data->updated = 1;
    if (vars->level->flags & 6) {
        func_07C670(moby, 1);
        return;
    }

    start = vars->segment;
    switch (moby->state) {
    case 1:
        func_18F550(moby);
        break;
    case 2: {
        unsigned char next = func_18EFC0(moby);

        if (next != 1 || func_07CAB8(moby, 0))
            func_18EBB0(moby, moby->state, next);
        break;
    }
    case 13:
    case 16:
    case 17:
        if (func_07CAB8(moby, 0))
            ChooseState(moby);
        break;
    case 4: {
        int next = func_18EFC0(moby);

        if (next == 1 || next == 4) {
            if (0.85f <= func_013708(moby, &vars->speed, &vars->lift, D_00223E3C))
                func_18EBB0(moby, moby->state, next);
        } else {
            func_18EBB0(moby, moby->state, next);
        }
        break;
    }
    case 5: {
        unsigned char segment = vars->segment;

        func_0321B8(vars, moby, D_00223E30, 0);
        if (segment != vars->segment) {
            vars->segment = segment;
            func_032890(vars, &moby->pos, vars->segment);
        }
        UpdateProxy(&data->node, ProxyBits(moby) | 0x10);
        ChooseState(moby);
        break;
    }
    case 6:
        func_18F5C8(moby);
        break;
    case 7: {
        int next = func_18EF60(moby);

        if (next == 1) {
            Moby *link = vars->links[data->point];

            if (!func_1908A0(link))
                ChooseState(moby);
            else if (0.97f <= func_013768(moby, &vars->speed, &vars->lift, &link->pos, D_00223E3C))
                func_18EBB0(moby, moby->state, 8);
        } else {
            func_18EBB0(moby, moby->state, next);
        }
        break;
    }
    case 8:
        if (func_18EF60(moby) != 1 || func_1908F8(vars->links[data->point]))
            func_18EBB0(moby, moby->state, 13);
        else if (func_07CAB8(moby, 0))
            func_18EBB0(moby, moby->state, 9);
        break;
    case 9: {
        Moby *link = vars->links[data->point];

        if (func_18EF60(moby) != 1) {
            func_18EBB0(moby, moby->state, 13);
        } else if (data->linked->state == 2) {
            if (func_190948(link))
                func_18EBB0(moby, moby->state, 13);
        } else if (func_190928(link)) {
            func_18DA70(data->linked, 2);
        }
        break;
    }
    case 10: {
        int next = func_18EF60(moby);

        if (next != 1)
            func_18EBB0(moby, moby->state, next);
        else if (0.97f <= func_013768(moby, &vars->speed, &vars->lift, &vars->links[data->point]->pos, D_00223E3C))
            func_18EBB0(moby, moby->state, 11);
        break;
    }
    case 11: {
        Moby *link = vars->links[data->point];

        if (func_18EF60(moby) != 1 || link->state == 2)
            func_18EBB0(moby, moby->state, 13);
        else if (func_07CAB8(moby, 0))
            func_18EBB0(moby, moby->state, 12);
        break;
    }
    case 12: {
        Moby *link = vars->links[data->point];

        if (func_18EF60(moby) != 1) {
            func_18EBB0(moby, moby->state, 13);
        } else if (data->linked->state == 2) {
            if (link->state == 2)
                func_18EBB0(moby, moby->state, 13);
            else if (func_03BD88() == 0.0f)
                func_18DA70(data->linked, 3);
        } else if (0.0f < func_03BD88()) {
            func_18DA70(data->linked, 2);
        }
        break;
    }
    case 14:
        if (0.16666667f <= func_07CA90(moby))
            func_18EBB0(moby, moby->state, 15);
        break;
    case 15:
        func_18FF78(moby);
        break;
    }

    angle = 0.0f;
    if (moby->state == 1) {
        Vec3 direction;
        float cosine;
        float low;
        float high;

        DirectionToTracked(&direction, (Vec3 *)&moby->pos);
        cosine = DotFlat(&direction, (Vec3 *)&moby->front);
        low = -1.0f;
        high = 1.0f;
        angle = acosf(*ClampRef(&cosine, &low, &high));
        if (0.0f < CrossFlat(&direction, (Vec3 *)&moby->front))
            angle = -angle;
    }
    Spring(&data->turn, &data->turnSpeed, angle);
    func_1230E8(data->head, &D_00217E98, data->turn);

    AdvancePoint(moby, vars, data);

    if (start < vars->segment) {
        unsigned char segment = vars->segment;
        Segment *row = &vars->track->segments[segment];
        float *speed = row->speed;

        if (speed && 0.0f < *speed)
            func_18F3C8(moby, segment + 1, *speed);
    } else if (vars->segment < start) {
        unsigned char segment = vars->segment;
        Segment *row = &vars->track->segments[segment];
        float *speed = row->speed;

        if (speed && 0.0f < *speed)
            func_18F3C8(moby, segment, *speed);
    }
}

}
