/* RAC5 role
 * Symbol: func_160B28
 * Name: Drone01::update
 * Kind: recovered
 * Subsystem: Actors / Drone01
 * Confidence: high
 * Behavior: Runs one frame of the state machine of a flying drone. It places
 *   the drone at the start of its path, follows the path, turns toward the
 *   target, fires two shots from its muzzles, moves on when the target is too
 *   far away, returns to its last path position when the target is lost, and
 *   plays the hit and destruction states. A frame counter that limits the
 *   attack time is advanced at the end.
 * Evidence: The class name comes from the callback table. func_162010
 *   changes the mode, func_162490 and func_1623E8 choose the next mode from
 *   the target distance, func_07C350 creates an object of the class with the
 *   id 0xBF15E7AB that func_163568 launches, and func_0EE1C8 starts the
 *   explosion effect. The meaning of the single modes is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x160B28; one complete USA placement
 */

/* LEVEL_03.REL:0x160B28 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct {
    unsigned char part[4];
} Steps;

typedef struct {
    char pad_00[4];
    Vec4 *points;
    char pad_08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Vec2 position;
    Vec2 forward;
} Home;

typedef struct Volume Volume;
typedef struct Drone Drone;
typedef struct Shot Shot;

typedef struct {
    float goal_x;
    float goal_z;
    float heading[2];
    char pad_10[0x14];
    float sink;
    char pad_28;
    unsigned char kind;
    char pad_2A[2];
    Drone *leader;
    char pad_30[4];
    Volume *trigger;
    Volume *range;
    Path *entry;
    Path *patrol;
    float radius;
    float ground;
} Setup;

typedef struct {
    char pad_00[0x24];
    char body[0x1C];
    int route;
    char pad_44[4];
    Home home;
    int point;
    char pad_5C[4];
    float clock;
    unsigned char next;
    unsigned char glow;
    unsigned char firing;
    unsigned char ticks;
    unsigned char exploded;
} State;

struct Drone {
    Matrix matrix;
    char pad_40[5];
    unsigned char mode;
    unsigned char phase;
    char pad_47[0x0D];
    Setup *setup;
    State *state;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} MobyClass;

typedef struct {
    char pad_00[0x34];
    MobyClass *classes;
    unsigned int count;
} World;

extern "C" {
extern World *D_0021F410;
extern float D_00226740;
extern const Vec4 D_00230D88;
extern float D_00238FA8[];
extern float D_00238FB4[];
extern float D_00238FD8[];
extern Steps D_00239008;

extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern float func_013728(Drone *drone, float *x, float *z, float *steer);
extern void func_013898(Drone *drone, float *x, float *z, float *target, float *steer);
extern int func_014078(Vec4 *position, float *height, int mode, float reach);
extern void func_01A0B0(float *out);
extern int func_02FF60(float amount, Setup *setup, Drone *drone, float *move, unsigned int flags);
extern int func_0307A0(Setup *setup, Drone *drone, float *move, Steps steps, int flags);
extern int func_030960(float facing, Setup *setup, Drone *drone, float *move, int animation);
extern Shot *func_07C350(MobyClass *type, unsigned int id, Matrix *matrix, int slot);
extern void func_07C468(Drone *drone, int notify);
extern float func_07C888(Drone *drone);
extern int func_07C8B0(Drone *drone, int next);
extern void func_07C938(Drone *drone, float time, unsigned int animation);
extern int func_084588(const Volume *volume, const float *point);
extern void func_0EE1C8(unsigned int event, float *position);
extern void func_124060(Vec4 *out, const Matrix *matrix, const Vec3 *in);
extern void func_162010(Drone *drone, int mode);
extern int func_1623E8(Drone *drone);
extern int func_162490(Drone *drone);
extern void func_162580(Drone *drone, Vec4 *position);
extern void func_162750(Drone *drone);
extern void func_163568(Shot *shot, Drone *owner, Drone *leader, float speed);
extern void func_1680C8(Drone *leader, int route);
extern int func_1DEA48(char *body, Drone *drone, float lift);
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static inline void Normalize(Vec4 *v)
{
    float squared = LengthSquared(v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->position.x = in->position.x;
    out->position.y = in->position.y;
    out->position.z = in->position.z;
    out->position.w = in->position.w;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void SetGoal(Setup *setup, const Vec4 *point)
{
    setup->goal_x = point->x;
    setup->goal_z = point->z;
}

static inline void SetGround(Vec4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline void SetGoalXZ(Setup *setup, float x, float z)
{
    setup->goal_x = x;
    setup->goal_z = z;
}

static inline void SetHome(Home *home, float x, float z, float forward_x, float forward_z)
{
    home->position.x = x;
    home->position.z = z;
    home->forward.x = forward_x;
    home->forward.z = forward_z;
}

static inline void CopyGround(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static inline void SubtractGround(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void Direction(Vec2 *out, const Vec4 *from, const Vec4 *to)
{
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

static inline void PlaceOnPath(Drone *drone, Setup *setup, State *state, Path *path)
{
    CopyGround(&drone->matrix.position, &path->points[0]);
    SubtractGround(&drone->matrix.forward, &path->points[1], &path->points[0]);
    Normalize(&drone->matrix.forward);
    Cross(&drone->matrix.right, &D_00230D88, &drone->matrix.forward);
    Cross(&drone->matrix.up, &drone->matrix.forward, &drone->matrix.right);
    state->point = 1;
    SetGoal(setup, &path->points[1]);
    func_014078(&drone->matrix.position, 0, 1, 0.1f);
}

static inline int RandomRange(int low, int high)
{
    int range = high - low;

    return rand() % range + low;
}

static inline MobyClass *FindClass(unsigned int id)
{
    World *world = D_0021F410;
    unsigned int i;

    for (i = 0; i < world->count; i++) {
        if (world->classes[i].id == id)
            return &world->classes[i];
    }
    return 0;
}

static inline Shot *Spawn(unsigned int id, Matrix *matrix)
{
    MobyClass *type = FindClass(id);

    if (type == 0)
        return 0;
    return func_07C350(type, id, matrix, 0xFF);
}

template <class T> static inline const T &Clamp(const T &value, const T &low, const T &high)
{
    return value < low ? low : high < value ? high : value;
}

extern "C" void func_160B28(Drone *drone, float step)
{
    Vec4 target;
    Setup *setup = drone->setup;
    State *state = drone->state;

    func_01A0B0(&target.x);
    switch (drone->mode) {
    case 0:
        func_162010(drone, 8);
        SetHome(&state->home, drone->matrix.position.x, drone->matrix.position.z, drone->matrix.forward.x, drone->matrix.forward.z);
        state->next = 8;
        return;
    case 1: {
        Path *path = setup->entry;

        if (path == 0) {
            func_07C468(drone, 1);
            return;
        }
        PlaceOnPath(drone, setup, state, path);
        func_162010(drone, 6);
        func_07C938(drone, 0.0f, 11);
        Path *entry = setup->entry;
        const Vec4 *last = &entry->points[entry->count - 1];
        const Vec4 *before = &entry->points[entry->count - 2];
        Vec2 forward;

        Direction(&forward, before, last);
        SetHome(&state->home, last->x, last->z, forward.x, forward.z);
        if (setup->patrol != 0)
            state->next = 13;
        else
            state->next = 8;
        return;
    }
    case 2: {
        Path *path = setup->patrol;

        if (path == 0) {
            func_07C468(drone, 1);
            return;
        }
        PlaceOnPath(drone, setup, state, path);
        func_162010(drone, 13);
        func_07C938(drone, 0.0f, 11);
        SetHome(&state->home, drone->matrix.position.x, drone->matrix.position.z, drone->matrix.forward.x, drone->matrix.forward.z);
        state->next = 13;
        return;
    }
    case 3:
        func_07C938(drone, 0.0f, 0);
        func_162010(drone, 17);
        drone->flags |= 0x430;
        setup->kind = 3;
        return;
    case 6:
        if (func_084588(setup->trigger, &target.x)) {
            drone->flags &= ~0x20;
            func_162010(drone, 7);
        }
        return;
    case 7:
        if (func_1623E8(drone)) {
            func_162010(drone, 9);
            break;
        }
        if (func_02FF60(D_00226740, setup, drone, D_00238FA8, 0))
            break;
        state->point++;
        if (state->point == setup->entry->count) {
            if (setup->patrol != 0)
                func_162010(drone, 13);
            else
                func_162010(drone, 8);
            break;
        }
        SetGoal(setup, &setup->entry->points[state->point]);
        func_162750(drone);
        break;
    case 8:
        if (func_1623E8(drone))
            func_162010(drone, 9);
        break;
    case 9:
        if (func_162490(drone) == 9) {
            func_162750(drone);
            if (func_0307A0(setup, drone, D_00238FD8, D_00239008, 0))
                func_162010(drone, 10);
        }
        break;
    case 10:
        if (func_162490(drone) == 10 && func_030960(0.1f, setup, drone, D_00238FD8, 0))
            func_162010(drone, 9);
        break;
    case 11:
        func_013728(drone, &setup->heading[0], &setup->heading[1], D_00238FB4);
        if (func_07C888(drone) >= 1.1f && drone->phase == 0) {
            drone->phase = 1;
            Matrix muzzle;
            Vec3 offset;

            CopyMatrix(&muzzle, &drone->matrix);
            Set(&offset, -0.388f, 0.92f, 0.49f);
            func_124060(&muzzle.position, &drone->matrix, &offset);
            func_163568(Spawn(0xBF15E7AB, &muzzle), drone, setup->leader, 10.0f);
            func_162580(drone, &muzzle.position);
            Set(&offset, 0.283f, 0.92f, 0.543f);
            func_124060(&muzzle.position, &drone->matrix, &offset);
            func_163568(Spawn(0xBF15E7AB, &muzzle), drone, setup->leader, 10.0f);
            func_162580(drone, &muzzle.position);
        }
        if (func_07C8B0(drone, 0)) {
            drone->phase = 0;
            func_162010(drone, 12);
        }
        break;
    case 12:
        func_013728(drone, &setup->heading[0], &setup->heading[1], D_00238FB4);
        drone->timer -= step;
        if (drone->timer <= 0.0f) {
            Vec3 distance;

            Subtract(&distance, &target, &drone->matrix.position);
            if (distance.x * distance.x + distance.y * distance.y + distance.z * distance.z > 20.25f) {
                state->firing = 0;
                state->ticks = 0;
                func_162010(drone, 9);
            } else {
                func_162010(drone, 11);
            }
        }
        break;
    case 13:
        if (func_1623E8(drone)) {
            func_162010(drone, 9);
            break;
        }
        if (!func_02FF60(D_00226740, setup, drone, D_00238FA8, 0)) {
            Path *path = setup->patrol;

            state->point++;
            if (state->point == path->count)
                state->point = 0;
            SetGoal(setup, &path->points[state->point]);
        }
        func_162750(drone);
        break;
    case 19:
        if (!state->exploded) {
            func_1DEA48(state->body, drone, 1.0f);
            if (func_07C888(drone) >= 0.6666667f) {
                Vec3 position;

                Set(&position, drone->matrix.position.x, drone->matrix.position.y + 2.0f, drone->matrix.position.z);
                func_0EE1C8(23, &position.x);
                state->exploded = 1;
            }
        } else {
            func_07C468(drone, 1);
        }
        break;
    case 20:
        if (func_07C8B0(drone, 0)) {
            drone->timer += step;
            if (drone->timer >= 1.0f) {
                func_07C468(drone, 1);
            } else {
                state->glow = drone->timer * -51.0f + 51.0f;
                state->glow = Clamp(state->glow + RandomRange(-15, 15), 0, 51);
            }
        }
        break;
    case 14:
        drone->timer -= step;
        if (drone->timer <= 0.0f) {
            setup->radius *= 0.6666667f;
            func_162010(drone, 15);
        }
        break;
    case 15:
        SetGoalXZ(setup, state->home.position.x, state->home.position.z);
        if (!func_02FF60(D_00226740, setup, drone, D_00238FD8, 0)) {
            Vec4 forward;

            memset(&forward, 0, sizeof(forward));
            forward.w = 1.0f;
            SetGround(&forward, state->home.forward.x, state->home.forward.z);
            func_013898(drone, &setup->heading[0], &setup->heading[1], &forward.x, D_00238FB4);
            if (forward.x * drone->matrix.forward.x + forward.z * drone->matrix.forward.z >= 0.999f) {
                func_1680C8(setup->leader, state->route);
                func_162010(drone, state->next);
                break;
            }
        }
        func_162750(drone);
        break;
    case 16:
        drone->matrix.position.y -= setup->sink;
        setup->sink += 0.00666666729f;
        if (drone->matrix.position.y <= setup->ground) {
            drone->matrix.position.y = setup->ground;
            func_162010(drone, 9);
        }
        func_162750(drone);
        break;
    case 18:
        if (!func_02FF60(D_00226740, setup, drone, D_00238FD8, 1)) {
            func_162010(drone, func_162490(drone));
            break;
        }
        func_162750(drone);
        break;
    case 21:
        if (func_07C8B0(drone, 0))
            func_162010(drone, func_162490(drone));
        break;
    case 5:
        break;
    case 4:
    case 17:
        return;
    }
    state->clock += 0.033333335f;
    if (state->ticks < 15.0002985f)
        state->ticks++;
}
