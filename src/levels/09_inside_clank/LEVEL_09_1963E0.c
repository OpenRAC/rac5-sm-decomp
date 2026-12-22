/* RAC5 role
 * Symbol: func_1963E0
 * Name: RynoRocket_Update
 * Kind: descriptive
 * Subsystem: Weapons / Ryno rocket
 * Confidence: high
 * Behavior: Adds one to the rocket's age each frame. When the age passes its
 *   life it stops the flight voice, plays the explosion sound and, in mode 0,
 *   effect 33 or 34 by weapon level, and changes to mode 1. In mode 0 it
 *   otherwise steers and sweeps along its direction: a hit object receives the
 *   direct damage of the level, then the explosion damages everything within
 *   one unit and the rocket changes to mode 1. A rocket that hits nothing
 *   updates its matrix and its trail functions.
 * Evidence: The function is the update slot of the class RynoRocket.
 *   func_196C38 sweeps the object along a direction and fills the hit record,
 *   D_00202958 is the attack damage table and func_12A4F8 applies a table
 *   entry to every object in a radius. What func_196690 and func_196D78 do in
 *   detail was not checked.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1963E0; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x1963E0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Obj Obj;

typedef struct Class {
    char pad00[0x20];
    int (*onHit)(float damage, Obj *target, int element, int hitClass, Vec4 *point, Vec4 *dir, Obj *source);
} Class;

typedef struct Owner {
    char pad00[0x59C];
    Obj *obj;
} Owner;

typedef struct State {
    Owner *owner;
    int pad04;
    unsigned int level;
    Vec3 dir;
    float speed;
    void *voice;
    char pad20[0xC];
    float life;
} State;

struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[4];
    Class *cls;
    char pad44;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[0x14];
    float age;
};

typedef struct Hit {
    char pad00[0x10];
    Obj *obj;
    int kind;
    Vec3 pos;
    float dist;
} Hit;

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

extern DamageInfo D_00202958[];
extern Sound *D_001F2910;

extern void func_07D5B8(void *voice);
extern void func_07D450(void *owner, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_0EB810(unsigned int index, float *pos);
extern void func_196690(Obj *o);
extern int func_196C38(Obj *o, Hit *hit, Vec3 *dir, float speed, Obj *other);
extern int func_015F48(Owner *owner, int event, Obj *target, int result);
extern unsigned int func_12A4F8(float *pos, int id, Obj *skip, Owner *owner, int event, int mask, int kind, int group, float radius);
extern void func_079108(Obj *o, int mode);
extern void func_1971E8(Obj *o);
extern void func_196D78(Obj *o);

static __inline__ void Set(Vec4 *d, Vec3 *s, float w)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = w;
}

static __inline__ int Dispatch(Obj *target, int id, Vec4 *point, Vec4 *dir, Obj *source)
{
    Class *cls;
    DamageInfo *info;
    float damage;

    cls = target->cls;
    if (cls->onHit == 0)
        return -1;
    info = &D_00202958[id];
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

static __inline__ void StopSounds(Obj *o, State *st)
{
    if (st->voice != 0) {
        func_07D5B8(st->voice);
        st->voice = 0;
    }
    if (D_001F2910 != 0) {
        func_07D450(o, D_001F2910, 0, 0, 0, 0, 0, 1, D_001F2910->volume, D_001F2910->pitch, D_001F2910->distance, D_001F2910->falloff);
    }
}

void func_1963E0(Obj *o)
{
    State *st;
    Hit hit;
    Vec4 point;
    Vec4 travel;
    Vec3 *dir;
    Obj *target;
    int result;

    st = o->state;
    o->age = o->age + 1.0f;
    if (o->age > st->life) {
        StopSounds(o, st);
        if (o->mode == 0)
            func_0EB810(st->level >= 3 ? 0x22 : 0x21, &o->pos.x);
        func_079108(o, 1);
        return;
    }
    if (o->mode == 0) {
        func_196690(o);
        dir = &st->dir;
        if (func_196C38(o, &hit, dir, st->speed, st->owner->obj) != 0) {
            if (hit.kind == 2) {
                Set(&point, &hit.pos, 1.0f);
                target = hit.obj;
                Set(&travel, dir, 0.0f);
                if (target->cls->onHit != 0) {
                    result = Dispatch(target, st->level + 0xE7, &point, &travel, o);
                    func_015F48(st->owner, 0xF, target, result);
                }
            }
            StopSounds(o, st);
            func_0EB810(0x21, &o->pos.x);
            func_12A4F8(&o->pos.x, st->level + 0xEB, o, st->owner, 0xF, 0x129, 0x101, 0x36, 1.0f);
            func_079108(o, 1);
            return;
        }
    }
    func_1971E8(o);
    func_196D78(o);
}
