/* RAC5 role
 * Symbol: func_1A0B00
 * Name: UpdatePathProjectile
 * Kind: inferred
 * Subsystem: Weapons / Projectile
 * Confidence: medium
 * Behavior: Updates a projectile for one frame. It lowers the remaining
 *   time, moves the projectile along its path and tests the segment it
 *   crossed. When the time is over or something is hit it plays effect 0 and a
 *   sound, removes the projectile and returns 1. A hit object with a hit
 *   method receives a hit of strength 5. Returns 0 while the projectile
 *   continues.
 * Evidence: func_1A0020 evaluates a cubic path, func_1A0C68 reports the
 *   first object or surface between the old and the new position except the
 *   owner, and func_07CCA0 deactivates an object. For one kind of result the
 *   point given to the hit method has not been filled in, as in the original.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A0B00; one complete USA placement
 */

/* LEVEL_10.REL:0x1A0B00 */
typedef struct Obj Obj;
typedef struct Voice Voice;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x20];
    void (*hit)(Obj *self, int event, int element, float damage, Vec4 *point, Vec3 *normal, Obj *source);
} Class;

typedef struct {
    char pad_00[0x90];
    Obj *owner_90;
} Path;

struct Obj {
    char pad_00[0x20];
    Vec3 forward_20;
    char pad_2C[4];
    Vec3 pos;
    char pad_3C[4];
    Class *class_40;
    char pad_44[0x14];
    Path *path_58;
    char pad_5C[0x14];
    float time_70;
};

typedef struct {
    char pad_00[0x10];
    Obj *blocker;
    int kind;
    Vec3 pos;
    float dist;
} Hit;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Sound;

extern Sound *D_00211818;

extern void func_1A0020(Obj *o);
extern int func_1A0C68(Obj *self, Hit *hit, Vec3 *org, Obj *skip);
extern void func_0EF270(unsigned int index, Vec3 *pos);
extern void func_081000(Obj *o, int sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_07CCA0(Obj *o, int notify);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Finish(Obj *o)
{
    Sound *sound;

    func_0EF270(0, &o->pos);
    sound = D_00211818;
    if (sound != 0) {
        func_081000(o, (int)sound, 0, 0, 0, 0, 0, 1, sound->f_14, sound->f_18, sound->f_1C, sound->f_20);
    }
    func_07CCA0(o, 1);
}

int func_1A0B00(Obj *o)
{
    Vec3 from;
    Hit hit;
    Vec4 point;
    Path *path;

    path = o->path_58;
    o->time_70 -= 1.0f;
    if (o->time_70 <= 0.0f) {
        Finish(o);
        return 1;
    }
    Copy3(&from, &o->pos);
    func_1A0020(o);
    if (func_1A0C68(o, &hit, &from, path->owner_90) != 0) {
        if (hit.kind == 2) {
            Copy3(&point.v, &hit.pos);
            point.w = 1.0f;
            if (hit.blocker->class_40->hit != 0) {
                hit.blocker->class_40->hit(hit.blocker, 1, 1, 5.0f, &point, &o->forward_20, o);
            }
        }
        Finish(o);
        return 1;
    }
    return 0;
}
