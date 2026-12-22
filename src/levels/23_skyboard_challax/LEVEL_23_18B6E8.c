/* RAC5 role
 * Symbol: func_18B6E8
 * Name: UpdateShockRocketShot
 * Kind: descriptive
 * Subsystem: Weapons / Shock rocket
 * Confidence: high
 * Behavior: Update of a shock rocket in flight. Counts its timer down and,
 *   at the end, explodes when it has not hit anything yet and removes the
 *   object. While flying it moves by its direction and speed; on a contact it
 *   damages the object it hit, explodes, strikes up to three targets within 3
 *   units, and stays 15 frames in phase 1. When the weapon level has a radius
 *   in D_001F5E80 it also strikes targets within that radius while flying.
 *   Each frame it moves its three beams to its position, drops a tracked
 *   target that is no longer valid and requests a light or glow of size 10.
 * Evidence: The class callback table names ShockRocketShot::update.
 *   func_18C308 is the sweep-and-move and fills the hit record, func_18C010
 *   strikes a target with a chained beam, and D_001EBED8 is the damage table
 *   used by other code. func_159F90 is called with an index and creates the
 *   explosion effect; the exact purpose of func_082970 is inferred from its
 *   position, colour and size arguments.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x18B6E8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x18B6E8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x20];
    int (*damage)(Obj *self, int element, int hitClass, Vec4 *pos, Vec4 *dir, Obj *source, float amount);
} Class;

typedef struct {
    char pad00[0x59C];
    Obj *player;
} Owner;

typedef struct {
    Owner *owner;
    Obj *tracked;
    int beams[3];
    char pad14[4];
    Vec3 direction;
    float speed;
    char pad28[8];
    unsigned short level;
} State;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Class *class;
    char pad44;
    unsigned char phase;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[0x10];
    Obj *target;
    int kind;
    Vec3 pos;
    float distance;
} Hit;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

extern DamageInfo D_001EBED8[];
extern float D_001F5E80[];
extern Sound *D_001DC114;

extern void func_077DD0(Obj *obj, Sound *sound, void *handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float volume, float pitch, float near, float far);
extern void func_159F90(Obj *obj, Vec3 *pos, int index);
extern void func_073A88(Obj *obj, int notify);
extern void func_18BB28(Obj *obj);
extern int func_18C308(Obj *obj, Hit *hit, Vec3 *direction, Obj *ignored, float speed);
extern int func_18C010(Obj *obj, Obj *target, signed char from);
extern int func_014E98(Owner *owner, int kind, Obj *target, int result);
extern unsigned int func_01AEF8(Obj **out, int max, Vec3 *pos, int a, int b, int c, int d, float radius);
extern void func_18C448(Obj *obj);
extern void func_15C4B0(int beam, Vec3 *pos);
extern void func_082970(Vec3 *pos, unsigned int color, float size);

static inline void PlaySound(Obj *obj, Sound *sound)
{
    if (sound != 0)
        func_077DD0(obj, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static inline void Explode(Obj *obj)
{
    unsigned int i;

    PlaySound(obj, D_001DC114);
    for (i = 0; i < 1; i++)
        func_159F90(obj, &obj->pos, i);
}

static inline float DamageOf(const DamageInfo *info)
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

static inline int Damage(Obj *target, int kind, Vec4 *pos, Vec4 *dir, Obj *source)
{
    DamageInfo *info;

    if (target->class->damage == 0)
        return -1;
    info = &D_001EBED8[kind];
    return target->class->damage(target, info->element, info->hitClass, pos, dir, source, DamageOf(info));
}

static inline void ShockNearby(Obj *obj, int filter, float radius)
{
    Obj *found[3];
    unsigned int count = func_01AEF8(found, 3, &obj->pos, 0x169, 0x101, filter, 1, radius);
    unsigned int i;

    for (i = 0; i < count; i++) {
        if (found[i]->class->damage != 0)
            func_18C010(obj, found[i], -1);
    }
}

static inline void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void func_18B6E8(Obj *obj)
{
    State *state = obj->state;
    Hit hit;
    unsigned int i;

    obj->timer -= 1.0f;
    if (obj->timer <= 0.0f) {
        if (obj->phase == 0)
            Explode(obj);
        func_073A88(obj, 1);
        return;
    }
    if (obj->phase == 0) {
        func_18BB28(obj);
        if (func_18C308(obj, &hit, &state->direction, state->owner->player, state->speed)) {
            if (hit.kind == 2) {
                Vec4 pos;
                Vec4 dir;
                Obj *target = hit.target;

                pos.x = hit.pos.x;
                pos.y = hit.pos.y;
                pos.z = hit.pos.z;
                pos.w = 1.0f;
                Copy(&dir, &state->direction);
                dir.w = 0.0f;
                if (target->class->damage != 0 && !func_18C010(obj, target, -1)) {
                    int result = Damage(target, state->level + 0x5D, &pos, &dir, obj);

                    func_014E98(obj->state->owner, 8, target, result);
                }
            }
            Explode(obj);
            ShockNearby(obj, 0xAE3E, 3.0f);
            obj->phase = 1;
            obj->timer = 15.0f;
            obj->flags |= 0x20;
        }
        if (D_001F5E80[state->level] != 0.0f) {
            Obj *found[3];
            unsigned int count = func_01AEF8(found, 3, &obj->pos, 0x169, 0x101, 2, 1, D_001F5E80[state->level]);
            unsigned int j;

            for (j = 0; j < count; j++) {
                if (found[j]->class->damage != 0)
                    func_18C010(obj, found[j], -1);
            }
        }
    }
    func_18C448(obj);
    for (i = 0; i < 3; i++)
        func_15C4B0(state->beams[i], &obj->pos);
    if (state->tracked != 0 && (state->tracked->flags & 6))
        state->tracked = 0;
    func_082970(&obj->pos, 0xFFFFC080, 10.0f);
}
