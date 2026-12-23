/* RAC5 role
 * Symbol: func_155058
 * Name: UpdateRobotTorsoState
 * Kind: descriptive
 * Subsystem: Multiplayer / Robot soldier behavior
 * Confidence: high
 * Behavior: Runs one frame of the state byte at 0x45 of a multiplayer robot
 *   actor. The states wait and look for a target, turn to it, walk to a goal,
 *   shoot, back away, hit a target within 1.5 units once, show a push for a
 *   while, and walk home and turn to the start direction. Timers, the end of
 *   the animation and the target class of func_156C48 choose the next state,
 *   which func_155FF8 enters. Afterwards the actor's link callback is run, its
 *   height is set on the ground when the ground byte is 3, and an exhaust
 *   effect is made.
 * Evidence: func_155FF8 is the state change of the same class, func_156AC8
 *   looks for a target and func_156C48 classifies the distance to it.
 *   func_013260 and func_013150 turn the actor with a damped spring,
 *   func_02DD18 and func_02EA00 step it along its path, and the hit calls the
 *   damage function of the target's class with a value from the per-level
 *   table D_001CECD0. The neighbour at 0x157510 is documented for
 *   TMRobotTorsoB; the original state names are not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x155058; one complete USA placement
 */

/* LEVEL_16.REL:0x155058 */
typedef struct Vec2 {
    float x;
    float z;
} Vec2;

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Bytes_t {
    unsigned char b0, b1, b2, b3;
} Bytes_t;

typedef struct Sound Sound;
typedef struct Actor Actor;

typedef struct Goal {
    float x;
    float z;
    float speed_x;
    float speed_z;
    void *volume;
    char pad14[8];
    float move_speed;
    float move_rate;
    float f24;
} Goal;

typedef struct Info {
    void *owner;
    Goal goal;
    char pad2C;
    unsigned char ground;
    char pad2E[6];
    float speed;
} Info;

typedef struct Class Class;

typedef struct State {
    char pad00[0x14];
    int linked;
    Vec2 home;
    Vec2 home_front;
    Vec4 push;
    Vec4 aim;
    char pad48[8];
    Actor *target;
    char pad54[0x10];
    Sound *sound;
    int cooldown;
    char pad6C[2];
    unsigned char home_state;
    unsigned char next_state;
    unsigned char fired;
} State;

struct Actor {
    char pad00[0x20];
    Vec4 front;
    Vec4 pos;
    Class *type;
    char pad44;
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    Info *info;
    State *data;
    char pad5C[0x14];
    float timer;
};

typedef struct Methods {
    char pad00[0x28];
    int (*sync)(Actor *actor);
} Methods;

struct Class {
    char pad00[0x10];
    Methods *methods;
    char pad14[0xC];
    int (*damage)(Actor *actor, int kind, int type, Vec4 *position, Vec4 *direction, Actor *source, float amount);
};

typedef struct Attack {
    char pad00[0x10];
    float damage;
    char pad14[0xC];
} Attack;

extern "C" {
extern float D_0019AD24;
extern float D_001C2820;
extern Attack D_001CECD0[];
extern int D_001D04A0;
extern float D_001D45C4[];
extern float D_001D45E8[];
extern float D_001D4618[];
extern Bytes_t D_001D4628;

extern void *memset(void *p, int value, unsigned int size);
extern float sqrtf(float x);
extern float func_013150(Actor *actor, float *vx, float *vz, float *target, float *k);
extern void func_013260(Actor *actor, float *vx, float *vz, float *target, float *k);
extern int func_013E80(Vec4 *pos, Vec3 *delta, void *checker, void *arg, float radius);
extern int func_02DD18(float amount, Goal *goal, Actor *actor, float *tuning, unsigned int flags);
extern int func_02EA00(Goal *goal, Actor *actor, float *tuning, Actor *target, Bytes_t animations, unsigned int flags);
extern int func_02EBD0(float facing, Goal *goal, Actor *actor, float *tuning, int animation);
extern float func_06FB28(Actor *actor);
extern int func_06FB50(Actor *actor, int channel);
extern int func_0F2218(Vec3 *position, float *height);
extern void func_155E30(Actor *actor);
extern void func_155FF8(Actor *actor, int state);
extern void func_1566E0(Actor *actor);
extern int func_156AC8(Actor *actor);
extern int func_156BD0(Actor *actor);
extern int func_156C48(Actor *actor);
extern void func_156D50(Actor *actor);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Sync(Actor *actor)
{
    if (actor->type->methods->sync)
        actor->type->methods->sync(actor);
}

static inline void TurnToTarget(Actor *actor, Info *info, State *data)
{
    Vec3 direction;

    Sub(&direction, (Vec3 *)&data->target->pos, (Vec3 *)&actor->pos);
    Normalize(&direction);
    func_013260(actor, &info->goal.speed_x, &info->goal.speed_z, &direction.x, D_001D45C4);
}

static inline float FlatDistanceSquared(const Vec2 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static inline void FlatDifference(Vec2 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline float DistanceSquared2(const Vec2 *a, const Vec2 *b)
{
    float x = a->x - b->x;
    float z = a->z - b->z;

    return x * x + z * z;
}

static inline void Spring(float *pos, float *vel, float target, float k0, float k1, float limit, int steps)
{
    if (steps > 0) {
        do {
            float speed = (target - *pos) * k0 - *vel * k1;

            *vel = speed;
            if (speed > limit)
                *vel = limit;
            else if (speed < -limit)
                *vel = -limit;
            steps--;
            *pos += *vel;
        } while (steps != 0);
    }
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void SetFlat(Vec2 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline void SetFlat(Vec4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline void FlatDifference(Vec3 *out, const Vec2 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
    out->y = 0.0f;
}

static inline void ScaleFlat(Vec3 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

extern "C" void func_155058(Actor *actor, float delta)
{
    State *data = actor->data;
    Info *info = actor->info;

    if (data->cooldown)
        data->cooldown--;
    switch (actor->state) {
    case 0:
        func_155FF8(actor, 10);
        func_156D50(actor);
        break;
    case 10:
        if (func_156AC8(actor))
            func_155FF8(actor, 12);
        else {
            actor->timer -= delta;
            if (actor->timer <= 0.0f)
                func_155FF8(actor, 11);
        }
        break;
    case 11:
        if (func_156AC8(actor))
            func_155FF8(actor, 12);
        else if (func_06FB50(actor, 0))
            func_155FF8(actor, 10);
        break;
    case 12:
        TurnToTarget(actor, info, data);
        if (func_06FB50(actor, 0))
            func_155FF8(actor, func_156BD0(actor));
        break;
    case 13:
        if (func_02EA00(&info->goal, actor, D_001D45E8, data->target, D_001D4628, 0)) {
            func_155FF8(actor, 14);
        } else {
            Sync(actor);
            func_155FF8(actor, func_156BD0(actor));
        }
        break;
    case 14:
        if (func_02EBD0(0.0f, &info->goal, actor, D_001D45E8, 4)) {
            func_155FF8(actor, 13);
        } else {
            Sync(actor);
            func_155FF8(actor, func_156BD0(actor));
        }
        break;
    case 15:
        TurnToTarget(actor, info, data);
        if (func_06FB50(actor, 0))
            func_155FF8(actor, 16);
        break;
    case 16:
        func_155E30(actor);
        if (func_156C48(actor) != 15)
            func_155FF8(actor, 18);
        func_013150(actor, &info->goal.speed_x, &info->goal.speed_z, &data->aim.x, D_001D45C4);
        break;
    case 18:
        if (func_06FB50(actor, 0))
            func_155FF8(actor, func_156C48(actor));
        break;
    case 17: {
        Goal *goal = &info->goal;
        int result;

        actor->timer -= delta;
        result = func_02DD18(D_001C2820, goal, actor, D_001D45E8, 0);
        if (result == 0 || actor->timer <= 0.0f || FlatDistanceSquared((Vec2 *)goal, &actor->pos) < 0.2f * 0.2f) {
            func_155FF8(actor, func_156C48(actor));
        } else if (result == 2) {
            Vec2 direction;

            FlatDifference(&direction, (Vec2 *)goal, &actor->pos);
            if (direction.x * actor->front.x + direction.z * actor->front.z > 0.99f)
                func_155FF8(actor, func_156C48(actor));
        } else {
            Sync(actor);
        }
        break;
    }
    case 19: {
        float time = func_06FB28(actor);

        if (!data->fired && time >= 0.4f && time <= 1.3333334f) {
            Vec3 offset;

            Sub(&offset, (Vec3 *)&data->target->pos, (Vec3 *)&actor->pos);
            if (LengthSquared(&offset) <= 2.25f) {
                data->target->type->damage(data->target, 2, 1, &actor->pos, &actor->front, actor, D_001CECD0[D_001D04A0 - 16].damage);
                data->fired = 1;
                actor->phase = 1;
            }
        }
        if (func_06FB50(actor, 0)) {
            if (actor->phase)
                func_155FF8(actor, 17);
            else
                func_155FF8(actor, 31);
        }
        Sync(actor);
        TurnToTarget(actor, info, data);
        break;
    }
    case 20:
        TurnToTarget(actor, info, data);
        actor->timer -= delta;
        if (actor->timer <= 0.0f)
            func_155FF8(actor, 16);
        break;
    case 21:
        func_013260(actor, &info->goal.speed_x, &info->goal.speed_z, &data->push.x, D_001D4618);
        if (func_06FB50(actor, 0))
            func_155FF8(actor, data->next_state);
        break;
    case 22:
        func_013260(actor, &info->goal.speed_x, &info->goal.speed_z, &data->push.x, D_001D4618);
        return;
    case 23:
        actor->timer -= delta;
        if (actor->timer <= 0.0f) {
            info->speed *= 0.6666667f;
            func_155FF8(actor, 24);
        }
        break;
    case 24: {
        Goal *goal = &info->goal;

        SetFlat((Vec2 *)goal, data->home.x, data->home.z);
        if (func_02DD18(D_001C2820, goal, actor, D_001D45E8, 0) == 0 || DistanceSquared2(&data->home, (Vec2 *)goal) <= 0.09f) {
            Vec4 direction;

            memset(&direction, 0, sizeof(direction));
            direction.w = 1.0f;
            SetFlat(&direction, data->home_front.x, data->home_front.z);
            func_013260(actor, &info->goal.speed_x, &info->goal.speed_z, &direction.x, D_001D45C4);
            if (direction.x * actor->front.x + direction.z * actor->front.z >= 0.999f) {
                func_155FF8(actor, data->home_state);
                break;
            }
        }
        Sync(actor);
        break;
    }
    case 31:
        if (func_06FB50(actor, 0))
            func_155FF8(actor, 32);
        break;
    case 32: {
        Goal *goal = &info->goal;
        Vec3 delta_position;
        int blocked;
        int steps;
        int two;

        if (func_156C48(actor) != 15)
            func_155FF8(actor, 18);
        func_155E30(actor);
        FlatDifference(&delta_position, (Vec2 *)goal, &actor->pos);
        ScaleFlat(&delta_position, goal->move_speed);
        {
            Vec3 direction;

            Sub(&direction, (Vec3 *)&data->target->pos, (Vec3 *)&actor->pos);
            Normalize(&direction);
            func_013260(actor, &info->goal.speed_x, &info->goal.speed_z, &direction.x, D_001D45C4);
        }
        two = 2;
        steps = (int)(D_0019AD24 * 59.998802f);
        Spring(&goal->move_speed, &goal->move_rate, D_001D45E8[6], D_001D45E8[0], D_001D45E8[1], D_001D45E8[2], *Min(&steps, &two));
        blocked = func_013E80(&actor->pos, &delta_position, goal->volume, 0, 0.2f);
        actor->timer += goal->move_speed;
        if (actor->timer >= 3.0f || blocked)
            func_155FF8(actor, 16);
        Sync(actor);
        break;
    }
    }
    if (data->linked)
        Sync(actor);
    if (info->ground == 3) {
        Vec3 point;
        float height;

        Copy(&point, (Vec3 *)&actor->pos);
        point.y += 0.2f;
        if (func_0F2218(&point, &height) != -1 && height < 0.2f) {
            info->ground = 0;
            actor->pos.y = point.y - height;
        }
    }
    func_1566E0(actor);
}
