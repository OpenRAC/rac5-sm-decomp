/* RAC5 role
 * Symbol: func_1C15F8
 * Name: UpdateShockSoldier
 * Kind: descriptive
 * Subsystem: Enemies / Shock soldier
 * Confidence: high
 * Behavior: Runs one frame of the shock soldier from its state byte at 0x45
 *   and phase byte at 0x46. It covers the entry states, idling and wandering
 *   between random points, facing the player, building up and letting go of
 *   the electric sparks, moving to its place in the group and striking with a
 *   damage call, going home when the player leaves the volume, being thrown
 *   and landing, a suicide run that leaps along a path, and fading out after
 *   death. At the end it updates the sparks, marks its group place while it is
 *   still entering and keeps its height on the ground when the settings ask
 *   for it.
 * Evidence: The class callback table names this slot ShockSoldier02::update.
 *   func_1C2FF8 is the accepted state change of the same enemy, func_1C3430
 *   the accepted test for the player inside the attack volume, func_174F10,
 *   func_1751A8 and func_175010 the accepted steps of the group places,
 *   func_1DBE20 and func_1DC000 the accepted spark steps and func_1DC9B8 the
 *   accepted ground follower. The damage value comes from the per-level table
 *   D_0022EB00.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x1C2AF0
 */

/* LEVEL_07.REL:0x1C2AF0 */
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

struct Object;
struct Spark;

typedef struct {
    char pad_00[0x28];
    void (*update_transform)(struct Object *object);
} ObjectMethods;

typedef struct {
    char pad_00[0x10];
    ObjectMethods *methods;
    char pad_14[0x10];
    unsigned int key;
} ObjectClass;

typedef struct {
    char pad_00[8];
    float speed;
} Animation;

typedef struct {
    char pad_00[4];
    Vec4 *points;
} Path;

typedef struct {
    struct Object *object;
    char pad_04[0x14];
    unsigned char flags;
    char pad_19[3];
} Member;

typedef struct {
    Member members[12];
    char pad_150[8];
    unsigned char active;
} MemberTable;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x12];
    MemberTable *table;
} Group;

typedef struct {
    Vec2 goal;
    float turn_x;
    float turn_z;
    void *entry_volume;
    Path *path;
    char pad_18[0x14];
    Group *group;
    char pad_30[4];
    void *attack_volume;
    struct Object *spawner;
    unsigned char attacks;
    char pad_3D;
    unsigned char entering;
    char pad_3F[5];
    unsigned char follow_ground;
} Settings;

typedef struct {
    unsigned short index;
    char pad_02;
    unsigned char region;
} ItemRef;

typedef struct {
    float from;
    float to;
    float t;
} Blend;

typedef struct {
    ItemRef item;
    char pad_04[0x20];
    Vec2 home;
    char pad_2C[4];
    Vec3 velocity;
    char pad_3C[4];
    Vec2 turn;
    float speed;
    Vec3 origin;
    struct Spark *sparks[4];
    Vec3 spark_positions[4];
    float time;
    Blend ground;
    unsigned char member;
    unsigned char home_state;
    unsigned char last_state;
    unsigned char sparking;
    unsigned char updated;
    char pad_AD;
    unsigned char slot;
} State;

typedef struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    ObjectClass *type;
    char pad_44;
    unsigned char state;
    unsigned char phase;
    char pad_47;
    Animation *animation;
    char pad_4C[8];
    Settings *settings;
    State *data;
    char pad_5C[8];
    int flags;
    unsigned int color;
    char pad_6C[4];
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

typedef struct {
    float speed[3];
    float turn[3];
    float pad_18[6];
} Tuning;

typedef struct {
    char pad_00[8];
    unsigned char kills;
    char pad_09[3];
    unsigned char wave;
} Challenge;

extern "C" {
extern float D_00222540;
extern Vec3 D_0022CB78;
extern DamageTable D_0022EB00;
extern int D_0022F4F0;
extern Tuning D_0023D5D8;
extern Tuning D_0023D608;
extern float D_0023D638[4];
extern float D_0023D648[8];
extern char D_00224060[];
extern char D_0023FE30[];
extern Region D_00244FF8[];
extern Challenge D_00246830;
extern float D_003ADCC8;
extern float D_003ADCCC;

extern void *memset(void *out, int value, unsigned int size);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern float func_013708(Object *object, float *turn_x, float *turn_z, float *spring);
extern float func_013768(Object *object, float *turn_x, float *turn_z, Vec4 *target, float *spring);
extern int func_014A40(Vec4 *position, Vec3 *velocity, int mask, int reject, float height, float gravity);
extern int func_014DB8(Object *object, float height, float limit, float threshold);
extern Vec4 *func_01AA20(void);
extern int func_01AB70(int damage_kind, int amount, Vec4 *position, Vec4 *direction, Object *source, float unused, float height);
extern int func_0285F0(void);
extern int func_0301A0(Vec2 *goal, Object *object, Tuning *tuning, unsigned int flags, float amount);
extern void func_075478(Object *object, void *effect, void *settings);
extern void func_07E7F0(Object *object, int notify);
extern float func_07EC10(Object *object);
extern int func_07EC38(Object *object, int layer);
extern void func_07EE90(Object *object, unsigned int index, float blend, int start, int loop, float offset);
extern int func_07EFA8(Object *object);
extern int func_086800(const void *volume, const Vec4 *point);
extern int func_174F10(Group *group, int index);
extern void func_175010(Group *group, int index);
extern int func_1751A8(Group *group, Object *object, Settings *settings, float near_distance, float far_distance);
extern void func_177AE0(Object *spawner, unsigned int index);
extern void func_1C2FF8(Object *object, int state);
extern int func_1C3430(Object *object);
extern int func_1C3468(Object *object);
extern int func_1C37A8(Object *object);
extern int func_1C38F0(Object *object);
extern int func_1DA398(Vec3 *velocity, Object *object, float height);
extern void func_1DBE00(Object *object, Vec3 *position);
extern void func_1DBE20(Object *object, Vec3 *previous, Vec3 *origin, Vec3 *positions, Spark **sparks, int spawn);
extern void func_1DBFB8(Object *object, Spark **sparks);
extern void func_1DC000(Object *object, Spark **sparks);
extern int func_1DC060(Object *object, Spark **sparks);
extern float func_1DC8A8(void);
extern float func_1DC900(void);
extern void func_1DC9B8(Object *object, Blend *blend);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float high)
{
    return (float)rand() * 4.656612873077393e-10f * (high - low) + low;
}

static inline bool IsZero(float x)
{
    return fabsf(x) <= 9.999999747378752e-06f;
}

static inline void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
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

static inline void MoveBy(Vec4 *position, const Vec3 *direction, float amount)
{
    position->x += direction->x * amount;
    position->y += direction->y * amount;
    position->z += direction->z * amount;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Damp(Vec3 *v, float k)
{
    v->x *= k;
    v->z *= k;
}

static inline void Copy(Vec2 *out, const Vec2 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static inline void Copy(Vec2 *out, const Vec3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static inline void AddFlat(Vec2 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->z = a->z + b->z;
}

static inline void Set(Vec2 *out, float x, float z)
{
    out->x = x;
    out->z = z;
}

static inline float FlatDistanceSquared(const Vec4 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static inline float FlatDistanceSquared(const Vec2 *a, const Vec4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static inline void MarkMember(Group *group, int index)
{
    Member *member = &group->table->members[index];

    member->flags |= 4;
}

static inline void ReleaseMember(Group *group, int index)
{
    Member *member = &group->table->members[index];

    member->flags &= ~4;
}

static inline void RemoveMember(Group *group, int index)
{
    MemberTable *table = group->table;
    Member *member = &table->members[index];

    if (member->flags & 1)
        table->active--;
    memset(member, 0, sizeof(*member));
}

static inline unsigned int CountMembers(Group *group)
{
    unsigned int count = 0;

    for (unsigned int i = 0; i < 12; i++) {
        if (group->table->members[i].object)
            count++;
    }
    return count;
}

static inline void DisableItem(ItemRef *ref)
{
    if (ref->index != 0xFFFF) {
        Item *item = D_00244FF8[ref->region].items + ref->index;

        item->flags |= 8;
    }
}

static inline void EnableItem(ItemRef *ref)
{
    if (ref->index != 0xFFFF) {
        Item *item = D_00244FF8[ref->region].items + ref->index;

        item->flags &= ~8;
    }
}

static inline void UpdateTransform(Object *object)
{
    void (*update)(Object *object) = object->type->methods->update_transform;

    if (update)
        update(object);
}

static inline float GetDamage(int column)
{
    return D_0022EB00.values[D_0022F4F0 - 1][func_0285F0()][column];
}

static inline void StartAnimation(Object *object, int index, float offset)
{
    func_07EE90(object, index, 0.125f, 0, 1, offset);
    object->animation->speed = func_1DC8A8();
}

static inline void SaveHome(State *data, Object *object)
{
    data->home.x = object->position.x;
    data->home.z = object->position.z;
}

extern "C" void func_1C15F8(Object *object)
{
    State *data = object->data;
    Settings *settings = object->settings;
    Vec3 previous;

    data->updated = 1;
    func_1DBE00(object, &previous);
    data->time += (1.0f / 25);
    switch (object->state) {
    case 1:
        func_1C2FF8(object, 9);
        data->home_state = 9;
        SaveHome(data, object);
        data->member = func_1751A8(settings->group, object, settings, 0.5f, 0.75f);
        break;
    case 0:
        func_1C2FF8(object, 7);
        data->home_state = 7;
        SaveHome(data, object);
        data->member = func_1751A8(settings->group, object, settings, 0.5f, 0.75f);
        break;
    case 2:
        func_1C2FF8(object, 16);
        data->home_state = 7;
        object->flags |= 0x410;
        break;
    case 3:
        func_1C2FF8(object, 17);
        data->home_state = 7;
        break;
    case 4:
        func_1C2FF8(object, 7);
        data->home_state = 7;
        SaveHome(data, object);
        break;
    case 5:
        data->member = func_1751A8(settings->group, object, settings, 0.5f, 0.75f);
        func_1C2FF8(object, 18);
        data->home_state = 18;
        SaveHome(data, object);
        break;
    case 7:
        if (func_1C3430(object))
            func_1C2FF8(object, 10);
        break;
    case 8: {
        int found = 0;

        for (unsigned int i = 0; i < CountMembers(settings->group); i++) {
            if (settings->group->table->members[i].object->type->key == 0xAF517A7D) {
                found = 1;
                break;
            }
        }
        if (!found)
            settings->attacks = 0;
        func_1C2FF8(object, func_1C3468(object));
        break;
    }
    case 9:
        if (func_1C3430(object)) {
            func_1C2FF8(object, 10);
        } else if (object->phase == 0) {
            if (func_0301A0(&settings->goal, object, &D_0023D5D8, func_1C38F0(object), D_00222540)) {
                object->phase = 1;
                StartAnimation(object, 1, 0.0f);
            }
            UpdateTransform(object);
        } else if (object->phase == 1) {
            if (func_07EC38(object, 0)) {
                object->phase = 2;
                float longest = 6.0f;

                func_07EE90(object, 0, 0.125f, 0, 1, 0.0f);
                object->animation->speed = func_1DC8A8();
                object->timer = RandomRange(0.0f, longest);
            }
        } else if (object->phase == 2) {
            object->timer -= (1.0f / 25);
            if (object->timer <= 0.0f) {
                func_1C37A8(object);
                func_07EE90(object, 10, 0.125f, 0, 1, 0.0f);
                object->phase = 0;
            }
        }
        break;
    case 10:
        if (!func_1C3430(object)) {
            func_1C2FF8(object, 13);
        } else {
            func_013708(object, &settings->turn_x, &settings->turn_z, D_0023D608.turn);
            if (object->phase == 0) {
                object->timer -= (1.0f / 25);
                if (object->timer <= 0.0f)
                    object->phase = 1;
            } else if (func_07EC38(object, 0)) {
                func_1C2FF8(object, func_1C3468(object));
            }
        }
        break;
    case 11:
        if (object->phase == 0) {
            if (func_07EC38(object, 0)) {
                func_1DBFB8(object, data->sparks);
                object->phase = 1;
            }
        } else if (func_1DC060(object, data->sparks)) {
            func_1C2FF8(object, func_1C3468(object));
        }
        func_1DBE20(object, &previous, &data->origin, data->spark_positions, data->sparks, 0);
        break;
    case 12:
        if (!func_1C3430(object)) {
            func_175010(settings->group, data->member);
            func_1C2FF8(object, 13);
        } else if (object->phase == 0) {
            int status = func_174F10(settings->group, data->member);

            if (status == 2) {
                object->phase = 1;
            } else if (status == 3) {
                StartAnimation(object, 0, 0.0f);
                object->phase = 3;
            } else {
                func_0301A0(&settings->goal, object, &D_0023D608, func_1C38F0(object), 0.30000001192092896f);
                UpdateTransform(object);
            }
        } else if (object->phase == 1) {
            if (func_013708(object, &settings->turn_x, &settings->turn_z, D_0023D648) >= 0.9599999785423279f) {
                StartAnimation(object, 3, 0.0f);
                object->animation->speed = 1.2999999523162842f;
                object->phase = 2;
            }
        } else if (object->phase == 2) {
            func_013708(object, &settings->turn_x, &settings->turn_z, D_0023D648);
            if (func_07EC10(object) > 0.7666666507720947f && func_014DB8(object, 0.30000001192092896f, 9.0f, 0.9599999785423279f)) {
                float damage = GetDamage(1);

                func_01AB70(2, 1, &object->position, &object->forward, object, damage, 0.75f);
            }
            if (func_07EC38(object, 0)) {
                func_07EE90(object, 0, 0.125f, 0, 1, 0.0f);
                object->timer = 0.0f;
                object->phase = 4;
            }
        } else if (object->phase == 3) {
            int status = func_174F10(settings->group, data->member);

            if (status == 2) {
                object->phase = 1;
            } else if (status == 1) {
                func_07EE90(object, 9, 0.125f, 0, 1, 0.0f);
                object->phase = 0;
            }
        } else if (object->phase == 4) {
            object->timer += (1.0f / 25);
            if (object->timer >= func_1DC900()) {
                if (func_174F10(settings->group, data->member) == 2) {
                    func_07EE90(object, 3, 0.125f, 0, 1, 0.0f);
                    object->phase = 1;
                } else {
                    func_07EE90(object, 9, 0.125f, 0, 1, 0.0f);
                    object->phase = 0;
                }
            }
        }
        break;
    case 13:
        if (object->phase == 0) {
            if (func_07EC38(object, 0)) {
                object->phase = 1;
                settings->goal.x = data->home.x;
                settings->goal.z = data->home.z;
                func_07EE90(object, 9, 0.125f, 0, 1, 0.0f);
            }
        } else if (object->phase == 1) {
            if (!func_0301A0(&settings->goal, object, &D_0023D608, func_1C38F0(object), D_00222540))
                func_1C2FF8(object, data->home_state);
            UpdateTransform(object);
        }
        if (func_1C3430(object))
            func_1C2FF8(object, 12);
        break;
    case 14:
        if (func_07EC38(object, 0))
            func_1C2FF8(object, data->last_state);
        break;
    case 15:
        if (object->phase == 0) {
            object->timer += (1.0f / 25);
            if (object->timer >= 2.0f) {
                object->timer = 0.0f;
                object->phase = 1;
                StartAnimation(object, 5, object->timer);
            } else if (func_1DA398(&data->velocity, object, 1.0f)) {
                object->timer = 0.0f;
                object->phase = 1;
                StartAnimation(object, 5, object->timer);
            }
        } else if (object->phase == 1) {
            object->timer += (1.0f / 25);
            if (object->timer >= 2.0f) {
                object->timer = 0.0f;
                object->phase = 2;
                StartAnimation(object, 6, object->timer);
            } else if (func_1DA398(&data->velocity, object, 1.0f)) {
                object->phase = 2;
                func_07EE90(object, 6, 0.125f, 0, 1, 0.0f);
                object->animation->speed = func_1DC8A8();
                object->timer = 0.0f;
            }
        } else if (func_07EC38(object, 0)) {
            if (IsZero(object->timer)) {
                object->flags |= 0x40;
                func_075478(object, D_0023FE30, D_00224060);
            }
            object->timer += (0.1111111119389534f * STEP);
            if (object->timer >= 1.0f) {
                if (settings->spawner) {
                    if (data->member != 0xFF) {
                        RemoveMember(settings->group, data->member);
                        data->member = 0xFF;
                    }
                    func_177AE0(settings->spawner, data->slot);
                } else {
                    func_07E7F0(object, 1);
                }
                return;
            }
            object->color = (object->color & 0xFFFFFF) | ((int)(object->timer * 255.0f) << 24);
        }
        break;
    case 16:
        if (object->phase == 0) {
            Vec3 *velocity = &data->velocity;
            /* FAKEMATCH: Keep the horizontal multiplier in f3 so the lift uses f4. */
            register float speed __asm__("$f3");

            func_07EE90(object, 12, 0.125f, 0, 1, 0.0f);
            speed = 0.5f;
            velocity->x = object->forward.x * speed;
            velocity->z = object->forward.z * speed;
            velocity->y = 0.25f;
            Scale(velocity, 15.0f * (1.0f / 25));
            object->phase = 1;
            object->flags &= ~0x400;
        } else if (object->phase == 1) {
            Damp(&data->velocity, D_003ADCC8);
            DisableItem(&data->item);
            if (func_014A40(&object->position, &data->velocity, 0x828, 0, fabsf(data->velocity.y) + 0.10000000149011612f + (0.020000001415610313f * STEP * STEP), (0.020000001415610313f * STEP * STEP))) {
                object->phase = 3;
                StartAnimation(object, 14, 0.0f);
                break;
            }
            EnableItem(&data->item);
            if (func_07EC38(object, 0)) {
                object->phase = 2;
                func_07EE90(object, 13, 0.125f, 0, 1, 0.0f);
            }
        } else if (object->phase == 2) {
            Damp(&data->velocity, D_003ADCC8);
            DisableItem(&data->item);
            if (func_014A40(&object->position, &data->velocity, 0x38, 0, fabsf(data->velocity.y) + 0.10000000149011612f + (0.020000001415610313f * STEP * STEP), (0.020000001415610313f * STEP * STEP))) {
                object->phase = 3;
                StartAnimation(object, 14, 0.0f);
            }
            EnableItem(&data->item);
        } else if (object->phase == 3) {
            data->member = func_1751A8(settings->group, object, settings, 0.5f, 0.75f);
            SaveHome(data, object);
            if (func_1C3430(object))
                func_1C2FF8(object, func_1C3468(object));
            else
                func_1C2FF8(object, 9);
            break;
        }
        UpdateTransform(object);
        break;
    case 17:
        if (object->phase == 0) {
            Vec3 offset;

            Subtract(&offset, func_01AA20(), &object->position);
            if (Dot(&offset, &offset) <= 2.0f) {
                object->phase = 1;
            } else {
                Vec2 ahead;

                AddFlat(&ahead, &object->position, &object->forward);
                Copy(&settings->goal, &ahead);
                func_0301A0(&settings->goal, object, &D_0023D608, func_1C38F0(object), D_00222540);
                UpdateTransform(object);
                if (func_086800(settings->attack_volume, &object->position)) {
                    Path *path = settings->path;
                    float *speed = &data->speed;
                    Vec3 *direction = &data->velocity;
                    float *distance = &data->home.x;
                    float *travelled = &data->home.z;
                    Vec2 *turn = &data->turn;

                    Subtract(direction, &path->points[1], &path->points[0]);
                    Normalize(direction);
                    *distance = Sqrt(FlatDistanceSquared(&path->points[1], &object->position));
                    *travelled = 0.20000000298023224f;
                    *speed = (0.1666666716337204f * STEP);
                    Copy(turn, &D_0022CB78);
                    object->phase = 1;
                    StartAnimation(object, 4, 0.0f);
                }
            }
        } else if (object->phase == 1) {
            float *distance = &data->home.x;
            float *travelled = &data->home.z;
            float *speed = &data->speed;
            Vec3 *direction = &data->velocity;

            func_013768(object, &data->turn.x, &data->turn.z, settings->path->points, D_0023D638);
            if (func_07EFA8(object) == 4 && func_07EC38(object, 0))
                StartAnimation(object, 7, 0.0f);
            *speed += (0.1111111193895340f * STEP * STEP);
            *travelled += *speed;
            if (*travelled >= *distance) {
                *speed = *distance - (*travelled - *speed);
                object->timer = 0.0f;
                object->phase = 2;
                StartAnimation(object, 7, object->timer);
            }
            MoveBy(&object->position, direction, *speed);
        } else if (object->phase == 2) {
            func_013768(object, &data->turn.x, &data->turn.z, settings->path->points, D_0023D638);
            if (func_07EC10(object) >= 0.4333333373069763f)
                object->animation->speed = 0.0f;
            object->timer += 0.01666666753590107f;
            if (object->timer >= 0.25f) {
                func_075478(object, D_0023FE30, D_00224060);
                if (D_0022F4F0 == 7) {
                    if (D_00246830.wave > 0 && D_00246830.wave < 0x40)
                        D_00246830.kills++;
                }
                func_07E7F0(object, 1);
            }
        }
        break;
    case 18: {
        float distance;

        func_0301A0(&settings->goal, object, &D_0023D608, func_1C38F0(object), D_00222540);
        UpdateTransform(object);
        distance = FlatDistanceSquared(&settings->goal, &object->position);
        if (distance <= D_003ADCCC || FlatDistanceSquared(func_01AA20(), &object->position) * 2.0f < distance)
            func_1C2FF8(object, 12);
        break;
    }
    }

    if (object->state != 11 && object->state != 14 && data->sparking) {
        if (settings->group->state == 4)
            func_1DC000(object, data->sparks);
        else
            func_1DBE20(object, &previous, &data->origin, data->spark_positions, data->sparks, 1);
    }
    if (settings->entering) {
        if (data->member != 0xFF)
            MarkMember(settings->group, data->member);
        if (func_086800(settings->entry_volume, &object->position)) {
            settings->entering = 0;
            if (data->member != 0xFF)
                ReleaseMember(settings->group, data->member);
        }
    } else if (settings->follow_ground) {
        func_1DC9B8(object, &data->ground);
    }
}
