/* RAC5 role
 * Symbol: func_1472B8
 * Name: ExplosiveBee::update
 * Kind: recovered
 * Subsystem: Weapons / Bee mine
 * Confidence: high
 * Behavior: Runs one frame of the state machine of an explosive bee. The bee
 *   grows to its full size, wanders around its glove at random points, follows
 *   a target chosen by the glove, backs away from it, turns and attacks it,
 *   deals the damage of its level, and explodes; after 1500 frames or in the
 *   last states it leaves its slot and fades out. Two trails and a glow or
 *   particles are drawn at the end.
 * Evidence: The class name comes from the callback table. func_148618 moves
 *   the bee toward its goal and returns the distance, func_148458 picks a
 *   random point in a sphere, func_170F58 frees the slot of the glove, and the
 *   damage row of D_001C10A8 goes to the hit callback of the target class. The
 *   meaning of the single states is inferred.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x1485A0
 */

/* LEVEL_17.REL:0x1485A0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct Object;

struct MobyClass {
    char pad_00[0x20];
    int (*hit)(Object *object, int kind, int damage, const Vec4 *from, const Vec3 *direction, Object *source, float force);
    unsigned int id;
};

struct Player {
    char pad_00[0xF8];
    int mods;
};

struct Target {
    int kind;
    Object *object;
    Vec3 point;
};

struct TrailStyle;

struct Trail {
    char pad_00[0x14];
    const TrailStyle *style;
    char pad_18[4];
};

struct Bee {
    Player *owner;
    Vec3 goal;
    char pad_10[0x0C];
    Target target;
    Vec3 origin;
    int slot;
    Object *glove;
    char pad_44[8];
    float fade;
    float radius;
    float timer;
    int locked;
    int level;
    float scale;
    Trail trails[2];
    char pad_9C;
    unsigned char trail_on;
    unsigned char flag_9E;
};

struct Object {
    Matrix matrix;
    MobyClass *type;
    char pad_44;
    unsigned char state;
    char pad_46[0x12];
    Bee *bee;
    char pad_5C[8];
    unsigned int flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
};

struct Damage {
    int mode;
    float amount;
    int kind;
    int damage;
};

struct Sound {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
};

struct Voice;

extern "C" {
extern Sound *D_001B0FCC;
extern const TrailStyle D_001B0FD8;
extern const TrailStyle D_001B1000;
extern const TrailStyle D_001B1028;
extern const TrailStyle D_001B1050;
extern const Vec4 D_001C01C8;
extern const Damage D_001C10A8[];
extern const float D_001C6640[];
extern const float D_001C6660[];
extern float D_001D1930;

extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern int func_014F80(Player *owner, int wanted, Object *object, int mode);
extern int func_0221E8(int mode, int field);
extern void func_066600(Player *owner, Object *object, int item, int kind, float time);
extern void func_06FF78(Object *object, int notify);
extern void func_073A28(Object *object, Vec3 *out, int follow, int drift);
extern void func_073C48(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_0D9BB8(unsigned int effect, const Vec4 *position);
extern void func_1252A0(Object *object);
extern void func_1471C8(Object *object);
extern int func_148398(Object *object);
extern void func_1483F0(Object *object);
extern void func_148458(Vec3 *out, const void *center, float radius);
extern float func_148618(Object *object, const Vec3 *goal, float step);
extern float func_148790(Object *object, const Vec3 *goal);
extern void func_1488D0(const Vec4 *start, const Vec4 *direction);
extern void func_148AC8(const Vec4 *position);
extern void func_148BF0(Object *object, const TrailStyle *style);
extern void func_148C70(Trail *trail, const Vec4 *position, const Vec4 *axis);
extern void func_148CD8(Object *object, float scale);
extern void func_161C48(Object *object, Player *owner);
extern void func_162AD0(Object *object, Player *owner);
extern unsigned int func_18A360(float value);
extern void func_170F58(Object *glove, int slot);
extern void func_170FD0(Object *glove, int slot);
}

template <class A> static inline float LengthSquared(const A *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

template <class A> static inline void Scale(A *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

template <class A> static inline void SetLength(A *v, float length)
{
    float squared = LengthSquared(v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, length / sqrtf(squared));
}

template <class A, class B, class C> static inline void Subtract(A *out, const B *a, const C *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

template <class A, class B, class C> static inline void Add(A *out, const B *a, const C *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Normalize(Vec4 *v)
{
    float squared = LengthSquared(v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void Orient(Matrix *matrix)
{
    Cross(&matrix->right, &D_001C01C8, &matrix->forward);
    matrix->right.w = 0.0f;
    Normalize(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static inline float RandomUnit()
{
    return (float)rand() * 4.6566123179658803e-10f;
}

static inline void GetPosition(const Target *target, Vec3 *out)
{
    switch (target->kind) {
    case 0:
        func_073A28(target->object, out, 0, 1);
        break;
    case 1:
        *out = target->point;
        break;
    }
}

static inline void SetTrailStyle(Object *object, Bee *bee)
{
    if (func_0221E8(6, bee->owner->mods))
        func_148BF0(object, &D_001B1000);
    else
        func_148BF0(object, &D_001B0FD8);
}

static inline void LoseTarget(Object *object)
{
    object->state = 2;
    func_1471C8(object);
}

static inline float GetAmount(const Damage *damage)
{
    switch (damage->mode) {
    case 0:
        return damage->amount;
    case 1:
    case 2:
        return D_001D1930 * damage->amount;
    default:
        return damage->amount;
    }
}

static inline int Hit(Object *object, int index, const Vec4 *from, const Vec3 *direction, Object *source)
{
    if (object->type->hit == 0)
        return -1;
    const Damage *damage = &D_001C10A8[index];

    return object->type->hit(object, damage->kind, damage->damage, from, direction, source, GetAmount(damage));
}

extern "C" void func_1472B8(Object *object)
{
    Bee *bee = object->bee;
    Player *owner;
    float distance;

    bee->flag_9E = 0;
    if (bee->scale < D_001C6660[bee->level])
        bee->scale += (0.050000004f * STEP);
    owner = bee->owner;
    object->timer += 1.0f;
    if (object->timer >= 1500.0f) {
        if (object->state != 12) {
            if (object->state != 13) {
                object->state = 12;
                if (bee->glove != 0)
                    func_170F58(bee->glove, bee->slot);
            }
        }
    }
    switch (object->state) {
    case 0:
        object->state = 1;
        break;
    case 1:
        distance = func_148618(object, &bee->goal, 0.1f);
        if (distance < bee->radius + D_001C6640[bee->level]) {
            func_148458(&bee->goal, &bee->glove->matrix.position, 0.5f);
            object->state = 2;
        }
        /* fall through */
    case 2:
        func_148458(&bee->goal, &bee->glove->matrix.position, 0.5f);
        SetTrailStyle(object, bee);
        bee->radius = (0.10000001f * STEP);
        bee->trail_on = 1;
        object->state = 3;
        break;
    case 4:
        SetTrailStyle(object, bee);
        bee->radius = (0.10000001f * STEP);
        bee->trail_on = 1;
        object->state = 5;
        break;
    case 3:
        if (bee->target.kind != -1)
            func_1483F0(object);
        distance = func_148618(object, &bee->goal, 0.5f);
        if (D_001C6640[bee->level] + (0.3f * 30.0f / 25.0f) < distance)
            bee->radius = (0.20000002f * STEP);
        else
            bee->radius = (0.10000001f * STEP);
        if (distance < D_001C6640[bee->level] + (0.10000001f * STEP)) {
            if (RandomUnit() < 0.05f)
                object->state = 4;
            else
                func_148458(&bee->goal, &bee->glove->matrix.position, 0.5f);
        }
        break;
    case 5:
        if (bee->target.kind != -1)
            func_1483F0(object);
        bee->timer += 1.0f;
        if (bee->timer > 100.0f || RandomUnit() < 0.05f) {
            bee->timer = 0.0f;
            object->state = 2;
        } else {
            object->matrix.position.y += sinf(bee->timer * 30.0f * 3.1415927f / 180.0f) * 0.03f;
        }
        break;
    case 6:
        func_148BF0(object, &D_001B1028);
        bee->radius = (0.20000002f * STEP);
        bee->trail_on = 1;
        object->state = 7;
        break;
    case 7:
        if (!func_148398(object)) {
            LoseTarget(object);
            break;
        }
        GetPosition(&bee->target, &bee->goal);
        distance = func_148618(object, &bee->goal, 0.5f);
        if (distance < bee->radius + 0.4f) {
            switch (bee->target.kind) {
            case -1:
                break;
            case 0:
                switch (bee->target.object->type->id) {
                case 0x23823240:
                    func_161C48(bee->target.object, owner);
                    break;
                case 0x804865E2:
                    func_162AD0(bee->target.object, owner);
                    break;
                }
                break;
            case 1:
                func_1252A0(bee->target.object);
                func_170FD0(bee->glove, bee->slot);
                break;
            }
            LoseTarget(object);
            func_148458(&bee->goal, &bee->glove->matrix.position, 0.5f);
        }
        break;
    case 8: {
        if (!func_148398(object)) {
            LoseTarget(object);
            break;
        }
        Vec4 from;
        Vec4 away;

        Copy(&from, &object->matrix.position);
        from.y += 0.25f;
        Subtract(&away, &from, &bee->target.object->matrix.position);
        SetLength(&away, 2.0f);
        Add(&bee->goal, &away, &object->matrix.position);
        Subtract(&object->matrix.forward, &bee->target.object->matrix.position, &object->matrix.position);
        Normalize(&object->matrix.forward);
        Orient(&object->matrix);
        func_148CD8(object, bee->scale);
        func_148BF0(object, &D_001B1050);
        bee->radius = (0.5f * STEP);
        bee->trail_on = 0;
        object->state = 9;
    }
        /* fall through */
    case 9:
        if (!func_148398(object)) {
            LoseTarget(object);
            break;
        }
        if (bee->target.object == 0)
            break;
        bee->radius -= (0.3f * (1.0f / 25.0f));
        distance = func_148790(object, &bee->goal);
        if (distance < bee->radius + D_001C6640[bee->level] || bee->radius <= 0.0f) {
            Vec3 point;

            GetPosition(&bee->target, &point);
            Subtract(&object->matrix.forward, &point, &object->matrix.position);
            Normalize(&object->matrix.forward);
            Orient(&object->matrix);
            func_148CD8(object, bee->scale);
            bee->radius = (0.7f * 30.0f / 25.0f);
            object->state = 10;
        }
        break;
    case 10:
        if (!func_148398(object)) {
            LoseTarget(object);
            break;
        }
        GetPosition(&bee->target, &bee->goal);
        distance = func_148618(object, &bee->goal, 0.5f);
        if (distance < bee->radius + D_001C6640[bee->level]) {
            object->state = 11;
            bee->trail_on = 0;
        } else {
            bee->trail_on = 1;
        }
        break;
    case 11:
        func_170F58(bee->glove, bee->slot);
        if (bee->target.kind == 0) {
            if (bee->target.object->type->hit != 0) {
                Vec4 from;
                Vec4 direction;
                int result;

                GetPosition(&bee->target, (Vec3 *)&from);
                from.w = 1.0f;
                Subtract(&direction, &bee->origin, &from);
                SetLength(&direction, 1.0f);
                result = Hit(bee->target.object, bee->level + 0x8D, &from, (const Vec3 *)&direction, object);
                func_014F80(bee->owner, 6, bee->target.object, result);
                if (func_0221E8(6, owner->mods) && result == 2)
                    func_066600(bee->owner, bee->target.object, bee->level + 0x95, 6, 100.0f);
            }
        }
        if (func_0221E8(6, owner->mods))
            func_0D9BB8(12, &object->matrix.position);
        else
            func_0D9BB8(1, &object->matrix.position);
        if (D_001B0FCC != 0)
            func_073C48(object, D_001B0FCC, 0, 0, 0, 0, 0, 1, D_001B0FCC->volume, D_001B0FCC->pitch, D_001B0FCC->near_distance, D_001B0FCC->far_distance);
        func_06FF78(object, 1);
        break;
    case 12:
        object->flags |= 0x40;
        object->color = 0xFFFFFFFF;
        bee->glove = 0;
        bee->trail_on = 0;
        func_148458(&bee->goal, &bee->goal, 0.5f);
        object->state = 13;
        break;
    case 13:
        distance = func_148618(object, &bee->goal, 0.5f);
        if (distance < bee->radius + D_001C6640[bee->level])
            func_148458(&bee->goal, &bee->goal, 0.5f);
        if (bee->fade != 0.0f) {
            bee->fade -= (17.0f * STEP);
            if (bee->fade < 0.0f)
                bee->fade = 0.0f;
            object->color = (func_18A360(bee->fade) << 24) | (object->color & 0xFFFFFF);
        } else {
            func_06FF78(object, 1);
        }
        break;
    }
    if (bee->trail_on) {
        func_148C70(&bee->trails[0], &object->matrix.position, &object->matrix.right);
        func_148C70(&bee->trails[1], &object->matrix.position, &object->matrix.up);
    }
    if (func_0221E8(6, object->bee->owner->mods)) {
        if (object->state == 10)
            func_1488D0(&object->matrix.position, &object->matrix.forward);
        else
            func_148AC8(&object->matrix.position);
    }
}
