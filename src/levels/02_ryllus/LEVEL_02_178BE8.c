/* RAC5 role
 * Symbol: func_178BE8
 * Name: LandAttackHit
 * Kind: descriptive
 * Subsystem: Combat / Attacks
 * Confidence: high
 * Behavior: Lands the hit of an attack object. With a locked target that can
 *   be hit and is not yet in the list of hit targets, it computes the
 *   direction to it, looks up the damage entry of the attack, calls the hit
 *   method of the target, remembers the target (up to four) and passes the
 *   result to the owner. Without such a target it notifies everything around
 *   its own position. In both cases it plays the hit sound and starts the
 *   effect at the hit point.
 * Evidence: D_0022DCD8 is the attack damage table (kind, damage, element,
 *   hit class), the hit method is slot 0x20 of the class record, func_178F00
 *   notifies nearby objects and func_016950 forwards the result to the owner
 *   record. Whether the scaled flag means a charged attack is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x178BE8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x178BE8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Object Object;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Object *target, int element, int hit_class, Vec3 *position, float damage, Vec3 *direction, Object *source);
} Class;

typedef struct {
    int kind;
    float damage;
    int element;
    int hit_class;
} DamageInfo;

typedef struct {
    char pad_00[8];
    float scale;
    int effect;
} Config;

typedef struct {
    char *owner;
    Object *target;
    int attack;
    Config *config;
    char pad_10[0x208];
    Object *hits[4];
    char pad_228[0x34];
    unsigned char scaled;
    char pad_25D[0xA];
    unsigned char hit_count;
} State;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Class *class_40;
    char pad_44[4];
    int solid_48;
    char pad_4C[0xC];
    State *record;
};

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

extern DamageInfo D_0022DCD8[];

extern float sqrtf(float x);
extern void func_087080(Object *object, Vec3 *out, int follow, int drift);
extern int func_016950(char *owner, int kind, Object *target, int result);
extern void func_178F00(Object *object, Vec3 *position);
extern Sound *func_024B98(int kind);
extern void func_0872A0(Object *object, Sound *sound, int a, int b, int c, int d, int e, int f, float volume, float pitch, float near, float far);
extern void func_0F5AE0(int effect, Vec3 *position);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float inverse;

    if (square < 2.384185791015625e-07f)
        return;
    inverse = 1.0f / Sqrt(square);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ float GetDamage(DamageInfo *info)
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

void func_178BE8(Object *object)
{
    State *record = object->record;
    Vec3 point;

    if (record->target != 0 && record->target->solid_48 != 0 && record->target->class_40 != 0 && record->target->class_40->hit != 0) {
        Object **entry = record->hits;
        Object **end = entry + record->hit_count;
        Object **hits = record->hits;
        int found = 0;

        for (; entry != end; entry++) {
            Object *hit = *entry;

            if (record->target == hit) {
                found = 1;
                break;
            }
        }
        if (!found) {
            Vec3 direction;
            DamageInfo *info;
            float damage;
            int base;
            int result;

            Subtract(&direction, &record->target->position, &object->position);
            Normalize(&direction);
            func_087080(object, &point, 0, 0);
            base = 0xA6;
            if (record->scaled)
                base = 0x9E;
            info = &D_0022DCD8[base + record->attack];
            if (record->scaled)
                damage = GetDamage(info) * record->config->scale;
            else
                damage = GetDamage(info);
            result = record->target->class_40->hit(record->target, info->element, info->hit_class, &object->position, damage, &direction, object);
            if (record->hit_count < 4) {
                Object **slot = &hits[record->hit_count];

                *slot = record->target;
                record->hit_count++;
            }
            func_016950(record->owner, 9, record->target, result);
        }
    } else {
        Copy(&point, &object->position);
        func_178F00(object, &point);
    }
    {
        Sound *sound = func_024B98(2);

        if (sound != 0)
            func_0872A0(object, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
    func_0F5AE0(record->config->effect, &point);
}
