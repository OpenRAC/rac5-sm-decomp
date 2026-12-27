/* RAC5 role
 * Symbol: func_1D1BA0
 * Name: TMRobotTorsoA::update
 * Kind: descriptive
 * Subsystem: Moby classes / TMRobotTorsoA
 * Confidence: high
 * Behavior: Runs one frame of the robot torso as a state machine of 33
 *   states. The first states register the collision box and place the robot at
 *   its start: on a path, on a route or on a carrier. The others follow a
 *   route, turn toward the player, shoot, strike the player at short range,
 *   return home, fall to the ground or slide forward with a sprung speed, and
 *   choose the next state when an animation or a timer ends. Most states then
 *   call the move function of the class, and all but the early exits end with
 *   the exhaust effect.
 * Evidence: The class table names this slot TMRobotTorsoA::update.
 *   func_1D3088 is the accepted state change of the same object, func_1D3F88
 *   returns the next state from the distance to the player, func_01A0B0 gives
 *   the aim point used here, func_02FE48 and func_02FF60 are the accepted walk
 *   helpers, and func_1D3A98 emits two bursts around the emitter. What each
 *   numeric state stands for is read from its calls only.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1D3120
 */

/* LEVEL_03.REL:0x1D3120 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char start;
    unsigned char walk;
    unsigned char turn;
    unsigned char run;
} Animations;

typedef struct {
    float gain;
    float damping;
    float max_step;
    char pad_0C[0xC];
    float speed;
} Tuning;

typedef struct {
    char pad_00[0xC];
    int option_0C;
    int option_10;
    int option_14;
    char pad_18[0x34 - 0x18];
} Model;

struct Object;

typedef struct {
    char pad_00[0x28];
    void (*move)(Object *object);
} Methods;

typedef struct {
    char pad_00[4];
    Model *models;
    char pad_08[8];
    Methods *methods;
    char pad_14[0x2B];
    unsigned char kind;
} Class;

typedef struct {
    unsigned short slot;
    char pad_02;
    unsigned char active_pool;
    Object *owner;
    Vec3 low;
    Vec3 high;
    unsigned char pool;
    char pad_21;
    unsigned short extra_flags;
} Bounds;

typedef struct {
    char pad_00[4];
    Vec4 *points;
    char pad_08[0xC];
    unsigned short count;
} Route;

struct TriggerVolume;

typedef struct {
    Vec2 target;
    float x_rate;
    float z_rate;
    void *checker;
    char pad_14[8];
    float speed;
    float speed_rate;
    float fall;
    char pad_28[2];
    unsigned char waiting;
    char pad_2B;
    Object *leader;
    Object *carrier;
    char pad_34[8];
    TriggerVolume *start_volume;
    TriggerVolume *volume;
    Route *path;
    Route *route;
    float radius;
    unsigned char armed;
} Walker;

typedef struct {
    Bounds bounds;
    char pad_24[8];
    float ground;
    Vec2 home;
    Vec2 home_facing;
    Vec4 facing;
    char pad_50[4];
    Vec4 aim;
    char pad_64[0x14];
    unsigned char home_state;
    unsigned char previous;
    unsigned char leader_route;
    unsigned char point;
} Robot;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *class_data;
    unsigned char model;
    unsigned char state;
    unsigned char hit;
    char pad_47[0xD];
    Walker *walker;
    Robot *robot;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
};

typedef struct {
    char pad_00[0x68];
} Pool;

typedef struct {
    float damage;
    char pad_04[0xC];
} Level;

typedef struct {
    char pad_00[0x20];
    Level levels[4][4];
} Table;

extern "C" {
extern float D_0020791C;
extern float D_00226740;
extern const Vec3 D_00230D88;
extern Table D_00232D00;
extern int D_002336F0;
extern const Tuning D_00244180;
extern const float D_0024418C;
extern const Tuning D_002441B0;
extern const Tuning D_002441E0;
extern const float D_00244210;
extern const Animations D_00244220;
extern Pool D_0024A578[];

extern void *memset(void *p, int c, unsigned int n);
extern float sqrtf(float x);
extern float func_013728(Object *o, float *x_rate, float *z_rate, const float *tuning);
extern float func_013788(Object *o, float *x_rate, float *z_rate, const Vec4 *target, const float *tuning);
extern void func_013898(Object *o, float *x_rate, float *z_rate, const Vec4 *facing, const float *tuning);
extern int func_014078(Vec4 *position, int a, int b, float range);
extern int func_0144D0(Vec4 *position, Vec3 *step, void *checker, void *arg, float height);
extern void func_01A0B0(Vec4 *out);
extern int func_01A218(float damage, float lift, int kind, int count, Vec4 *position, Vec4 *direction, Object *source);
extern int func_028170(void);
extern int func_02FE48(Walker *walker, Object *o, const Tuning *tuning, Animations animations, unsigned int flags);
extern int func_02FF60(float amount, Walker *walker, Object *o, const Tuning *tuning, unsigned int flags);
extern int func_0307A0(Walker *walker, Object *o, const Tuning *tuning, Animations animations, int flags);
extern int func_030960(float facing, Walker *walker, Object *o, const Tuning *tuning, int animation);
extern int func_030ED0(Walker *walker, Object *o, const Tuning *tuning, Route *route, unsigned char *point, Animations animations, int flags);
extern void func_030F88(Walker *walker, Object *o, Route *route, unsigned char *point);
extern void func_07C468(Object *o, int notify);
extern float func_07C888(Object *o);
extern int func_07C8B0(Object *o, int a);
extern void func_07C938(Object *o, float time, unsigned int animation);
extern int func_084588(const TriggerVolume *volume, const Vec4 *point);
extern void func_094EA0(Pool *pool, unsigned short *slot, Vec3 *low, Vec3 *high, unsigned int flags);
extern int func_168260(Object *leader, Object *o, Walker *walker, float low, float high);
extern void func_196098(Object *carrier, Object *o, void (*released)(Object *o));
extern void func_1D2E08(Object *o);
extern void func_1D3088(Object *o, int state);
extern void func_1D3A98(Object *o);
extern int func_1D3E80(Object *o);
extern int func_1D3F10(Object *o);
extern int func_1D3F88(Object *o);
extern void func_1D4068(Object *o);
extern void func_1D49C0(Object *o);

void func_1D1BA0(Object *o, float dt);
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Cross(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (length < 2.3841858e-07f)
        return;
    k = 1.0f / sqrtf(length);
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static inline unsigned int GetGridFlags(const Object *o)
{
    const Model *model = &o->class_data->models[o->model];
    unsigned int flags = (o->flags & 0x1420) | 1 | (model->option_0C ? 0x80 : 0);

    if (model->option_10)
        flags |= 0x100;
    if (model->option_14)
        flags |= 0x200;
    if (o->class_data->kind == 1)
        flags |= 0x800;
    if (((unsigned int)o->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static inline void Register(Bounds *bounds)
{
    const Object *owner = bounds->owner;
    Vec3 low;
    Vec3 high;
    unsigned int flags;
    unsigned int pool;

    Add(&low, &bounds->low, &owner->position);
    Add(&high, &bounds->high, &owner->position);
    flags = GetGridFlags(owner);
    pool = bounds->pool;
    bounds->active_pool = pool;
    func_094EA0(&D_0024A578[pool], &bounds->slot, &low, &high, flags | bounds->extra_flags);
}

static inline void SetXZ(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static inline void SetTarget(Walker *walker, const Vec4 *point)
{
    walker->target.x = point->x;
    walker->target.z = point->z;
}

static inline void SetTarget(Walker *walker, float x, float z)
{
    walker->target.x = x;
    walker->target.z = z;
}

static inline void SetXZ(Vec4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline void Orient(Object *o)
{
    Normalize(&o->forward);
    Cross(&o->right, &D_00230D88, (const Vec3 *)&o->forward);
    Cross(&o->up, (const Vec3 *)&o->forward, (const Vec3 *)&o->right);
}

static inline void StartRoute(Vec4 *position, Vec4 *forward, const Route *route)
{
    const Vec4 *points;

    SetXZ(position, route->points);
    points = route->points;
    forward->x = points[1].x - points[0].x;
    forward->z = points[1].z - points[0].z;
}

static inline void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void Sub(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Sub(Vec2 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float DistanceSquared(const Vec2 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static inline void SubXZ(Vec3 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static inline void ScaleXZ(Vec3 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static inline void Move(Object *o)
{
    if (o->class_data->methods->move != 0)
        o->class_data->methods->move(o);
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline int GetFrames(void)
{
    int frames = (int)(D_0020791C * 59.99880218505859f);
    int limit = 2;

    return *Min(&frames, &limit);
}

static inline void Approach(float *value, float *rate, float target, float gain, float damping, float limit)
{
    int count = GetFrames();
    int i;

    for (i = 0; i < count; i++) {
        *rate = (target - *value) * gain - *rate * damping;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

void func_1D1BA0(Object *o, float dt)
{
    Vec4 aim;
    Walker *walker = o->walker;
    Robot *robot = o->robot;

    func_01A0B0(&aim);
    switch (o->state) {
    case 0:
        Register(&robot->bounds);
        func_1D3088(o, 12);
        func_1D4068(o);
        break;
    case 1:
        Register(&robot->bounds);
        if (walker->path == 0) {
            func_07C468(o, 1);
            return;
        }
        func_030F88(walker, o, walker->path, &robot->point);
        func_014078(&o->position, 0, 1, 0.1f);
        func_1D4068(o);
        func_1D3088(o, 10);
        return;
    case 2: {
        Route *route;

        Register(&robot->bounds);
        route = walker->route;
        if (route == 0) {
            func_07C468(o, 1);
            return;
        }
        StartRoute(&o->position, &o->forward, route);
        Orient(o);
        robot->point = 1;
        SetTarget(walker, &route->points[1]);
        func_014078(&o->position, 0, 1, 0.1f);
        func_1D4068(o);
        func_1D3088(o, 22);
        return;
    }
    case 3:
        Register(&robot->bounds);
        func_1D4068(o);
        func_1D3088(o, 8);
        return;
    case 4:
        o->flags |= 0xC30;
        o->state = 8;
        robot->previous = 4;
        func_07C938(o, 0.0f, 21);
        return;
    case 5:
        if (walker->carrier == 0)
            func_07C468(o, 1);
        func_1D4068(o);
        o->state = 8;
        func_07C938(o, 0.0f, 21);
        func_196098(walker->carrier, o, func_1D49C0);
        o->flags |= 0xC00;
        return;
    case 6:
        func_1D4068(o);
        func_1D3088(o, 8);
        return;
    case 8:
        return;
    case 9:
        func_013788(o, &walker->x_rate, &walker->z_rate, &aim, &D_0024418C);
        if (func_07C8B0(o, 0) == 0)
            return;
        if (walker->carrier != 0) {
            func_1D3088(o, 27);
            return;
        }
        func_1D3088(o, func_1D3F10(o));
        return;
    case 10:
        if (func_084588(walker->start_volume, &aim) != 0) {
            o->flags &= ~0x20;
            func_1D3088(o, 11);
        }
        return;
    case 11: {
        if (func_1D3E80(o) != 0) {
            func_1D3088(o, 13);
            break;
        }
        if (func_030ED0(walker, o, &D_00244180, walker->path, &robot->point, D_00244220, 0x40) != 0) {
            if (walker->route != 0)
                func_1D3088(o, 22);
            else
                func_1D3088(o, 12);
        }
        Move(o);
        break;
    }
    case 12:
        if (func_1D3E80(o) != 0)
            func_1D3088(o, 13);
        break;
    case 13:
        func_013728(o, &walker->x_rate, &walker->z_rate, &D_0024418C);
        if (func_07C8B0(o, 0) != 0)
            func_1D3088(o, func_1D3F10(o));
        break;
    case 14: {
        if (func_0307A0(walker, o, &D_002441B0, D_00244220, 0) != 0) {
            func_1D3088(o, 15);
            break;
        }
        func_1D3088(o, func_1D3F10(o));
        Move(o);
        break;
    }
    case 15:
        if (func_030960(0.0f, walker, o, &D_002441B0, 4) != 0) {
            func_1D3088(o, 14);
            break;
        }
        func_1D3088(o, func_1D3F10(o));
        Move(o);
        break;
    case 16:
        func_013728(o, &walker->x_rate, &walker->z_rate, &D_0024418C);
        if (func_07C8B0(o, 0) != 0)
            func_1D3088(o, 17);
        break;
    case 17:
        func_013788(o, &walker->x_rate, &walker->z_rate, &robot->aim, &D_0024418C);
        func_1D2E08(o);
        if (func_1D3F88(o) != 16)
            func_1D3088(o, 19);
        Move(o);
        break;
    case 19:
        if (func_07C8B0(o, 0) != 0)
            func_1D3088(o, func_1D3F88(o));
        break;
    case 18: {
        int turning;
        o->timer -= dt;
        turning = func_02FE48(walker, o, &D_002441B0, D_00244220, 0);
        if (turning == 0 || o->timer <= 0.0f || DistanceSquared(&walker->target, &o->position) < 0.2f * 0.2f) {
            func_1D3088(o, func_1D3F88(o));
            break;
        }
        if (turning == 2) {
            Vec2 delta;

            Sub(&delta, &walker->target, &o->position);
            if (delta.x * o->forward.x + delta.z * o->forward.z > 0.99f)
                func_1D3088(o, func_1D3F88(o));
            break;
        }
        Move(o);
        break;
    }
    case 20: {
        float time = func_07C888(o);

        if (time >= 0.4f && time <= 1.3333334f) {
            Vec3 delta;

            Sub(&delta, &aim, &o->position);
            if (LengthSquared(&delta) <= 2.25f) {
                func_01A218(D_00232D00.levels[D_002336F0 - 1][func_028170()].damage, 0.0f, 2, 1, &o->position, &o->forward, o);
                o->hit = 1;
            }
        }
        if (func_07C8B0(o, 0) != 0) {
            if (o->hit != 0)
                func_1D3088(o, 18);
            else
                func_1D3088(o, 31);
        }
        func_013728(o, &walker->x_rate, &walker->z_rate, &D_0024418C);
        break;
    }
    case 21:
        func_013728(o, &walker->x_rate, &walker->z_rate, &D_0024418C);
        o->timer -= dt;
        if (o->timer <= 0.0f)
            func_1D3088(o, 17);
        break;
    case 22:
        if (func_1D3E80(o) != 0) {
            func_1D3088(o, 13);
            break;
        }
        if (func_02FF60(D_00226740, walker, o, &D_00244180, 0) == 0) {
            const Route *route = walker->route;

            robot->point++;
            if (robot->point == route->count)
                robot->point = 0;
            SetTarget(walker, &route->points[robot->point]);
        }
        Move(o);
        break;
    case 23:
        func_013898(o, &walker->x_rate, &walker->z_rate, &robot->facing, &D_00244210);
        if (func_07C8B0(o, 0) != 0)
            func_1D3088(o, robot->previous);
        break;
    case 24:
        func_013898(o, &walker->x_rate, &walker->z_rate, &robot->facing, &D_00244210);
        return;
    case 25:
        o->timer -= dt;
        if (o->timer <= 0.0f) {
            walker->radius *= 0.6666667f;
            func_1D3088(o, 26);
        }
        break;
    case 26: {
        int state = func_1D3F88(o);

        if (state != 25)
            func_1D3088(o, state);
        SetTarget(walker, robot->home.x, robot->home.z);
        if (func_02FF60(D_00226740, walker, o, &D_002441B0, 0) == 0) {
            Vec4 facing;
            Vec4 *target = &facing;

            Clear(target);
            facing.w = 1.0f;
            SetXZ(&facing, robot->home_facing.x, robot->home_facing.z);
            func_013898(o, &walker->x_rate, &walker->z_rate, target, &D_0024418C);
            if (facing.x * o->forward.x + facing.z * o->forward.z >= 0.999f) {
                func_1D3088(o, robot->home_state);
                break;
            }
        }
        Move(o);
        break;
    }
    case 27: {
        if (func_02FE48(walker, o, &D_002441E0, D_00244220, 1) == 0) {
            walker->waiting = 0;
            robot->leader_route = func_168260(walker->leader, o, walker, 0.5f, 1.0f);
            func_1D3088(o, func_1D3F10(o));
            break;
        }
        Move(o);
        break;
    }
    case 28:
        if (func_02FF60(D_00226740, walker, o, &D_002441B0, 1) == 0) {
            func_1D3088(o, func_1D3F10(o));
            break;
        }
        Move(o);
        break;
    case 29:
        o->position.y -= walker->fall;
        walker->fall += (0.033333335f * STEP * STEP);
        if (o->position.y <= robot->ground) {
            o->position.y = robot->ground;
            func_1D3088(o, 30);
        }
        Move(o);
        break;
    case 30:
        if (func_07C8B0(o, 0) != 0)
            func_1D3088(o, 13);
        break;
    case 31:
        if (func_07C8B0(o, 0) != 0)
            func_1D3088(o, 32);
        break;
    case 32: {
        Vec3 step;
        int blocked;

        if (func_1D3F88(o) != 16)
            func_1D3088(o, 19);
        func_1D2E08(o);
        SubXZ(&step, &walker->target, &o->position);
        ScaleXZ(&step, walker->speed);
        func_013728(o, &walker->x_rate, &walker->z_rate, &D_0024418C);
        Approach(&walker->speed, &walker->speed_rate, D_002441B0.speed, D_002441B0.gain, D_002441B0.damping, D_002441B0.max_step);
        blocked = func_0144D0(&o->position, &step, walker->checker, 0, 0.2f);
        o->timer += walker->speed;
        if (o->timer >= 3.0f || blocked != 0)
            func_1D3088(o, 17);
        Move(o);
        break;
    }
    }
    func_1D3A98(o);
}
