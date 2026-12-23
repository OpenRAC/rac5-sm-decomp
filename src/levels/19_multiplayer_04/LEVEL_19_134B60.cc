/* RAC5 role
 * Symbol: func_134B60
 * Name: ApplySpreadShot
 * Kind: descriptive
 * Subsystem: Weapons / Spread shot
 * Confidence: high
 * Behavior: Applies one spread shot of a gadget. First it damages every
 *   living object near the muzzle that is in sight. Then it takes the objects
 *   in range in front of the gadget, skips those already hit and those outside
 *   the cone, checks the line of sight, and damages the rest with less effect
 *   at a distance. For up to five of them it also spawns an impact object. It
 *   returns the number of objects spawned.
 * Evidence: func_01A758 collects objects around a point, func_01E550 tests
 *   the line of sight, func_1031B8 gives the angle to the aim direction,
 *   func_135AB0 spawns the impact object and func_015320 reports the damage
 *   result to the player. D_001CEE28 holds the damage mode, amount, kind and
 *   level of each weapon.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x134B60; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x134B60 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct Target Target;
typedef struct Gadget Gadget;

typedef struct {
    char pad00[0x20];
    int (*damage)(Target *target, int kind, int level, float amount, Vec4 *position, Vec4 *direction, Gadget *source);
    char pad24[0x1B];
    unsigned char type;
} Class;

struct Target {
    Matrix matrix;
    Class *model;
};

typedef struct {
    char pad00[0xF8];
    int index;
    char padFC[0x4A0];
    Target *body;
} Player;

typedef struct {
    Player *player;
} State;

struct Gadget {
    Matrix matrix;
    char pad40[0x18];
    State *state;
};

typedef struct {
    float normal[3];
    unsigned int surface;
    Target *object;
    int kind;
    char pad18[8];
} Contact;

typedef struct {
    int mode;
    float damage;
    int kind;
    int level;
} WeaponDamage;

typedef struct {
    Vec4 toward;
    Vec4 aim;
    Vec4 middle;
    Contact contact;
} Sight;

extern "C" {
extern unsigned char D_001BE7B0;
extern unsigned char D_001BE7B1;
extern float D_001BE7B4;
extern float D_001BE7B8;
extern WeaponDamage D_001CEE28[];
extern float D_001E07B0;

extern float ceilf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern int func_015320(Player *player, int kind, Target *target, int result);
extern int func_01A758(Target **out, int capacity, const Vec4 *position, float radius, int include, int any, int exclude, int mode);
extern int func_01E550(float *output, Contact *contact, const Vec4 *origin, const Vec4 *direction, float distance,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern int func_0224A8(int weapon, int index);
extern void func_073410(Target *target, Vec4 *out, int follow, int drift);
extern float func_1031B8(const Vec4 *a, const Vec4 *b, int normalized);
extern void *func_135AB0(Gadget *gadget, Vec4 *position, Vec4 *direction, int level, float life);
int func_134B60(Gadget *gadget, Vec4 *origin, Vec4 *direction, int weapon, float range, float spread, float damage, int apply);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, const Vec4 *a, float k)
{
    out->x = a->x * k;
    out->y = a->y * k;
    out->z = a->z * k;
}

static inline void ScaleAdd(Vec4 *out, const Vec4 *a, float k, const Vec4 *b)
{
    out->x = a->x * k + b->x;
    out->y = a->y * k + b->y;
    out->z = a->z * k + b->z;
}

static inline void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void ScaleBy(Vec4 *out, float k, const Vec4 *a)
{
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    Vec4 delta;

    Sub(&delta, a, b);
    return sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
}

static inline float Normalize(Vec4 *v)
{
    float square = Dot(v, v);
    float length;
    float k;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
    return length;
}

static inline const float &Max(const float &a, const float &b)
{
    return b < a ? a : b;
}

static inline float WeaponScale(int weapon)
{
    const WeaponDamage *entry = &D_001CEE28[weapon];

    switch (entry->mode) {
    case 1:
    case 2:
        return D_001E07B0 * entry->damage;
    case 0:
    default:
        return entry->damage;
    }
}

static inline void Damage(Gadget *gadget, Target *target, const WeaponDamage *weapon, Vec4 *direction, float amount)
{
    int result = target->model->damage(target, weapon->kind, weapon->level, amount, &gadget->matrix.position, direction, gadget);

    func_015320(gadget->state->player, 3, target, result);
}

int func_134B60(Gadget *gadget, Vec4 *origin, Vec4 *direction, int weapon, float range, float spread, float damage, int apply)
{
    Target *targets[32];
    Target *hits[32];
    unsigned int spawned = 0;
    unsigned char hit_count;
    Player *player;
    float total;

    total = WeaponScale(weapon) * damage;
    player = gadget->state->player;
    hit_count = 0;
    if (D_001BE7B0) {
        float length = Distance(origin, &player->body->matrix.position) * D_001BE7B8;
        Vec4 center;
        Vec4 offset;
        unsigned int count;
        unsigned int i;

        ScaleBy(&offset, length * D_001BE7B4, direction);
        Add(&center, origin, &offset);
        count = func_01A758(targets, 32, &center, length, 0x129, 0x101, 0x36, 1);
        for (i = 0; i < count; i++) {
            Target *target = targets[i];

            if (target != player->body && target->model->damage != 0) {
                Vec4 position;
                Vec4 aim;
                Contact contact;
                float distance;
                float length;
                Vec4 *heading;

                hits[hit_count++] = target;
                func_073410(target, &position, 0, 0);
                Sub(&aim, &position, &gadget->matrix.position);
                length = Normalize(&aim);
                distance = 0.0f;
                if (func_01E550(&distance, &contact, origin, &aim, length, 0x868, 0, 0)) {
                    if (contact.kind != 2)
                        continue;
                    if (contact.object->model->type != 1 && contact.object->model->type != 5 &&
                        contact.object->model->type != 2 && contact.object->model->type != 4)
                        continue;
                }
                if (apply) {
                    heading = &aim;
                    Damage(gadget, target, &D_001CEE28[weapon], heading, total);
                }
            }
        }
    }
    if (D_001BE7B1) {
        Vec4 center;
        int count;

        AddScaled(&center, origin, direction, -1.0f);
        count = func_01A758(targets, 32, &center, range, 0x129, 0x101, 0x36, 1);
        if (count > 0) {
            Vec4 side;
            Vec4 edge;
            Vec4 end;
            float limit;
            unsigned int i;

            Cross(&side, direction, &player->body->matrix.up);
            Scale(&side, &side, spread);
            ScaleAdd(&end, direction, range, origin);
            ScaleAdd(&edge, direction, range, &side);
            Normalize(&edge);
            limit = func_1031B8(direction, &edge, 1);
            for (i = 0; i < (unsigned int)count; i++) {
                Target *target = targets[i];
                Vec4 position;
                Sight sight;
                float distance;
                float length;
                float reach;
                float amount;
                bool hit;
                Vec4 *heading;
                unsigned int j;

                if (target == player->body)
                    continue;
                if (target->model->damage == 0)
                    continue;
                if (target->matrix.position.y < center.y - spread)
                    continue;
                if (target->matrix.position.y > center.y + spread)
                    continue;
                hit = false;
                for (j = 0; j < hit_count; j++) {
                    if (hits[j] == target) {
                        hit = true;
                        break;
                    }
                }
                if (hit)
                    continue;
                Copy(&position, &target->matrix.position);
                Sub(&sight.toward, &position, &center);
                reach = Normalize(&sight.toward);
                if (fabsf(func_1031B8(direction, &sight.toward, 1)) > fabsf(limit))
                    continue;
                func_073410(target, &sight.middle, 0, 1);
                Sub(&sight.aim, &sight.middle, origin);
                length = Normalize(&sight.aim);
                distance = 0.0f;
                if (func_01E550(&distance, &sight.contact, origin, &sight.aim, length, 0x868, 0, 0)) {
                    if (sight.contact.kind == 1)
                        continue;
                    if (sight.contact.kind == 2 && sight.contact.object->model->type != 1 && sight.contact.object->model->type != 5 &&
                        sight.contact.object->model->type != 2 && sight.contact.object->model->type != 4)
                        continue;
                }
                amount = total * (Max(ceilf((1.0f - reach / range) * 4.0f), 1.0f) * 0.25f);
                if (apply) {
                    heading = &sight.aim;
                    if (spawned < 5 && func_135AB0(gadget, origin, heading, func_0224A8(3, player->index), range) != 0)
                        spawned++;
                    Damage(gadget, target, &D_001CEE28[weapon], heading, amount);
                }
            }
        }
    }
    return spawned;
}
