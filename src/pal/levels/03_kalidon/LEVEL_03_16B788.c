/* RAC5 role
 * Symbol: func_16B788
 * Name: UpdateExplosiveBee
 * Kind: descriptive
 * Subsystem: Gadgets / Bee hive
 * Confidence: high
 * Behavior: Runs one step of a bee with a state machine of fourteen states.
 *   It grows to the size for its level, leaves the hive, wanders to random
 *   points near the hive, hovers, and when a target is linked it flies to it,
 *   circles back, dives and stings it, which applies the damage entry for the
 *   level and may start a timed effect. After 1500 steps it leaves its hive
 *   slot, wanders and fades out until it is torn down. Every step it also
 *   draws two trails and, for an upgraded weapon, a glow.
 * Evidence: The class callback table names ExplosiveBee::update. func_1CB4B8
 *   clears a slot of the hive record, func_16CAF0 and func_16CC68 move the
 *   object toward a point and return the distance, func_16C930 picks a random
 *   point in a sphere, the handler in the class record gets damage, element
 *   and hit class from D_00231C58, and func_07C468 tears the object down. What
 *   the two class hashes in state 7 stand for is not known.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x16CAD8
 */

/* LEVEL_03.REL:0x16CAD8 */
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

typedef struct Actor Actor;

typedef struct {
    char pad00[0x20];
    int (*damage)(Actor *actor, float damage, int element, int hit_class, const Vec4 *point, const Vec4 *direction, Actor *source);
    unsigned int hash;
} Class;

typedef struct {
    char pad00[0xF8];
    int weapons;
} Player;

typedef struct {
    int kind;
    Actor *object;
    Vec3 point;
} Target;

typedef struct {
    char pad00[0x1C];
} Trail;

typedef struct {
    Player *owner;
    Vec3 goal;
    char pad10[0xC];
    Target target;
    Vec3 origin;
    int slot;
    Actor *hive;
    char pad44[8];
    float alpha;
    float speed;
    float hover;
    int busy;
    int level;
    float scale;
    Trail first;
    Trail second;
    char pad9C;
    unsigned char trails;
    unsigned char stung;
} State;

struct Actor {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    char pad44;
    unsigned char state;
    char pad46[0x12];
    State *data;
    char pad5C[8];
    unsigned int flags;
    unsigned int tint;
    char pad6C[4];
    float age;
};

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    char pad00[0x28];
} TrailStyle;

extern Sound *D_0021FE74;
extern TrailStyle D_0021FE80;
extern TrailStyle D_0021FEA8;
extern TrailStyle D_0021FED0;
extern TrailStyle D_0021FEF8;
extern Vec3 D_00230D88;
extern DamageInfo D_00231C58[];
extern float D_00239DB0[8];
extern float D_00239DD0[8];

extern int rand(void);
extern float sinf(float x);
extern float sqrtf(float x);
extern int func_015D70(Player *owner, int wanted, Actor *object, int mode);
extern int func_024D70(int kind, int weapons);
extern void func_074CF8(Player *owner, Actor *object, int index, int kind, float duration);
extern void func_07C468(Actor *actor, int notify);
extern void func_080590(Actor *actor, Vec4 *out, int follow, int drift);
extern void func_0807B0(Actor *actor, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_0EE1C8(unsigned int index, Vec4 *position);
extern void func_1541E8(Actor *key);
extern void func_16B698(Actor *actor);
extern int func_16C870(Actor *actor);
extern void func_16C8C8(Actor *actor);
extern void func_16C930(Vec3 *out, Vec3 *center, float radius);
extern float func_16CAF0(Actor *actor, Vec3 *goal, float step);
extern float func_16CC68(Actor *actor, Vec3 *goal);
extern void func_16CDA8(const Vec4 *start, const Vec4 *direction);
extern void func_16CFA0(Vec4 *position);
extern void func_16D0C8(Actor *actor, TrailStyle *style);
extern void func_16D148(Trail *trail, Vec4 *position, Vec4 *axis);
extern void func_16D1B0(Actor *actor, float scale);
extern void func_1AF0C0(Actor *actor, Player *owner);
extern void func_1AFF28(Actor *actor, Player *owner);
extern void func_1CB4B8(Actor *hive, int slot);
extern void func_1CB530(Actor *hive, int slot);
extern unsigned int func_203908(float value);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random(void)
{
    return rand() * 4.6566123179658803e-10f;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Sub(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Cross(Vec4 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = length / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static __inline__ void Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f)
        return;
    Scale(v, v, 1.0f / Sqrt(square));
}

static __inline__ void GetTarget(const Target *target, Vec3 *out)
{
    switch (target->kind) {
    case 0:
        func_080590(target->object, (Vec4 *)out, 0, 1);
        break;
    case 1:
        *out = target->point;
        break;
    }
}

static __inline__ int IsUpgraded(const State *data)
{
    return func_024D70(6, data->owner->weapons);
}

static __inline__ void ResetTrails(Actor *actor, State *data)
{
    if (IsUpgraded(data))
        func_16D0C8(actor, &D_0021FEA8);
    else
        func_16D0C8(actor, &D_0021FE80);
}

static __inline__ void LookAt(Actor *actor, const Vec3 *point)
{
    Sub(&actor->forward, point, (Vec3 *)&actor->position);
    Normalize(&actor->forward);
    Cross(&actor->right, &D_00230D88, (Vec3 *)&actor->forward);
    actor->right.w = 0.0f;
    Normalize(&actor->right);
    Cross(&actor->up, (Vec3 *)&actor->forward, (Vec3 *)&actor->right);
    actor->up.w = 0.0f;
}

static __inline__ int CanHit(const Target *target)
{
    return target->object->type->damage != 0;
}

static __inline__ float DamageOf(const DamageInfo *info)
{
    switch (info->kind) {
    case 0:
    case 1:
        return info->damage;
    case 2:
        return info->damage * 0.5f;
    default:
        return info->damage;
    }
}

static __inline__ int Damage(Actor *target, int index, const Vec4 *point, const Vec4 *direction, Actor *source)
{
    const DamageInfo *info;

    if (target->type->damage == 0)
        return -1;
    info = &D_00231C58[index];
    return target->type->damage(target, DamageOf(info), info->element, info->hit_class, point, direction, source);
}

void func_16B788(Actor *actor)
{
    State *data = actor->data;
    Player *owner;
    Vec4 point;
    Vec4 offset;
    float distance;
    float limit;

    limit = D_00239DD0[data->level];
    data->stung = 0;
    if (data->scale < limit)
        data->scale += (0.05000000447034836f * STEP);
    owner = data->owner;
    actor->age += 1.0f;
    if (actor->age >= 1500.0f) {
        if (actor->state != 12) {
            if (actor->state != 13) {
                actor->state = 12;
                if (data->hive != 0)
                    func_1CB4B8(data->hive, data->slot);
            }
        }
    }
    switch (actor->state) {
    case 0:
        actor->state = 1;
        break;
    case 1:
        distance = func_16CAF0(actor, &data->goal, 0.1f);
        if (distance < data->speed + D_00239DB0[data->level]) {
            func_16C930(&data->goal, (Vec3 *)&data->hive->position, 0.5f);
            actor->state = 2;
        }
        /* fall through */
    case 2:
        func_16C930(&data->goal, (Vec3 *)&data->hive->position, 0.5f);
        ResetTrails(actor, data);
        data->trails = 1;
        data->speed = (0.10000000894069672f * STEP);
        actor->state = 3;
        break;
    case 4:
        ResetTrails(actor, data);
        data->trails = 1;
        data->speed = (0.10000000894069672f * STEP);
        actor->state = 5;
        break;
    case 3:
        if (data->target.kind != -1)
            func_16C8C8(actor);
        distance = func_16CAF0(actor, &data->goal, 0.5f);
        if (distance > D_00239DB0[data->level] + 0.36f)
            data->speed = (0.20000001788139343f * STEP);
        else
            data->speed = (0.10000000894069672f * STEP);
        if (distance < D_00239DB0[data->level] + (0.10000000894069672f * STEP)) {
            if (Random() < 0.05f) {
                actor->state = 4;
                break;
            }
            func_16C930(&data->goal, (Vec3 *)&data->hive->position, 0.5f);
        }
        break;
    case 5:
        if (data->target.kind != -1)
            func_16C8C8(actor);
        data->hover += 1.0f;
        if (data->hover > 100.0f || Random() < 0.05f) {
            data->hover = 0.0f;
            actor->state = 2;
            break;
        }
        actor->position.y += sinf(data->hover * 30.0f * 3.1415927f / 180.0f) * 0.03f;
        break;
    case 6:
        func_16D0C8(actor, &D_0021FED0);
        data->trails = 1;
        data->speed = (0.20000001788139343f * STEP);
        actor->state = 7;
        break;
    case 7:
        if (!func_16C870(actor)) {
            actor->state = 2;
            func_16B698(actor);
            break;
        }
        GetTarget(&data->target, &data->goal);
        distance = func_16CAF0(actor, &data->goal, 0.5f);
        if (distance < data->speed + 0.4f) {
            switch (data->target.kind) {
            case -1:
                break;
            case 0:
                switch (data->target.object->type->hash) {
                case 0x23823240:
                    func_1AF0C0(data->target.object, owner);
                    break;
                case 0x804865E2:
                    func_1AFF28(data->target.object, owner);
                    break;
                }
                break;
            case 1:
                func_1541E8(data->target.object);
                func_1CB530(data->hive, data->slot);
                break;
            }
            actor->state = 2;
            func_16B698(actor);
            func_16C930(&data->goal, (Vec3 *)&data->hive->position, 0.5f);
        }
        break;
    case 8:
        if (!func_16C870(actor)) {
            actor->state = 2;
            func_16B698(actor);
            break;
        }
        Copy(&point, &actor->position);
        point.y += 0.25f;
        Sub(&offset, (Vec3 *)&point, (Vec3 *)&data->target.object->position);
        SetLength(&offset, 2.0f);
        Add(&data->goal, (Vec3 *)&offset, (Vec3 *)&actor->position);
        LookAt(actor, (Vec3 *)&data->target.object->position);
        func_16D1B0(actor, data->scale);
        func_16D0C8(actor, &D_0021FEF8);
        data->trails = 0;
        data->speed = (0.5f * STEP);
        actor->state = 9;
        /* fall through */
    case 9:
        if (!func_16C870(actor)) {
            actor->state = 2;
            func_16B698(actor);
            break;
        }
        if (data->target.object == 0)
            break;
        data->speed -= 0.012f;
        distance = func_16CC68(actor, &data->goal);
        if (distance < data->speed + D_00239DB0[data->level] || data->speed <= 0.0f) {
            GetTarget(&data->target, (Vec3 *)&point);
            LookAt(actor, (Vec3 *)&point);
            func_16D1B0(actor, data->scale);
            data->speed = 0.84f;
            actor->state = 10;
        }
        break;
    case 10:
        if (!func_16C870(actor)) {
            actor->state = 2;
            func_16B698(actor);
            break;
        }
        GetTarget(&data->target, &data->goal);
        distance = func_16CAF0(actor, &data->goal, 0.5f);
        if (distance < data->speed + D_00239DB0[data->level]) {
            actor->state = 11;
            data->trails = 0;
        } else {
            data->trails = 1;
        }
        break;
    case 11:
        func_1CB4B8(data->hive, data->slot);
        if (data->target.kind == 0) {
            if (CanHit(&data->target)) {
                int result;

                func_080590(data->target.object, &point, 0, 1);
                point.w = 1.0f;
                Sub(&offset, &data->origin, (Vec3 *)&point);
                SetLength(&offset, 1.0f);
                result = Damage(data->target.object, data->level + 0x8D, &point, &offset, actor);
                func_015D70(data->owner, 6, data->target.object, result);
                if (func_024D70(6, owner->weapons) && result == 2)
                    func_074CF8(data->owner, data->target.object, data->level + 0x95, 6, 100.0f);
            }
        }
        if (func_024D70(6, owner->weapons))
            func_0EE1C8(12, &actor->position);
        else
            func_0EE1C8(1, &actor->position);
        if (D_0021FE74 != 0)
            func_0807B0(actor, D_0021FE74, 0, 0, 0, 0, 0, 1, D_0021FE74->volume, D_0021FE74->pitch, D_0021FE74->near_distance, D_0021FE74->far_distance);
        func_07C468(actor, 1);
        break;
    case 12:
        actor->flags |= 0x40;
        actor->tint = 0xFFFFFFFF;
        data->hive = 0;
        data->trails = 0;
        func_16C930(&data->goal, &data->goal, 0.5f);
        actor->state = 13;
        break;
    case 13:
        distance = func_16CAF0(actor, &data->goal, 0.5f);
        if (distance < data->speed + D_00239DB0[data->level])
            func_16C930(&data->goal, &data->goal, 0.5f);
        if (data->alpha != 0.0f) {
            data->alpha -= 20.4f;
            if (data->alpha < 0.0f)
                data->alpha = 0.0f;
            actor->tint = (func_203908(data->alpha) << 24) | (actor->tint & 0xFFFFFF);
        } else {
            func_07C468(actor, 1);
        }
        break;
    }
    if (data->trails) {
        func_16D148(&data->first, &actor->position, &actor->right);
        func_16D148(&data->second, &actor->position, &actor->up);
    }
    if (IsUpgraded(actor->data)) {
        if (actor->state == 10)
            func_16CDA8(&actor->position, &actor->forward);
        else
            func_16CFA0(&actor->position);
    }
}
