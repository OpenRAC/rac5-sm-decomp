/* RAC5 role
 * Symbol: func_187528
 * Name: UpdateChargerBolt
 * Kind: descriptive
 * Subsystem: Weapons / Shield charger
 * Confidence: medium
 * Behavior: Updates one bolt of the shield charger each frame. When the
 *   target is gone before the bolt has struck, the bolt is freed, otherwise it
 *   reads the aim point and moves its own point half a unit above the owner.
 *   It steps three beam slots; when a slot first reports state 1 it sends the
 *   damage of table entry 0xDF plus the weapon level to the target, reports
 *   the result and marks the bolt as struck, so this happens only once. A slot
 *   in state 3 frees the bolt.
 * Evidence: The body is ShieldChargerBolt::update in the class table.
 *   func_1877B8 tests whether an object is still valid, func_0675C8 steps a
 *   beam slot, func_023058 reads the level of weapon slot 7, D_001E9AD8 holds
 *   16-byte damage records and func_014E20 reports the hit. func_076D68 frees
 *   the object. The meaning of the damage kinds in the table is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x187528; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x187528 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct Methods {
    char pad00[0x20];
    int (*hit)(Object *self, int element, int hit_class, Vec3 *pos, Vec3 *dir, Object *source, float damage);
} Methods;

typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct Slot {
    char pad00[0x30];
    signed char state;
    char pad31[0xB];
} Slot;

typedef struct State {
    Object *owner;
    Object *target;
    Slot slots[3];
    Vec3 pos;
    Vec3 aim;
    unsigned char struck;
} State;

struct Object {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Methods *methods;
    char pad44[0x14];
    State *state;
};

extern DamageInfo D_001E9AD8[];

extern float sqrtf(float x);
extern int func_014E20(char *record, int wanted, char *object, int mode);
extern int func_023058(int slot, int bank);
extern void func_0675C8(Slot *slot);
extern void func_076D68(Object *object, int notify);
extern void func_07AE90(Object *object, Vec3 *out, int follow, int drift);
extern int func_1877B8(char *object);

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    k = 1.0f / Sqrt(square);
    Scale(v, v, k);
}

static inline float GetDamage(const DamageInfo *info)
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

static inline int Hit(Object *target, int index, Vec3 *pos, Vec3 *dir, Object *source)
{
    DamageInfo *info;

    if (!target->methods->hit)
        return -1;
    info = &D_001E9AD8[index];
    return target->methods->hit(target, info->element, info->hit_class, pos, dir, source, GetDamage(info));
}

static inline unsigned char Strike(Object *object, State *state, int level)
{
    Vec3 dir;
    int result;

    Sub(&dir, &object->pos, &state->target->pos);
    Normalize(&dir);
    result = Hit(state->target, level + 0xDF, &state->target->pos, &dir, object);
    func_014E20((char *)state->owner, 7, (char *)state->target, result);
    return 1;
}

static inline int GetState(const Slot *slot)
{
    return slot->state;
}

static inline int IsDone(const Slot *slot)
{
    return GetState(slot) == 3;
}

void func_187528(Object *object)
{
    State *state = object->state;
    int level;
    unsigned int i;

    if (!func_1877B8((char *)state->target)) {
        if (!state->struck) {
            func_076D68(object, 1);
            return;
        }
    } else if (!state->struck) {
        func_07AE90(state->target, &state->aim, 0, 0);
    }
    Copy(&state->pos, &state->owner->pos);
    state->pos.y += 0.5f;
    level = func_023058(7, -1);
    for (i = 0; i < 3; i++) {
        func_0675C8(&state->slots[i]);
        if (GetState(&state->slots[i]) == 1 && !state->struck) {
            state->struck = Strike(object, state, level);
        } else if (IsDone(&state->slots[i])) {
            func_076D68(object, 1);
            return;
        }
    }
}
