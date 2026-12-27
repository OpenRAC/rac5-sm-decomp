/* RAC5 role
 * Symbol: func_1CCD20
 * Name: TMRobotHeadB::update
 * Kind: recovered
 * Subsystem: Enemies / Robot head
 * Confidence: high
 * Behavior: Runs one frame of the robot head enemy from its state byte at
 *   0x45. It covers the start on a rail path or at a home place, waiting for
 *   the player inside a trigger volume, the ride along the rail with a sprung
 *   speed, the launch and landing, turning toward and chasing the player, the
 *   bite with its damage call, the walk to a partner enemy and the return to
 *   the home place. An object without its path or partner is removed. States
 *   that move the object end with its transform update.
 * Evidence: The class callback table names this function as the update slot
 *   of TMRobotHeadB. func_1CDCA0 is the accepted state change of the same
 *   enemy, func_030CE8 and func_02FD78 the accepted path steps, func_0138D0
 *   the accepted sprung turn and func_1CE1D8 the accepted choice of the next
 *   attack state. The code repeats the update of TMRobotHead at
 *   LEVEL_03:0x1CEDF8. The names of single states are inferred from their
 *   calls.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x1CE1A8
 */

/* LEVEL_04.REL:0x1CE1A8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    float x;
    float z;
} Vec2;

typedef struct {
    Vec2 position;
    Vec2 direction;
} Home;

typedef struct {
    unsigned char bytes[4];
} Bytes;

struct Object;

typedef struct {
    char pad_00[0x28];
    void (*update_transform)(struct Object *object);
} ObjectMethods;

typedef struct {
    char pad_00[0x10];
    ObjectMethods *methods;
} ObjectClass;

typedef struct {
    float x;
    float y;
    float z;
    Vec2 *look;
} PathPoint;

typedef struct {
    char pad_00[4];
    PathPoint *points;
    char pad_08[0xC];
    unsigned short count;
    unsigned char kind;
} Path;

typedef struct {
    char pad_00[0x18];
    unsigned char flags;
    char pad_19[3];
} Member;

typedef struct {
    char pad_00[0x58];
    Member *members;
} Group;

typedef struct {
    Vec2 goal;
    float turn_x;
    float turn_z;
    char pad_10[0xC];
    float speed;
    float acceleration;
    char pad_24[8];
    Group *group;
    void *start_volume;
    void *range_volume;
    Path *path;
    char pad_3C[4];
    float range;
    struct Object *partner;
    unsigned char returns;
} Settings;

typedef struct {
    unsigned short index;
    char pad_02;
    unsigned char region;
} ItemRef;

typedef struct {
    ItemRef item;
    char pad_04[0x2C];
    Home home;
    struct Object *partner;
    Vec4 velocity;
    char pad_54[0xC];
    unsigned char member;
    unsigned char point;
    unsigned char started;
    unsigned char home_state;
    Vec3 turn_speed;
    char pad_70[4];
    float clock;
} State;

typedef struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    ObjectClass *type;
    char pad_44;
    unsigned char state;
    unsigned char fresh;
    char pad_47[0xD];
    Settings *settings;
    State *data;
    char pad_5C[8];
    int flags;
    char pad_68[8];
    float timer;
} Object;

typedef struct {
    char pad_00[8];
    unsigned short flags;
    char pad_0A[6];
} Item;

typedef struct {
    char pad_00[0x64];
    Item *items;
} Region;

typedef struct {
    char pad_00[0x20];
    float values[4][4][4];
} DamageTable;

extern "C" {
extern float D_002271C0;
extern Vec3 D_00231808;
extern DamageTable D_00233780;
extern int D_00234170;
extern float D_0020841C;
extern float D_00242C50[3];
extern float D_00242C5C[9];
extern float D_00242C80[3];
extern Bytes D_00242CE0;
extern Region D_00249EF8[];

extern float sqrtf(float x);
extern float func_013520(Object *object, float *turn_x, float *turn_z, float *spring);
extern void func_013690(Object *object, float *turn_x, float *turn_z, Vec4 *target, float *spring);
extern int func_013D18(Vec4 *position, Vec4 *velocity, int mask, int reject, float gravity);
extern void func_0138D0(Object *object, Vec3 *speed, Vec3 *target, float *setting, Vec4 *up);
extern int func_014170(Object *object, float height, float limit, float threshold);
extern void func_019F78(Vec4 *position);
extern int func_01A130(int damage_kind, int amount, Vec4 *position, Vec4 *direction, Object *source, float unused, float height);
extern int func_027EF8(void);
extern int func_02FD78(float amount, Vec2 *goal, Object *object, float *tuning, unsigned int flags);
extern int func_030538(Vec2 *goal, Vec4 *position, int snap);
extern int func_0305B8(Vec2 *goal, Object *object, float *tuning, Bytes shape, int flags);
extern int func_030778(float facing, Vec2 *goal, Object *object, float *tuning, int animation);
extern int func_030CE8(Vec2 *goal, Object *object, float *tuning, Path *path, unsigned char *index, Bytes shape, int flags);
extern void func_030DA0(Vec2 *goal, Object *object, Path *path, unsigned char *index);
extern void func_07FAE8(Object *object, int notify);
extern float func_07FF08(Object *object);
extern int func_07FF30(Object *object, int layer);
extern void func_07FFB8(Object *object, float offset, unsigned int index);
extern int func_0802A0(Object *object);
extern int func_087C38(const void *volume, const Vec4 *point);
extern void func_177AD0(Group *group, int index);
extern void func_1CDCA0(Object *object, int state);
extern void func_1CDFC0(Object *object);
extern int func_1CE130(Object *object);
extern int func_1CE1D8(Object *object);
extern void func_1CE300(Object *object);
extern void func_133A40(Vec4 *right, Vec4 *forward, Vec3 *direction, Vec4 *up, Vec4 *side);
extern void func_1CCBC8(Object *object);
extern int func_1D1C30(Object *partner, Object *object);
extern int func_1D1C90(Object *partner, Object *object);
extern int func_1E2DA0(Vec4 *velocity, Object *object, float height);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void TurnToward(Object *object, Settings *settings, Vec4 *direction)
{
    func_013690(object, &settings->turn_x, &settings->turn_z, direction, D_00242C5C);
}

static inline float FlatDot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline void ReleaseMember(Group *group, int index)
{
    Member *member = &group->members[index];

    member->flags &= ~4;
}

static inline void DisableItem(ItemRef *ref)
{
    if (ref->index != 0xFFFF) {
        Item *item = D_00249EF8[ref->region].items + ref->index;

        item->flags |= 8;
    }
}

static inline void EnableItem(ItemRef *ref)
{
    if (ref->index != 0xFFFF) {
        Item *item = D_00249EF8[ref->region].items + ref->index;

        item->flags &= ~8;
    }
}

static inline void SetHome(Home *home, float x, float z, float direction_x, float direction_z)
{
    home->position.x = x;
    home->position.z = z;
    home->direction.x = direction_x;
    home->direction.z = direction_z;
}

static inline void SaveHome(State *data, Object *object, int state)
{
    SetHome(&data->home, object->position.x, object->position.z, object->forward.x, object->forward.z);
    data->home_state = state;
}

static inline void Set(Vec2 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void SetFlat(Vec4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline void SubtractFlat(Vec4 *out, const PathPoint *a, const PathPoint *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void SubtractFlat(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void UpdateTransform(Object *object)
{
    void (*update)(Object *object) = object->type->methods->update_transform;

    if (update)
        update(object);
}

static inline float GetDamage(int column)
{
    return D_00233780.values[D_00234170 - 1][func_027EF8()][column];
}

static inline int *MinInt(int *a, int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float target, float *velocity, float stiffness, float damping, float limit)
{
    int maximum = 2;
    int frames = (int)(D_0020841C * 59.998802185058594f);
    int count = *MinInt(&frames, &maximum);
    int i;

    for (i = 0; i < count; i++) {
        float next = (target - *value) * stiffness - *velocity * damping;

        *velocity = next;
        if (next > limit)
            *velocity = limit;
        else if (next < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

static inline float NormalizeLength(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
    return length;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void AddScaled(Vec3 *v, const Vec3 *a, float k)
{
    v->x += a->x * k;
    v->y += a->y * k;
    v->z += a->z * k;
}

extern "C" void func_1CCD20(Object *object, float step)
{
    Settings *settings = object->settings;
    State *data = object->data;
    Vec4 player;

    func_019F78(&player);
    data->clock += (1.0f / 25.0f);
    switch (object->state) {
    case 0:
        SaveHome(data, object, 15);
        func_1CDCA0(object, 15);
        break;
    case 1:
        if (settings->path == 0) {
            func_07FAE8(object, 1);
            return;
        }
        func_030DA0(&settings->goal, object, settings->path, &data->point);
        func_1CCBC8(object);
        if (settings->start_volume)
            func_1CDCA0(object, 9);
        else
            func_1CDCA0(object, 10);
        break;
    case 2: {
        Path *path = settings->path;

        if (path == 0) {
            func_07FAE8(object, 1);
            return;
        }
        Copy((Vec3 *)&object->position, (Vec3 *)&path->points[0]);
        Subtract((Vec3 *)&object->forward, (Vec3 *)&path->points[1], (Vec3 *)&path->points[0]);
        Normalize((Vec3 *)&object->forward);
        Cross((Vec3 *)&object->right, &D_00231808, (Vec3 *)&object->forward);
        object->right.w = 0.0f;
        Normalize((Vec3 *)&object->right);
        Cross((Vec3 *)&object->up, (Vec3 *)&object->forward, (Vec3 *)&object->right);
        object->up.w = 0.0f;
        data->point = 0;
        func_1CCBC8(object);
        if (settings->start_volume)
            func_1CDCA0(object, 11);
        else
            func_1CDCA0(object, 12);
        data->started = 1;
        break;
    }
    case 3:
        if (settings->path == 0 || settings->partner == 0) {
            func_07FAE8(object, 1);
            return;
        }
        func_030DA0(&settings->goal, object, settings->path, &data->point);
        func_1CCBC8(object);
        if (settings->start_volume)
            func_1CDCA0(object, 13);
        else
            func_1CDCA0(object, 14);
        break;
    case 6:
        if (func_07FF30(object, 0))
            func_1CDCA0(object, 7);
        /* fall through */
    case 7: {
        Vec4 point;

        Copy((Vec3 *)&point, (Vec3 *)&object->position);
        point.y += 0.5f;
        point.w = 0.5f;
        DisableItem(&data->item);
        if (func_013D18(&point, &data->velocity, 0x38, 0, (0.011111112311482429f * STEP * STEP)))
            func_1CDCA0(object, 8);
        EnableItem(&data->item);
        Copy((Vec3 *)&object->position, (Vec3 *)&point);
        object->position.y -= 0.5f;
        func_030538(&settings->goal, &object->position, 0);
        UpdateTransform(object);
        break;
    }
    case 8:
        if (func_07FF30(object, 0)) {
            if (settings->group)
                ReleaseMember(settings->group, data->member);
            func_1CDFC0(object);
        }
        break;
    case 9:
    case 11:
    case 13:
        object->flags |= 0x20;
        if (func_087C38(settings->start_volume, &player)) {
            object->flags &= ~0x20;
            switch (object->state) {
            case 9:
                func_1CDCA0(object, 10);
                break;
            case 11:
                func_1CDCA0(object, 12);
                break;
            case 13:
                func_1CDCA0(object, 14);
                break;
            }
        }
        break;
    case 10:
        if (func_030CE8(&settings->goal, object, D_00242C50, settings->path, &data->point, D_00242CE0, 0x40)) {
            if (settings->group)
                ReleaseMember(settings->group, data->member);
            func_1CDFC0(object);
        }
        UpdateTransform(object);
        break;
    case 12: {
        Path *path = settings->path;
        Vec3 direction;
        float distance;

        Spring(&settings->speed, D_00242C80[6], &settings->acceleration, D_00242C80[0], D_00242C80[1], D_00242C80[2]);
        Subtract(&direction, (Vec3 *)&path->points[data->point], (Vec3 *)&object->position);
        distance = NormalizeLength(&direction);
        if (Dot(&direction, (Vec3 *)&object->forward) < 0.0f)
            distance = 0.0f;
        func_0138D0(object, &data->turn_speed, &direction, D_00242C5C, &object->up);
        AddScaled((Vec3 *)&object->position, (Vec3 *)&object->forward, settings->speed);
        if (distance <= settings->speed) {
            data->point++;
            if (data->point == path->count) {
                if (settings->group)
                    ReleaseMember(settings->group, data->member);
                func_133A40(&object->right, &object->forward, &D_00231808, &object->forward, &object->right);
                Copy((Vec3 *)&object->up, &D_00231808);
                data->started = 0;
                func_1CDFC0(object);
            }
        }
        UpdateTransform(object);
        break;
    }
    case 14:
        if (func_030CE8(&settings->goal, object, D_00242C50, settings->path, &data->point, D_00242CE0, 0x40)) {
            if (settings->group)
                ReleaseMember(settings->group, data->member);
            data->partner = settings->partner;
            func_1D1C30(data->partner, object);
            func_1CDCA0(object, 21);
        }
        UpdateTransform(object);
        break;
    case 15:
        if (func_1CE130(object))
            func_1CDCA0(object, 16);
        break;
    case 16:
        func_013520(object, &settings->turn_x, &settings->turn_z, D_00242C5C);
        if (func_07FF30(object, 0))
            func_1CDFC0(object);
        break;
    case 17:
        if (func_1CE1D8(object) == 17) {
            if (func_0305B8(&settings->goal, object, D_00242C80, D_00242CE0, 0))
                func_1CDCA0(object, 18);
            UpdateTransform(object);
        }
        break;
    case 18:
        if (func_1CE1D8(object) == 18) {
            if (func_030778(0.10000000149011612f, &settings->goal, object, D_00242C80, 0))
                func_1CDCA0(object, 17);
            UpdateTransform(object);
        }
        break;
    case 19: {
        float time = func_07FF08(object);

        if (time >= 0.5333333611488342f && time <= 0.6666666865348816f) {
            func_1CE300(object);
            if (func_014170(object, 0.75f, 2.0f, 0.10000000149011612f)) {
                float damage = GetDamage(0);

                func_01A130(2, 1, &object->position, &object->forward, object, damage, 0.5f);
            }
        }
        if (object->fresh)
            object->fresh = 0;
        if (func_07FF30(object, 0))
            func_1CDCA0(object, 20);
        break;
    }
    case 20:
        object->timer -= step;
        if (object->timer <= 0.0f) {
            Vec3 offset;

            Subtract(&offset, (Vec3 *)&player, (Vec3 *)&object->position);
            if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z > 4.0f)
                func_1CDCA0(object, 17);
            else
                func_1CDCA0(object, 19);
        }
        break;
    case 21: {
        Vec3 offset;

        func_02FD78(D_002271C0, &settings->goal, object, D_00242C80, 0);
        SubtractFlat(&offset, &data->partner->position, &object->position);
        if (offset.x * offset.x + offset.z * offset.z < 1.0f) {
            func_1D1C90(data->partner, object);
            object->flags |= 0x20000;
            func_07FAE8(object, 1);
        } else {
            UpdateTransform(object);
        }
        break;
    }
    case 22:
        if (func_07FF30(object, 0)) {
            if (func_0802A0(object) == 4)
                func_07FFB8(object, 0.0f, 5);
        }
        if (func_1E2DA0(&data->velocity, object, 0.5f))
            func_1CDCA0(object, 23);
        break;
    case 24:
        object->timer -= step;
        if (object->timer <= 0.0f) {
            if (settings->returns) {
                settings->range *= 0.6666666865348816f;
                func_1CDCA0(object, 25);
            } else {
                func_1CDCA0(object, 15);
            }
        }
        UpdateTransform(object);
        break;
    case 25:
        Set(&settings->goal, data->home.position.x, data->home.position.z);
        if (!func_02FD78(D_002271C0, &settings->goal, object, D_00242C80, 0)) {
            Vec4 direction = {0.0f, 0.0f, 0.0f, 1.0f};

            SetFlat(&direction, data->home.direction.x, data->home.direction.z);
            TurnToward(object, settings, &direction);
            if (FlatDot(&direction, &object->forward) >= 0.9990000128746033f) {
                func_177AD0(settings->group, data->member);
                func_1CDCA0(object, data->home_state);
                break;
            }
        }
        UpdateTransform(object);
        break;
    case 26:
        if (func_07FF30(object, 0))
            func_1CDCA0(object, func_1CE1D8(object));
        break;
    }
}
