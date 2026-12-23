/* RAC5 role
 * Symbol: func_170E18
 * Name: ShockRocketShotUpdate
 * Kind: descriptive
 * Subsystem: Weapons / Shock Rocket
 * Confidence: high
 * Behavior: Counts the shot timer down. When it ends, an unexploded shot
 *   bursts and the object is removed. While it flies, the body moves it and
 *   tests the path; on contact it hits the target directly, bursts, links up
 *   to three targets within 3 units and stays for 15 more frames. At higher
 *   weapon levels it also links targets within the radius of D_001D8020 in
 *   every frame. It then updates its three links at the current position and
 *   forgets a followed object with status bits 2 or 4.
 * Evidence: The class callback names this body ShockRocketShot::update.
 *   func_171760 adds a chain link to a target and func_144708 moves the end of
 *   a link; the direct damage row is D_001CEE28 at the level plus 0x5D. The
 *   meaning of the mask 0xAE3E is not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x170E18; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x170E18 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Obj Obj;
typedef int (*HitFn)(Obj *target, int flags, int kind, Vec4 *pos, Vec4 *dir, Obj *source, float damage);

typedef struct {
    char pad00[0x20];
    HitFn hit;
} Class;

typedef struct {
    char pad00[0x59C];
    Obj *held;
} Owner;

typedef struct {
    Owner *owner;
    Obj *follow;
    int links[3];
    int pad14;
    Vec3 velocity;
    float radius;
    char pad28[8];
    unsigned short level;
} Rocket;

struct Obj {
    char pad00[0x30];
    Vec4 pos;
    Class *cls;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    Rocket *state;
    char pad5C[8];
    unsigned int status;
    char pad68[8];
    float timer;
};

typedef struct {
    int mode;
    float damage;
    int flags;
    int kind;
} Damage;

typedef struct {
    char pad00[0x10];
    Obj *target;
    int kind;
    Vec3 point;
} Contact;

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

extern Sound *D_001BF4E4;
extern Damage D_001CEE28[];
extern float D_001D8020[];
extern float D_001E07B0;
extern unsigned int func_01A758(Obj **out, int max, Vec4 *pos, int mask, int filter, int a, int b, float range);
extern int func_015320(Owner *owner, int slot, Obj *t, int result);
extern void func_06F9A8(Obj *o, int now);
extern void func_073660(Obj *o, Sound *sound, void *handle, int loop, int c4, int b1, unsigned char priority, int b0, float f0, float f1, float f2, float f3);
extern int func_073888(Obj *o, void (*callback)(void *object), int count);
extern void func_07E3D0(float size, Vec4 *pos, unsigned int color);
extern int func_1421E8(Obj *o, Vec4 *pos, unsigned int index);
extern void func_144708(int link, Vec4 *pos);
extern void func_171268(Obj *o);
extern int func_171760(Obj *o, Obj *t, signed char from);
extern int func_171A50(float radius, Obj *o, Contact *contact, Vec3 *velocity, Obj *skip);
extern void func_171B90(void *object);

static inline void SetDirection(Vec4 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 0.0f;
}

static inline float DamageAmount(const Damage *d)
{
    switch (d->mode) {
    case 0:
        return d->damage;
    case 1:
    case 2:
        return D_001E07B0 * d->damage;
    default:
        return d->damage;
    }
}

static inline int Hit(Obj *t, int kind, Vec4 *pos, Vec4 *dir, Obj *source)
{
    Damage *d;

    if (t->cls->hit == 0)
        return -1;
    d = &D_001CEE28[kind];
    return t->cls->hit(t, d->flags, d->kind, pos, dir, source, DamageAmount(d));
}

static inline int PlaySound(Obj *o, Sound *sound)
{
    if (sound != 0) {
        func_073660(o, sound, 0, 0, 0, 0, 0, 1, sound->f14, sound->f18, sound->f1C, sound->f20);
        return 1;
    }
    return 0;
}

static inline void Burst(Obj *o)
{
    unsigned int i;

    PlaySound(o, D_001BF4E4);
    for (i = 0; i < 2; i++)
        func_1421E8(o, &o->pos, i);
}

static inline unsigned int Query(Obj **out, int max, Vec4 *pos, int mask, float range)
{
    return func_01A758(out, max, pos, 0x169, 0x101, mask, 1, range);
}

static inline void LinkAll(Obj *o, Obj **targets, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++, targets++) {
        if ((*targets)->cls->hit != 0)
            func_171760(o, *targets, -1);
    }
}

static inline void LinkInRange(Obj *o, int mask, float range)
{
    Obj *targets[3];

    LinkAll(o, targets, Query(targets, 3, &o->pos, mask, range));
}

static inline void LinkNearby(Obj *o, int mask, float range)
{
    Obj *targets[3];
    unsigned int count;
    unsigned int i;

    count = func_01A758(targets, 3, &o->pos, 0x169, 0x101, mask, 1, range);
    for (i = 0; i < count; i++) {
        if (targets[i]->cls->hit != 0)
            func_171760(o, targets[i], -1);
    }
}

void func_170E18(Obj *o)
{
    Contact contact;
    Rocket *rocket;
    unsigned int i;

    rocket = o->state;
    o->timer -= 1.0f;
    if (o->timer <= 0.0f) {
        if (o->mode == 0)
            Burst(o);
        func_06F9A8(o, 1);
        return;
    }
    if (o->mode == 0) {
        func_171268(o);
        if (func_171A50(rocket->radius, o, &contact, &rocket->velocity, rocket->owner->held)) {
            if (contact.kind == 2) {
                Vec4 point;
                Vec4 direction;
                Obj *target;
                int result;

                point.x = contact.point.x;
                point.y = contact.point.y;
                point.z = contact.point.z;
                point.w = 1.0f;
                target = contact.target;
                SetDirection(&direction, &rocket->velocity);
                if (target->cls->hit != 0 && func_171760(o, target, -1) == 0) {
                    result = Hit(target, rocket->level + 0x5D, &point, &direction, o);
                    func_015320(o->state->owner, 8, target, result);
                }
            }
            Burst(o);
            LinkNearby(o, 0xAE3E, 3.0f);
            o->mode = 1;
            o->timer = 15.0f;
            o->status |= 0x20;
        }
        if (D_001D8020[rocket->level] != 0.0f)
            LinkInRange(o, 2, D_001D8020[rocket->level]);
    }
    func_073888(o, func_171B90, 1);
    for (i = 0; i < 3; i++)
        func_144708(rocket->links[i], &o->pos);
    if (rocket->follow != 0 && (rocket->follow->status & 6) != 0)
        rocket->follow = 0;
    func_07E3D0(10.0f, &o->pos, 0xFFFFC080);
}
