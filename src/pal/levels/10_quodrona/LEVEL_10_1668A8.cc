/* RAC5 role
 * Symbol: func_1668A8
 * Name: FastClone_UpdateMotion
 * Kind: descriptive
 * Subsystem: Quodrona / Boss
 * Confidence: high
 * Behavior: Runs one frame of the movement of the fast clone boss. It counts
 *   two timers down and copies one of its flags to its weapon. Then, by its
 *   state, it turns on the spot, walks along its path, walks to the point
 *   given by func_019938 or to a point 10 units before or behind it, slides
 *   forward with a falling speed, or dodges to its stored goal by at most 0.4
 *   units, and enters its new box in the collision grid. In state 12 it fades
 *   out and copies its color to the weapon.
 * Evidence: The exact function at LEVEL_10:0x165CA0 enters the states of the
 *   same object and stores the goal and the timers read here, and
 *   LEVEL_10:0x1661B0 chooses the next state. func_02FD88 is the accepted
 *   StepAlongPathByMode and func_0955E0 the accepted AddBoxToGridCell. The
 *   role of the linked object at offset 0x100 as a weapon is inferred from its
 *   shared flags and color.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x167BE0
 */

/* LEVEL_10.REL:0x167BE0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x68];
} GridSlot;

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
    float x, y, z, w;
} Vec4;

struct Moby;

typedef struct {
    float target_x;
    float target_z;
    float velocity_x;
    float velocity_z;
    char pad10[0xC];
    float speed;
} Path;

typedef struct {
    unsigned short id;
    char pad02;
    unsigned char grid;
    struct Moby *target;
    Vec3 low;
    Vec3 high;
    unsigned char nextGrid;
    char pad21;
    unsigned short bits;
    char pad24[0x58];
    Vec3 goal;
    float target_position[2];
    char pad90[0x70];
    struct Moby *weapon;
    float charge_time;
    float dodge_time;
    float moved;
} State;

typedef struct Moby {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 pos;
    char pad3C[4];
    Model *model;
    unsigned char shape;
    unsigned char mode;
    char pad46[0xE];
    Path *path;
    State *state;
    char pad5C[8];
    int flags;
    unsigned int color;
} Moby;

extern "C" {
extern float D_002167C0;
extern int D_00218318;
extern float D_00229320[];
extern float D_0022935C[];
extern float D_00229350[];
extern float D_00229380[];
extern GridSlot D_00238AF8[];

extern float sqrtf(float x);
extern float func_0134B0(Moby *moby, float *velocity_x, float *velocity_z, float *settings);
extern void func_013620(Moby *moby, float *velocity_x, float *velocity_z, float *target, float *settings);
extern void func_019938(Vec4 *out);
extern Vec3 *func_019978(void);
extern int func_02FD88(float amount, Path *path, Moby *moby, float *settings, unsigned int flags);
extern int func_030D70(Path *path, Vec4 *position, int flag);
extern void func_074618(Moby *moby, int amount);
extern void func_0955E0(GridSlot *slot, State *node, Vec3 *low, Vec3 *high, unsigned int flags);
extern void func_095BC8(GridSlot *slot, unsigned int index);
extern void func_167668(Moby *moby);
}

static __inline__ void Vec3_Copy(Vec3 *r, const Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ void Vec3_Add(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}

static __inline__ void Vec3_AddTo(Vec3 *r, const Vec3 *a)
{
    r->x += a->x;
    r->y += a->y;
    r->z += a->z;
}

static __inline__ void Vec3_Scale(Vec3 *r, float s)
{
    r->x *= s;
    r->y *= s;
    r->z *= s;
}

static __inline__ void Vec3_SetScaled(Vec3 *r, const Vec3 *a, float s)
{
    r->x = a->x * s;
    r->y = a->y * s;
    r->z = a->z * s;
}

static __inline__ void Vec3_Subtract(Vec3 *r, const Vec3 *a, const Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Vec3_Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ const float &Lesser(const float &a, const float &b)
{
    return a < b ? a : b;
}

static __inline__ float Min(float a, float b)
{
    return Lesser(a, b);
}

static __inline__ void SetTarget(Path *path, float x, float z)
{
    path->target_x = x;
    path->target_z = z;
}

static __inline__ void ReleaseGrid(GridSlot *slot, unsigned short *id)
{
    if (*id != 0xFFFF) {
        func_095BC8(slot, *id);
        *id = 0xFFFF;
    }
}

static __inline__ void UpdateGrid(State *node, Vec3 *low, Vec3 *high)
{
    Moby *target;
    Shape *shape;
    unsigned int flags;
    unsigned int alt;
    unsigned int bits;
    unsigned int allBits;
    unsigned int grid;

    target = node->target;
    Vec3_Add(low, &node->low, &target->pos);
    Vec3_Add(high, &node->high, &target->pos);
    flags = target->flags & 0x1420;
    shape = target->model->shapes + target->shape;
    alt = flags | 1;
    bits = flags | 0x81;
    if (shape->w0C == 0)
        bits = alt;
    if (shape->w10 != 0)
        bits |= 0x100;
    if (shape->w14 != 0)
        bits |= 0x200;
    if (target->model->kind == 1)
        bits |= 0x800;
    if ((((unsigned int)target->flags >> 3) & 1) != 0)
        bits |= 0x400;
    allBits = bits | node->bits;
    grid = node->nextGrid;
    ReleaseGrid(&D_00238AF8[node->grid], &node->id);
    node->grid = grid;
    func_0955E0(&D_00238AF8[grid], node, low, high, allBits);
}

static __inline__ void MoveGrid(State *node)
{
    Vec3 low;
    Vec3 high;

    UpdateGrid(node, &low, &high);
}

extern "C" void func_1668A8(Moby *moby)
{
    Path *path = moby->path;
    State *state = moby->state;

    if (state->charge_time >= 0.0f)
        state->charge_time -= 1.0f;
    if (state->dodge_time >= 0.0f)
        state->dodge_time -= 1.0f;
    if (state->weapon)
        state->weapon->flags = (state->weapon->flags & ~0x20) | ((((moby->flags >> 9) ^ 1) & 1) << 5);

    switch (moby->mode) {
    case 2:
    case 3:
    case 5:
        state->moved = func_0134B0(moby, &path->velocity_x, &path->velocity_z, D_0022935C);
        break;
    case 1:
        func_02FD88(D_002167C0, path, moby, D_00229320, 2);
        MoveGrid(state);
        break;
    case 4:
        state->moved = func_0134B0(moby, &path->velocity_x, &path->velocity_z, D_0022935C);
        func_167668(moby);
        break;
    case 7: {
        Vec4 point;

        func_019938(&point);
        func_030D70(path, &point, 0);
        SetTarget(path, point.x, point.z);
        func_02FD88(D_002167C0, path, moby, D_00229350, 0);
        MoveGrid(state);
        break;
    }
    case 6: {
        Vec3 *forward = func_019978();
        Vec4 point;
        Vec3 offset;

        func_019938(&point);
        Vec3_Subtract(&offset, &moby->pos, (Vec3 *)&point);
        if (offset.x * forward->x + offset.z * forward->z > 0.0f)
            Vec3_SetScaled(&offset, forward, 10.0f);
        else
            Vec3_SetScaled(&offset, forward, -10.0f);
        Vec3_AddTo((Vec3 *)&point, &offset);
        func_030D70(path, &point, 0);
        SetTarget(path, point.x, point.z);
        func_02FD88(D_002167C0, path, moby, D_00229350, 0);
        MoveGrid(state);
        break;
    }
    case 8:
        path->speed -= (0.022222225f * STEP * STEP);
        if (path->speed > 0.0f) {
            Vec3 step;

            Vec3_Copy(&step, &moby->forward);
            Vec3_Scale(&step, path->speed);
            Vec3_AddTo(&moby->pos, &step);
        }
        MoveGrid(state);
        break;
    case 9: {
        Vec3 step;
        float length;

        Vec3_Subtract(&step, &state->goal, &moby->pos);
        length = Vec3_Normalize(&step);
        Vec3_Scale(&step, Min(length, 0.48f));
        Vec3_AddTo(&moby->pos, &step);
        MoveGrid(state);
        break;
    }
    case 10:
        func_013620(moby, &path->velocity_x, &path->velocity_z, state->target_position, D_00229380);
        break;
    case 12:
        func_074618(moby, D_00218318);
        if (!(moby->flags & 6) && state->weapon) {
            state->weapon->flags |= 0x40;
            state->weapon->color = moby->color;
        }
        break;
    case 11:
        break;
    }
}
