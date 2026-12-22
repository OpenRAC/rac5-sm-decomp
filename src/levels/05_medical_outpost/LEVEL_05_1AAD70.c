/* RAC5 role
 * Symbol: func_1AAD70
 * Name: ExplodeAndDamageNearby
 * Kind: descriptive
 * Subsystem: Weapons / Area damage
 * Confidence: high
 * Behavior: Plays effect 7 at the object's position and sound 3 when it
 *   exists, then collects up to 32 objects within the radius given by
 *   func_1AAAE8. Every one with a hit callback receives the damage table entry
 *   of the weapon, with half damage for kind 2, the contact point and the unit
 *   direction from the source. Except for damage id 0xFB the result is
 *   recorded as event 10 with the linked owner, and func_073378 is told about
 *   the hit when the object passes func_073160.
 * Evidence: D_00207C58 is the attack damage table used by the other damage
 *   senders, and the callback slot 8 of the class is the same hit handler.
 *   func_0160C8 records an event for the owner. The weapon that uses the
 *   damage id is not identified.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1AAD70; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x1AAD70 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj Obj;

typedef struct Class {
    char pad00[0x20];
    int (*onHit)(float damage, Obj *target, int element, int hitClass, Vec3 *point, Vec3 *dir, Obj *source);
} Class;

typedef struct State {
    char *link;
    char pad04[0xC];
    float radius;
    char pad14[0x10];
    int damageId;
} State;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Class *cls;
    char pad44[0x14];
    State *state;
};

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float distance;
    float falloff;
} Sound;

typedef struct DamageInfo {
    int kind;
    float damage;
    int element;
    int hitClass;
} DamageInfo;

extern DamageInfo D_00207C58[];

extern float sqrtf(float x);
extern float func_1AAAE8(float radius);
extern void func_0EBA70(unsigned int index, float *pos);
extern Sound *func_0231D0(unsigned int index);
extern void func_07E070(void *owner, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern int func_01B980(Obj **out, int capacity, float *pos, int mask, int kind, int group, int sorted, float radius);
extern int func_0160C8(char *link, int event, char *target, int result);
extern long func_073160(Obj *o);
extern void func_073378(int o, int a, int event, int link, float value);

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ int Dispatch(Obj *target, int id, Vec3 *point, Vec3 *dir, Obj *source)
{
    Class *cls;
    DamageInfo *info;
    float damage;

    cls = target->cls;
    if (cls->onHit == 0)
        return -1;
    info = &D_00207C58[id];
    switch (info->kind) {
    case 0:
    case 1:
        damage = info->damage;
        break;
    case 2:
        damage = info->damage * 0.5f;
        break;
    default:
        damage = info->damage;
        break;
    }
    return cls->onHit(damage, target, info->element, info->hitClass, point, dir, source);
}

void func_1AAD70(Obj *o)
{
    Obj *near[32];
    Vec3 point;
    Vec3 dir;
    Sound *sound;
    State *st;
    Obj *target;
    char *link;
    unsigned int i;
    unsigned int count;
    int event;
    int result;

    func_0EBA70(7, &o->pos.x);
    sound = func_0231D0(3);
    if (sound != 0) {
        func_07E070(o, sound, 0, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->distance, sound->falloff);
    }
    st = o->state;
    count = func_01B980(near, 32, &o->pos.x, 0x129, 0x101, 0x36, 1, func_1AAAE8(st->radius));
    for (i = 0; i < count; i++) {
        target = near[i];
        if (target->cls->onHit != 0) {
            Copy(&point, &target->pos);
            Sub(&dir, &point, &o->pos);
            Normalize(&dir);
            event = 0;
            link = 0;
            result = Dispatch(target, st->damageId, &point, &dir, o);
            if (st->damageId != 0xFB) {
                event = 10;
                link = o->state->link;
            }
            if (event != 0 && link != 0)
                func_0160C8(link, event, (char *)target, result);
            if (func_073160(o) != 0)
                func_073378((int)o, 0x52, event, (int)link, 0.0f);
        }
    }
}
