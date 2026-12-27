/* RAC5 role
 * Symbol: func_1ACE88
 * Name: TMRobotHeadC::update
 * Kind: recovered
 * Subsystem: Challax / Robot head
 * Confidence: high
 * Behavior: Per-frame update of a robot head. The first modes take a place
 *   on the parent object, store the home position and direction or the end of
 *   the path, and choose the mode to begin with; one of them hangs the head
 *   upside down on its path. Later modes let it walk the path, turn over and
 *   drop, turn to the player and chase him, and attack at close range with a
 *   damage value from D_00208C80. With a target object set, the head runs to
 *   it, blends its position and direction onto the target in one animation,
 *   calls the release function of the target type and is removed. A lost head
 *   shakes and fades for 120 timer steps, then appears again at its home with
 *   a burst of particles; the final mode marks the object dead. Most modes end
 *   with the move callback of the class.
 * Evidence: The function is the update callback of the class in the actor
 *   tables. func_1AF0A8 sets each mode and its first values, func_1AF850 tests
 *   whether the player can be reached, func_1AF708 and func_1AF938 choose the
 *   next mode, func_1B00B8 finds the nearest target and D_00216498 holds the
 *   attach and release calls of the two target types. The path, seat and home
 *   helpers are those of the exact sibling LEVEL_06_184780.cc. The names of
 *   the modes are inferred.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x1AE390
 */

/* LEVEL_06.REL:0x1AE390 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    union {
        struct {
            float x, y, z, w;
        };
        float v[4];
    };
} Vec4;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    u8 c[4];
} Color;

typedef struct TriggerVolume TriggerVolume;

typedef struct {
    Vec3 position;
    int unk_0C;
} PathPoint;

typedef struct {
    char pad_00[4];
    PathPoint *points;
    char pad_08[0xC];
    u16 count;
} Path;

typedef struct {
    char pad_00[0x18];
    u8 flags;
    char pad_19[3];
} Seat;

typedef struct {
    Vec2 target;
    float turn_x;
    float turn_z;
    char pad_10[0x18];
} Move;

typedef struct {
    float speed[3];
    float turn[9];
} Tuning;

typedef struct {
    Object *parent;
    Move move;
    char pad_2C;
    u8 kind;
    char pad_2E[2];
    Object *target;
    TriggerVolume *start_volume;
    TriggerVolume *volume;
    Path *path;
    TriggerVolume *near_volume;
    char pad_44[4];
    float range;
    u8 enabled;
    u8 waits;
} Config;

typedef struct {
    char pad_00[0xC];
    u16 flags;
    char pad_0E[0xA];
    union {
        Vec4 home;
        Vec3 position;
    };
    char pad_28[0xC];
    Object *effect;
    Vec3 velocity;
    char pad_44[0x18];
    u8 bounces;
    u8 seat;
    u8 point;
    u8 next_mode;
    u8 variant;
    u8 old_mode;
} State;

typedef struct {
    char pad_00[0x28];
    void (*move)(Object *object);
} Methods;

typedef struct {
    char pad_00[0x10];
    Methods *methods;
    char pad_14[0x2E];
    u16 dead_count;
} Class;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    char pad_44;
    u8 mode;
    u8 step;
    char pad_47[0xD];
    Config *config;
    union {
        State *state;
        Seat *seats;
    };
    int alerted;
    char pad_60[4];
    int flags;
    u32 color;
    char pad_6C[4];
    float timer;
};

typedef struct {
    float height;
    char pad_04[4];
    void (*release)(Object *target);
    void (*attach)(Object *target, Object *object);
    char pad_10[0xC];
} Variant;

typedef struct {
    char pad_00[0x20];
    float values_20[1][4][4];
} Balance;

typedef struct {
    u32 value;
} Setting;

extern "C" {
extern float D_001F7E14;
extern float D_001F7E18;
extern float D_001F7E1C;
extern float D_001F7E20;
extern float D_001F7E24;
extern float D_001F7E28;
extern u32 D_001F7E2C;
extern float D_001F7E30;
extern Setting D_001F7E34;
extern float D_001FC6C0;
extern Vec4 D_00206CE8;
extern Vec4 D_00206D08;
extern Balance D_00208C80;
extern int D_00209670;
extern Tuning D_00216410;
extern Tuning D_00216440;
extern Color D_00216490;
extern Variant D_00216498[2];

extern void *memset(void *data, int value, u32 size);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern float func_013580(Object *object, float *turn_x, float *turn_z, const float *setting);
extern void func_0136F0(Object *object, float *turn_x, float *turn_z, const Vec4 *target, const float *setting);
extern int func_013D78(Vec4 *position, const Vec3 *velocity, int a2, int a3, float reach);
extern int func_013E58(Vec4 *position, const Vec3 *velocity, int a2, int a3, float height, float reach);
extern int func_013ED0(Vec4 *position, float *height, int a2, float reach);
extern int func_0141D0(Object *object, float height, float distance, float threshold);
extern void func_018B30(Vec4 *position);
extern int func_018CB0(int a, int b, const Vec4 *position, const Vec4 *direction, Object *object, float damage, float height);
extern int func_026840(void);
extern int func_02E550(float amount, Move *move, Object *object, const Tuning *tuning, u32 flags);
extern int func_02ED10(Move *move, Vec4 *position, int flag);
extern int func_02ED90(Move *move, Object *object, const Tuning *tuning, Color color, int flags);
extern int func_02F0D8(float facing, Move *move, Object *object, const Tuning *tuning, int animation);
extern int func_02F648(Move *move, Object *object, const Tuning *tuning, Path *path, u8 *index, Color color, int flags);
extern void func_02F798(Move *move, Object *object, Path *path, u8 *index);
extern void func_076268(Object *object, int notify);
extern float func_076608(Object *object, int animation);
extern float func_076688(Object *object);
extern int func_0766B0(Object *object, int mode);
extern void func_076738(Object *object, u32 animation, float time);
extern void func_076908(Object *object, u32 animation, float blend, int a, int restart, float time);
extern int func_076A20(Object *object);
extern int func_07D818(const TriggerVolume *volume, const float *point);
extern void func_0DF548(int blend, const Vec4 *start, const Vec4 *end, float size, float growth, float frames_a, float frames_b, float turn, float spin, u32 color, float alpha, int mode, int texture, float rate, int unread, int alternate, int kind, u32 tint);
extern u32 func_117620(u32 a, u32 b, float t);
extern void func_11A870(Vec4 *out, const Vec4 *in, const Vec4 *axis, float angle);
extern void func_15BBE0(Object *parent, int seat);
extern int func_15BD78(Object *parent, Object *object, Move *move, float low, float high);
extern void func_1AF0A8(Object *object, u32 mode);
extern void func_1AF708(Object *object);
extern int func_1AF850(Object *object);
extern int func_1AF938(Object *object);
extern void func_1AFA28(Object *object);
extern Object *func_1B00B8(Object *object, float *distance);
extern int func_1BA290(Vec3 *velocity, Object *object, float height);
extern u32 func_1DA1C0(float value) __attribute__((const));
void func_1ACE88(Object *object, float delta);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Set4(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline void Set3(Vec4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy3(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void SubFlat(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void SetFlat(Vec4 *v, float x, float z)
{
    v->x = x;
    v->z = z;
}

static inline void Set2(Vec2 *v, float x, float z)
{
    v->x = x;
    v->z = z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Move4(Vec4 *v, const Vec4 *a)
{
    v->x += a->x;
    v->y += a->y;
    v->z += a->z;
}

static inline void Scale(Vec4 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.3841858e-07f)) {
        float scale = 1.0f / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void CompleteBasis(Object *object)
{
    Cross(&object->right, &D_00206D08, &object->forward);
    object->right.w = 0.0f;
    Normalize(&object->right);
    Cross(&object->up, &object->forward, &object->right);
    object->up.w = 0.0f;
}

static inline void SetHome(State *state, const Object *object)
{
    Set4(&state->home, object->position.x, object->position.z, object->forward.x, object->forward.z);
}

static inline void SubToFlat(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void SetHomeToPathEnd(State *state, const Path *path, Vec2 *direction)
{
    const PathPoint *last = &path->points[path->count - 1];
    const PathPoint *before = &path->points[path->count - 2];

    SubToFlat(direction, &last->position, &before->position);
    Set4(&state->home, last->position.x, last->position.z, direction->x, direction->z);
    state->next_mode = 13;
}

static inline void MarkSeat(Object *parent, int index)
{
    Seat *seat = parent->seats;

    seat += index;
    seat->flags |= 4;
}

static inline void ClearSeat(Object *parent, int index)
{
    Seat *seat = parent->seats;

    seat += index;
    seat->flags &= ~4;
}

static inline int IsSeatUsed(Object *parent, int index)
{
    Seat *seat = parent->seats;

    seat += index;
    return seat->flags & 1;
}

static inline void RunMove(Object *object)
{
    if (object->type->methods->move) {
        object->type->methods->move(object);
    }
}

static inline float Blend(const float &a, const float &b, float t)
{
    if (t <= 0.0001f) {
        return a;
    }
    if (t >= 0.999f) {
        return b;
    }
    float square = t * t;

    return (b - a) * (square * -2.0f * t + square * 3.0f) + a;
}

static inline void BlendVector(Vec4 *out, const Vec3 *a, const Vec4 *b, float t)
{
    out->x = Blend(a->x, b->x, t);
    out->y = Blend(a->y, b->y, t);
    out->z = Blend(a->z, b->z, t);
}

static inline float Random(void)
{
    return rand() * 4.656613e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static inline void RandomDirection(Vec4 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = rand() * 9.313226e-10f - 1.0f;
    angle = rand() * 2.9258362e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static inline const float &Min(const float &a, const float &b)
{
    return a < b ? a : b;
}

static inline float GetBalance(int column)
{
    return D_00208C80.values_20[D_00209670 - 1][func_026840()][column];
}

static inline void MarkDead(Object *object)
{
    if (!(object->flags & 6)) {
        if (object->type) {
            object->type->dead_count++;
        }
    }
    object->flags = (object->flags & ~6) | 2;
}

static inline void Emit(const Vec4 *start, const Vec4 *end, float rate, float turn, float spin, float size, float growth, float frames_a, float frames_b, u32 color, u32 tint, float alpha, int mode, int texture, int unread, int alternate, int kind)
{
    func_0DF548(0, start, end, size, growth, frames_a, frames_b, turn, spin, color, alpha, mode, texture, rate, unread, alternate, kind, tint);
}

void func_1ACE88(Object *object, float delta)
{
    Config *config = object->config;
    State *state = object->state;
    Vec4 player;

    func_018B30(&player);
    if (config->target && (config->target->flags & 6)) {
        config->target = 0;
        func_1AF0A8(object, 14);
    }
    switch (object->mode) {
    case 0:
        state->seat = func_15BD78(config->parent, object, &config->move, 0.7f, 1.2f);
        SetHome(state, object);
        state->next_mode = 13;
        func_1AF0A8(object, 13);
        break;
    case 1: {
        Vec2 direction;

        if (config->path == 0) {
            func_076268(object, 1);
            break;
        }
        state->seat = func_15BD78(config->parent, object, &config->move, 0.7f, 1.2f);
        func_02F798(&config->move, object, config->path, &state->point);
        if (config->parent) {
            MarkSeat(config->parent, state->seat);
        }
        func_013ED0(&object->position, 0, 1, 0.1f);
        if (config->start_volume) {
            func_1AF0A8(object, 10);
        } else {
            func_1AF0A8(object, 12);
        }
        func_076738(object, 1, 0.0f);
        SetHomeToPathEnd(state, config->path, &direction);
        break;
    }
    case 3:
        config->kind = 3;
        func_02F798(&config->move, object, config->path, &state->point);
        func_076738(object, 1, 0.0f);
        Set3(&object->up, 0.0f, -1.0f, 0.0f);
        Cross(&object->right, &object->up, &object->forward);
        if (config->path) {
            func_1AF0A8(object, 26);
        } else {
            func_1AF0A8(object, 27);
        }
        break;
    case 4:
        SetHome(state, object);
        func_1AF0A8(object, 11);
        break;
    case 5: {
        Vec2 direction;

        if (config->path == 0) {
            func_076268(object, 1);
            break;
        }
        D_00216498[state->variant].attach(config->target, object);
        state->seat = func_15BD78(config->parent, object, &config->move, 0.7f, 1.2f);
        func_02F798(&config->move, object, config->path, &state->point);
        if (config->parent) {
            MarkSeat(config->parent, state->seat);
        }
        func_013ED0(&object->position, 0, 1, 0.1f);
        object->step = 0;
        func_076738(object, 1, 0.0f);
        SetHomeToPathEnd(state, config->path, &direction);
        func_1AF0A8(object, 31);
        break;
    }
    case 7:
        if (func_0766B0(object, 0)) {
            func_1AF0A8(object, 8);
        }
    case 8: {
        Vec4 position;

        Copy(&position, &object->position);
        position.y += 0.5f;
        position.w = 0.5f;
        state->flags |= 8;
        if (func_013D78(&position, &state->velocity, 0x38, 0, (0.016666668f * STEP * STEP))) {
            func_1AF0A8(object, 9);
        }
        state->flags &= ~8;
        Copy(&object->position, &position);
        object->position.y -= 0.5f;
        func_02ED10(&config->move, &object->position, 0);
        RunMove(object);
        break;
    }
    case 9:
        if (func_0766B0(object, 0)) {
            if (config->parent) {
                ClearSeat(config->parent, state->seat);
            }
            func_1AF708(object);
        }
        break;
    case 10:
        if (func_07D818(config->start_volume, &player.x)) {
            object->flags &= ~0x800;
            func_1AF0A8(object, 12);
        }
        break;
    case 12:
        if (config->waits && func_1AF850(object)) {
            func_1AF0A8(object, 14);
        } else {
            const Tuning *tuning = object->alerted ? &D_00216440 : &D_00216410;
            Path *path = config->path;

            if (func_02F648(&config->move, object, tuning, path, &state->point, D_00216490, 1)) {
                if (config->parent) {
                    ClearSeat(config->parent, state->seat);
                }
                func_1AF708(object);
            } else if (path->points[state->point].unk_0C) {
                func_1AF0A8(object, 30);
                break;
            }
            RunMove(object);
        }
        break;
    case 13:
        if (func_1AF850(object)) {
            func_1AF0A8(object, 14);
        }
        break;
    case 14:
        func_013580(object, &config->move.turn_x, &config->move.turn_z, D_00216410.turn);
        if (func_0766B0(object, 0)) {
            func_1AF708(object);
        }
        break;
    case 15:
        if (func_1AF938(object) == 15) {
            if (func_02ED90(&config->move, object, &D_00216440, D_00216490, 0)) {
                func_1AF0A8(object, 16);
            }
            RunMove(object);
        }
        break;
    case 16:
        if (func_1AF938(object) == 16) {
            if (func_02F0D8(0.1f, &config->move, object, &D_00216440, 0)) {
                func_1AF0A8(object, 15);
            }
            RunMove(object);
        }
        break;
    case 17: {
        float time = func_076688(object);

        if (time >= 0.53333336f && time <= 0.6666667f) {
            func_1AFA28(object);
            if (func_0141D0(object, 0.75f, 4.0f, 0.1f)) {
                float damage = GetBalance(0);

                func_018CB0(2, 1, &object->position, &object->forward, object, damage, 0.5f);
            }
            if (object->step) {
                object->step = 0;
            }
        }
        if (func_0766B0(object, 0)) {
            func_1AF0A8(object, 18);
        }
        break;
    }
    case 18:
        object->timer -= delta;
        if (object->timer <= 0.0f) {
            Vec4 offset;

            Sub(&offset, &player, &object->position);
            if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z > 4.0f) {
                func_1AF0A8(object, 15);
            } else {
                func_1AF0A8(object, 17);
            }
        }
        break;
    case 19: {
        Vec4 offset;

        func_02E550(D_001FC6C0, &config->move, object, &D_00216440, 0);
        SubFlat(&offset, &config->target->position, &object->position);
        if (offset.x * offset.x + offset.z * offset.z < 1.0f) {
            func_1AF0A8(object, 25);
            break;
        }
        RunMove(object);
        break;
    }
    case 20:
        if (func_0766B0(object, 0) && func_076A20(object) == 4) {
            func_076738(object, 5, 0.0f);
        }
        if (func_1BA290(&state->velocity, object, 0.5f)) {
            func_1AF0A8(object, 21);
        }
        break;
    case 22:
        object->timer -= delta;
        if (object->timer <= 0.0f) {
            config->range *= 0.6666667f;
            func_1AF0A8(object, 23);
        }
        RunMove(object);
        break;
    case 23:
        Set2(&config->move.target, state->home.x, state->home.y);
        if (!func_02E550(D_001FC6C0, &config->move, object, &D_00216440, 0)) {
            Vec4 direction;

            memset(&direction, 0, sizeof(direction));
            direction.w = 1.0f;
            SetFlat(&direction, state->home.z, state->home.w);

            func_0136F0(object, &config->move.turn_x, &config->move.turn_z, &direction, D_00216410.turn);
            if (direction.x * object->forward.x + direction.z * object->forward.z >= 0.999f) {
                if (IsSeatUsed(config->parent, state->seat)) {
                    func_15BBE0(config->parent, state->seat);
                }
                func_1AF0A8(object, state->next_mode);
                break;
            }
        }
        RunMove(object);
        break;
    case 25: {
        float low = config->target->position.y;
        float high = low + D_00216498[state->variant].height;
        float time = func_076688(object) / func_076608(object, 11);

        if (time < 1.0f) {
            BlendVector(&object->forward, &state->velocity, &config->target->forward, time);
            BlendVector(&object->position, &state->position, &config->target->position, time);
            object->position.y = Blend(low, high, time);
            Normalize(&object->forward);
            CompleteBasis(object);
            RunMove(object);
        } else {
            D_00216498[state->variant].release(config->target);
            object->flags |= 0x20000;
            func_076268(object, 1);
        }
        break;
    }
    case 26:
        func_1AF0A8(object, 27);
        break;
    case 27:
        if (func_02F648(&config->move, object, &D_00216410, config->path, &state->point, D_00216490, 0x40)) {
            func_1AF0A8(object, 28);
        }
        Cross(&object->right, &object->up, &object->forward);
        RunMove(object);
        break;
    case 28:
        object->timer += (1.0f / 25);
        if (object->timer < 0.75f) {
            Vec4 down;
            float time = object->timer / 0.75f;

            Set4(&down, 0.0f, -1.0f, 0.0f, 0.0f);
            func_11A870(&object->up, &down, &object->forward, time * 3.1415927f);
            Normalize(&object->up);
            Cross(&object->right, &object->up, &object->forward);
            Normalize(&object->right);
            object->position.y += state->velocity.y;
            state->velocity.y -= 0.01f;
        } else {
            state->flags |= 8;
            if (func_013E58(&object->position, &state->velocity, 0x38, 0, 0.5f, 0.01f)) {
                CompleteBasis(object);
                object->flags &= ~0x400;
                func_1AF0A8(object, 9);
                state->seat = func_15BD78(config->parent, object, &config->move, 0.7f, 1.2f);
            }
            state->flags &= ~8;
        }
        RunMove(object);
        break;
    case 29:
        object->timer += (0.008333334f * STEP);
        if (object->timer >= 1.0f) {
            object->mode = state->old_mode;
            object->color = func_117620(0xFFFFFFFF, 0xFFFF0000, state->bounces == 1 ? 0.0f : (float)(3u / (state->bounces - 1)));
            object->flags &= ~0x400;
            object->flags &= ~0x800;
            func_076268(state->effect, 1);
            state->effect = 0;
            Copy3(&object->position, &state->position);
            for (u32 i = 0; i < D_001F7E34.value; i++) {
                Vec4 start;
                Vec4 velocity;

                RandomDirection(&start);
                Move4(&start, &object->position);
                RandomDirection(&velocity);
                Emit(&start, &velocity, RandomRange(D_001F7E30, -D_001F7E30), RandomRange(D_001F7E24, -D_001F7E24), RandomRange(D_001F7E28, -D_001F7E28), RandomRange(D_001F7E14, -D_001F7E14), D_001F7E18, D_001F7E1C, D_001F7E20, D_001F7E2C, 0xFFFFFFFF, 1.0f, 1, i & 1 ? 0x28 : 0x29, 1, 1, 0);
            }
        } else {
            if (object->timer >= 0.75f) {
                Vec4 shake;

                RandomDirection(&shake);
                Scale(&shake, 0.1f);
                Add(&object->position, &shake, &state->position);
            }
            object->color = func_117620(0xFFFF0000, 0xFFFFFFFF, object->timer);
            float size = Min(object->timer * 5.0f, 1.0f);

            if (state->effect) {
                state->effect->right.x = object->right.x * size;
                state->effect->up.y = object->up.y * size;
                state->effect->forward.z = object->forward.z * size;
            }
            if ((func_1DA1C0(object->timer * 100.0f) & 0xF) == 0) {
                Vec4 start;

                RandomDirection(&start);
                Move4(&start, &object->position);
                start.y += 0.75f;
                func_0DF548(0, &start, &D_00206CE8, RandomRange(0.0f, 0.3f), (0.0003f * STEP * STEP), 75.0f, 25.0f, RandomRange(-0.02f, 0.02f) * 0.5f * (1.0f / 25) * 60.0f, 0.0f, 0xFFF8EEC7, 1.0f, 1, 0x27, 0.0f, 0, 1, 0, 0xFFFFFFFF);
            }
        }
        break;
    case 30:
        if (object->step == 0) {
            state->flags |= 8;
            if (func_076688(object) > 0.23333333f) {
                func_013E58(&object->position, &state->velocity, 0x38, 0, 0.5f, (0.016666668f * STEP * STEP));
            }
            state->flags &= ~8;
            if (func_0766B0(object, 0)) {
                func_076908(object, 14, 0.125f, 0, 1, 0.0f);
                object->step = 1;
            }
        } else if (object->step == 1) {
            state->flags |= 8;
            if (func_013E58(&object->position, &state->velocity, 0x38, 0, 0.5f, (0.016666668f * STEP * STEP))) {
                func_076908(object, 15, 0.125f, 0, 1, 0.0f);
                object->step = 2;
            }
            state->flags |= 8;
        } else if (object->step == 2) {
            if (func_0766B0(object, 0)) {
                func_076908(object, 1, 0.125f, 0, 1, 0.0f);
                if (++state->point) {
                    func_1AF708(object);
                } else {
                    object->mode = 12;
                }
            }
        }
        RunMove(object);
        break;
    case 31:
        if (object->step == 0) {
            if (func_1AF850(object)) {
                object->step = 1;
                break;
            }
        } else {
            Path *path = config->path;

            if (func_02F648(&config->move, object, &D_00216440, path, &state->point, D_00216490, 0x40)) {
                Object *target = func_1B00B8(object, 0);

                if (target) {
                    config->target = target;
                    func_1AF0A8(object, 19);
                    break;
                }
                func_1AF708(object);
            }
        }
        RunMove(object);
        break;
    case 32:
        object->flags |= 0x20008;
        MarkDead(object);
        if (state->effect) {
            func_076268(state->effect, 1);
            state->effect = 0;
        }
        break;
    case 24:
        if (func_0766B0(object, 0)) {
            func_1AF938(object);
        }
        break;
    }
}
