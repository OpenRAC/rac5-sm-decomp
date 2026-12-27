/* RAC5 role
 * Symbol: func_1CEDF8
 * Name: UpdateRobotHead
 * Kind: descriptive
 * Subsystem: Enemies / Robot head
 * Confidence: high
 * Behavior: Runs one frame of the robot head enemy from its state byte at
 *   0x45. It covers the entry along a path, the launch and landing, waiting
 *   for the player inside a trigger volume, turning toward and chasing the
 *   goal, the bite with its damage call, patrol between path points with short
 *   pauses and sparks, the walk to a partner enemy, the return to the stored
 *   home place and the removal when required data is missing. Most states end
 *   with the transform update of the object, and at the end the height is
 *   corrected to the ground when the settings ask for it.
 * Evidence: The class callback table names this slot TMRobotHead::update.
 *   func_1CFE00 is the accepted state change of the same enemy, func_1D0320
 *   the accepted range test against the player, func_030ED0, func_02FF60 and
 *   func_0307A0 the accepted path and turn steps and func_0202D8 the accepted
 *   ground probe. The damage value comes from the per-level table D_00232D00.
 *   The meaning of some states is inferred from their calls.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1D0378
 */

/* LEVEL_03.REL:0x1D0378 */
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
    void *start_volume;
    void *range_volume;
    Path *entry_path;
    Path *patrol_path;
    Group *group;
    Vec2 goal;
    float turn_x;
    float turn_z;
    char pad_24[0x1C];
    float range;
    unsigned char follow_ground;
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
    char pad_54[0x10];
    float time;
    unsigned char member;
    unsigned char point;
    signed char shots;
    unsigned char home_state;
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
    float normal[3];
    short color[2];
    Object *object;
    int kind;
} Surface;

typedef struct {
    char pad_00[0x20];
    float values[4][4][4];
} DamageTable;

extern "C" {
extern float D_00226740;
extern Vec3 D_00230D88;
extern DamageTable D_00232D00;
extern int D_002336F0;
extern float D_00243D80[3];
extern float D_00243D8C[9];
extern float D_00243DB0[3];
extern Bytes D_00243E10;
extern Region D_0024A578[];
extern float D_0024A584;

extern float sqrtf(float x);
extern float func_013728(Object *object, float *turn_x, float *turn_z, float *spring);
extern void func_013898(Object *object, float *turn_x, float *turn_z, Vec4 *target, float *spring);
extern int func_013F20(Vec4 *position, Vec4 *velocity, int mask, int reject, float gravity);
extern int func_014078(Vec4 *position, float *height, int mask, float reach);
extern int func_014378(Object *object, float height, float limit, float threshold);
extern void func_01A0B0(Vec4 *position);
extern int func_01A218(int damage_kind, int amount, Vec4 *position, Vec4 *direction, Object *source, float unused, float height);
extern int func_0202D8(float depth, float *hit, Surface *surface, Vec3 *position, int mask, int reject);
extern int func_028170(void);
extern int func_02FF60(float amount, Vec2 *goal, Object *object, float *tuning, unsigned int flags);
extern int func_030720(Vec2 *goal, Vec4 *position, int snap);
extern int func_0307A0(Vec2 *goal, Object *object, float *tuning, Bytes shape, int flags);
extern int func_030960(float facing, Vec2 *goal, Object *object, float *tuning, int animation);
extern int func_030ED0(Vec2 *goal, Object *object, float *tuning, Path *path, unsigned char *index, Bytes shape, int flags);
extern void func_030F88(Vec2 *goal, Object *object, Path *path, unsigned char *index);
extern void func_07C468(Object *object, int notify);
extern float func_07C888(Object *object);
extern int func_07C8B0(Object *object, int layer);
extern void func_07C938(Object *object, float offset, unsigned int index);
extern void func_07CB08(Object *object, unsigned int index, float blend, int start, int loop, float offset);
extern int func_07CC20(Object *object);
extern int func_084588(const void *volume, const Vec4 *point);
extern void func_1680C8(Group *group, int index);
extern void func_1CFE00(Object *object, int state);
extern void func_1D01E0(Object *object);
extern int func_1D0320(Object *object);
extern int func_1D03C8(Object *object);
extern void func_1D04B8(Object *object);
extern int func_1D4230(Object *partner, Object *object);
extern int func_1DEA48(Vec4 *velocity, Object *object, float height);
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

static inline void SetLength(Vec2 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
}

static inline void SetFlatLength(Vec4 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
}

static inline void TurnToward(Object *object, Settings *settings, Vec4 *direction)
{
    func_013898(object, &settings->turn_x, &settings->turn_z, direction, D_00243D8C);
}

static inline float FlatDot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline void MarkMember(Group *group, int index)
{
    Member *member = &group->members[index];

    member->flags |= 4;
}

static inline void ReleaseMember(Group *group, int index)
{
    Member *member = &group->members[index];

    member->flags &= ~4;
}

static inline void DisableItem(ItemRef *ref)
{
    if (ref->index != 0xFFFF) {
        Item *item = D_0024A578[ref->region].items + ref->index;

        item->flags |= 8;
    }
}

static inline void EnableItem(ItemRef *ref)
{
    if (ref->index != 0xFFFF) {
        Item *item = D_0024A578[ref->region].items + ref->index;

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

static inline void CopyValues(float *out, const float *in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static inline void SetFlat(Vec4 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline void SetGoal(Vec2 *goal, const PathPoint *point)
{
    goal->x = point->x;
    goal->z = point->z;
}

static inline void CopyFlat(Vec4 *out, const PathPoint *in)
{
    out->x = in->x;
    out->z = in->z;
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
    return D_00232D00.values[D_002336F0 - 1][func_028170()][column];
}

extern "C" void func_1CEDF8(Object *object, float step)
{
    Settings *settings = object->settings;
    State *data = object->data;
    Vec4 player;

    func_01A0B0(&player);
    data->time += (1.0f / 25.0f);
    switch (object->state) {
    case 0:
        SaveHome(data, object, 11);
        func_1CFE00(object, 11);
        break;
    case 1: {
        Path *path = settings->entry_path;
        Path *route;
        PathPoint *last;
        PathPoint *before;
        Vec2 direction;

        if (path == 0 || settings->start_volume == 0) {
            func_07C468(object, 1);
            return;
        }
        func_030F88(&settings->goal, object, path, &data->point);
        if (settings->group)
            MarkMember(settings->group, data->member);
        func_014078(&object->position, 0, 1, 0.10000000149011612f);
        func_1CFE00(object, 9);
        func_07C938(object, 0.0f, 1);
        route = settings->entry_path;
        last = &route->points[route->count - 1];
        before = &route->points[route->count - 2];
        direction.x = last->x - before->x;
        direction.z = last->z - before->z;
        SetLength(&direction, 1.0f);
        SetHome(&data->home, last->x, last->z, direction.x, direction.z);
        if (settings->patrol_path)
            data->home_state = 17;
        else
            data->home_state = 11;
        break;
    }
    case 2: {
        Path *path = settings->patrol_path;

        if (path == 0 || (path->kind != 0 && path->kind != 2)) {
            func_07C468(object, 1);
            return;
        }
        CopyFlat(&object->position, &path->points[0]);
        SubtractFlat(&object->forward, &path->points[1], &path->points[0]);
        Normalize((Vec3 *)&object->forward);
        Cross((Vec3 *)&object->right, &D_00230D88, (Vec3 *)&object->forward);
        Cross((Vec3 *)&object->up, (Vec3 *)&object->forward, (Vec3 *)&object->right);
        data->point = 1;
        SetGoal(&settings->goal, &path->points[1]);
        func_014078(&object->position, 0, 1, 0.10000000149011612f);
        func_1CFE00(object, 17);
        func_07C938(object, 0.0f, 1);
        SaveHome(data, object, 17);
        break;
    }
    case 3:
        SaveHome(data, object, 19);
        func_1CFE00(object, 19);
        break;
    case 6:
        if (func_07C8B0(object, 0))
            func_1CFE00(object, 7);
        /* fall through */
    case 7: {
        Vec4 point;

        Copy((Vec3 *)&point, (Vec3 *)&object->position);
        point.y += 0.5f;
        point.w = 0.5f;
        DisableItem(&data->item);
        if (func_013F20(&point, &data->velocity, 0x38, 0, (0.011111112311482429f * STEP * STEP)))
            func_1CFE00(object, 8);
        EnableItem(&data->item);
        Copy((Vec3 *)&object->position, (Vec3 *)&point);
        object->position.y -= 0.5f;
        func_030720(&settings->goal, &object->position, 0);
        UpdateTransform(object);
        break;
    }
    case 8:
        if (func_07C8B0(object, 0)) {
            if (settings->group)
                ReleaseMember(settings->group, data->member);
            func_1D01E0(object);
        }
        break;
    case 9:
        if (func_084588(settings->start_volume, &player)) {
            object->flags &= ~0x20;
            func_1CFE00(object, 10);
        }
        return;
    case 10:
        if (func_1D0320(object)) {
            func_1CFE00(object, 12);
        } else {
            if (func_030ED0(&settings->goal, object, D_00243D80, settings->entry_path, &data->point, D_00243E10, 0x40)) {
                if (settings->group)
                    ReleaseMember(settings->group, data->member);
                if (settings->patrol_path)
                    func_1CFE00(object, 17);
                else
                    func_1CFE00(object, 11);
            }
            UpdateTransform(object);
        }
        break;
    case 11:
        if (func_1D0320(object))
            func_1CFE00(object, 12);
        break;
    case 12:
        func_013728(object, &settings->turn_x, &settings->turn_z, D_00243D8C);
        if (func_07C8B0(object, 0))
            func_1D01E0(object);
        break;
    case 13:
        if (func_1D03C8(object) == 13) {
            if (func_0307A0(&settings->goal, object, D_00243DB0, D_00243E10, 0))
                func_1CFE00(object, 14);
            UpdateTransform(object);
        }
        break;
    case 14:
        if (func_1D03C8(object) == 13) {
            if (func_030960(0.10000000149011612f, &settings->goal, object, D_00243DB0, 0))
                func_1CFE00(object, 13);
            UpdateTransform(object);
        }
        break;
    case 15: {
        float time = func_07C888(object);

        if (time >= 0.5333333611488342f && time <= 0.6666666865348816f) {
            func_1D04B8(object);
            if (func_014378(object, 0.75f, 4.0f, 0.10000000149011612f)) {
                float damage = GetDamage(0);

                func_01A218(2, 1, &object->position, &object->forward, object, damage, 0.5f);
            }
            if (object->fresh)
                object->fresh = 0;
        }
        if (func_07C8B0(object, 0))
            func_1CFE00(object, 16);
        break;
    }
    case 16:
        object->timer -= step;
        if (object->timer <= 0.0f) {
            Vec3 offset;

            Subtract(&offset, (Vec3 *)&player, (Vec3 *)&object->position);
            if (offset.x * offset.x + offset.y * offset.y + offset.z * offset.z > 4.0f)
                func_1CFE00(object, 13);
            else
                func_1CFE00(object, 15);
        }
        break;
    case 17:
        if (func_1D0320(object)) {
            func_1CFE00(object, 12);
        } else {
            if (!func_02FF60(D_00226740, &settings->goal, object, D_00243D80, 0)) {
                Path *path = settings->patrol_path;
                Vec2 *look = path->points[data->point].look;

                if (look) {
                    Set(&settings->goal, look->x, look->z);
                    func_1CFE00(object, 18);
                    data->point++;
                    if (data->point == path->count)
                        data->point = 0;
                    break;
                }
                data->point++;
                if (data->point == path->count)
                    data->point = 0;
                SetGoal(&settings->goal, &path->points[data->point]);
            }
            UpdateTransform(object);
        }
        break;
    case 18: {
        Vec2 *goal = &settings->goal;
        Vec4 target = {0.0f, 0.0f, 0.0f, 1.0f}; /* the goal as a point: stored and never read */

        target.x = goal->x;
        target.z = goal->z;
        Vec4 direction = {0.0f, 0.0f, 0.0f, 1.0f};

        direction.x = goal->x - object->position.x;
        direction.z = goal->z - object->position.z;
        SetFlatLength(&direction, 1.0f);
        TurnToward(object, settings, &direction);
        if (FlatDot(&direction, &object->forward) >= 0.9990000128746033f)
            func_1CFE00(object, 19);
        break;
    }
    case 19:
        if (func_1D0320(object)) {
            func_1CFE00(object, 12);
        } else {
            float time = func_07C888(object);

            if ((time >= 0.5f && time <= 1.433333277702332f) || (time >= 2.5f && time <= 3.5f))
                func_1D04B8(object);
            if (func_07C8B0(object, 0)) {
                data->shots--;
                if (data->shots <= 0) {
                    if (settings->patrol_path) {
                        object->state = 17;
                        SetGoal(&settings->goal, &settings->patrol_path->points[data->point]);
                        func_07CB08(object, 1, 0.125f, 0, 1, 0.0f);
                    } else {
                        func_1CFE00(object, 20);
                    }
                }
            }
        }
        break;
    case 20:
        object->timer -= step;
        if (object->timer <= 0.0f)
            func_1CFE00(object, 19);
        break;
    case 21: {
        Vec3 offset;

        func_02FF60(D_00226740, &settings->goal, object, D_00243DB0, 0);
        SubtractFlat(&offset, &data->partner->position, &object->position);
        if (offset.x * offset.x + offset.z * offset.z < 1.0f) {
            func_1D4230(data->partner, object);
            func_07C468(object, 1);
        } else {
            UpdateTransform(object);
        }
        break;
    }
    case 22:
        if (func_07C8B0(object, 0)) {
            if (func_07CC20(object) == 4)
                func_07C938(object, 0.0f, 5);
        }
        if (func_1DEA48(&data->velocity, object, 0.5f))
            func_1CFE00(object, 23);
        break;
    case 25:
        object->timer -= step;
        if (object->timer <= 0.0f) {
            settings->range *= 0.6666666865348816f;
            func_1CFE00(object, 26);
        }
        break;
    case 26:
        Set(&settings->goal, data->home.position.x, data->home.position.z);
        if (!func_02FF60(D_00226740, &settings->goal, object, D_00243DB0, 0)) {
            Vec4 direction = {0.0f, 0.0f, 0.0f, 1.0f};

            SetFlat(&direction, data->home.direction.x, data->home.direction.z);
            TurnToward(object, settings, &direction);
            if (FlatDot(&direction, &object->forward) >= 0.9990000128746033f) {
                func_1680C8(settings->group, data->member);
                func_1CFE00(object, data->home_state);
                break;
            }
        }
        UpdateTransform(object);
        break;
    case 27:
        if (func_07C8B0(object, 0))
            func_1D03C8(object);
        break;
    }
    if (settings->follow_ground) {
        Surface surface;
        Vec3 point;
        float depth = 0.0f;

        CopyValues(&point.x, &object->position.x);
        point.y += 1.5f;
        if (func_0202D8(point.y - D_0024A584, &depth, &surface, &point, 0xA10, 0x200) & 0xFF)
            object->position.y -= depth - 1.5f;
    }
}
