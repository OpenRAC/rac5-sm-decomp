/* RAC5 role
 * Symbol: func_1C5A88
 * Name: UpdateSpitfireShot
 * Kind: descriptive
 * Subsystem: Weapons / Spitfire
 * Confidence: high
 * Behavior: Updates one Spitfire shot. It traces the step along the
 *   velocity; a hit on anything other than the owner's own object ends the
 *   shot with func_1C5CF0 and removes it. Otherwise it moves the position by
 *   direction times speed, draws the trail three times while turning the trail
 *   offset by 120 degrees about the axis at 0x20, limits the remaining time to
 *   5 when func_1C5FB8 finds something near, lowers it by 1 and ends the shot
 *   when it reaches 0. It returns nothing.
 * Evidence: It is the update callback of the original class Spitfire.
 *   func_020A48 is the contact query, func_1276B8 rotates a vector about an
 *   axis from a sine and cosine, and func_07C468 removes the object.
 *   func_1C6058 always returns 0 here. The settings at D_00221D20 are read by
 *   the trail routine func_1C6F18 only.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1C7008
 */

/* LEVEL_03.REL:0x1C7008 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 point_00;
    float w_0C;
    void *object_10;
    int kind_14;
    int w_18;
    int w_1C;
} Contact;

typedef struct {
    char pad_00[0x59C];
    void *object_59C;
} Owner;

typedef struct {
    Owner *owner_00;
    Vec3 dir_04;
    float size_10;
    Vec3 trail_14;
    float speed_20;
} Shot;

typedef struct {
    char pad_00[0x20];
    Vec3 axis_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[0x1C];
    Shot *shot_58;
    char pad_5C[0x14];
    float time_70;
} Obj;

extern int D_00221D1C;
extern float D_00221D20[];

extern float cosf(float x);
extern float sqrtf(float x);
extern int func_020A48(float distance, float *out, Contact *contact, Vec3 *origin, Vec3 *direction, unsigned int mask, unsigned int value, unsigned int flags);
extern void func_07C468(void *object, int notify);
extern void func_1276B8(Vec3 *out, Vec3 *v, Vec3 *n, float sine, float cosine);
extern void func_1C5CF0(Obj *o);
extern int func_1C5FB8(char *object);
extern int func_1C6058(void);
extern void func_1C6F18(int a, float size, float *settings, Vec3 *pos, Vec3 *axis, Vec3 *offset);

static __inline__ void Advance(Vec3 *pos, Vec3 *dir, float speed)
{
    pos->x += dir->x * speed;
    pos->y += dir->y * speed;
    pos->z += dir->z * speed;
}

static __inline__ void RotateAbout(Vec3 *out, Vec3 *v, Vec3 *axis, float angle)
{
    float cosine = cosf(angle);
    float sq = 1.0f - cosine * cosine;
    float sine = sqrtf(sq);

    if (angle < 0.0f) {
        sine = -sine;
    }
    func_1276B8(out, v, axis, sine, cosine);
}

void func_1C5A88(Obj *o)
{
    Contact contact;
    float t;
    Shot *shot = o->shot_58;
    unsigned int i;
    float angle;

    if (func_020A48(shot->speed_20, &t, &contact, &o->pos_30, &shot->dir_04, 0x28, 0, 0)) {
        if (contact.kind_14 != 2 || contact.object_10 != shot->owner_00->object_59C) {
            func_1C5CF0(o);
            func_07C468(o, 1);
            return;
        }
    }
    Advance(&o->pos_30, &shot->dir_04, shot->speed_20);
    angle = 2.0943952f;
    for (i = 0; i < 3; i++) {
        func_1C6F18(D_00221D1C, shot->size_10, D_00221D20, &o->pos_30, &o->axis_20, &shot->trail_14);
        RotateAbout(&shot->trail_14, &shot->trail_14, &o->axis_20, angle);
    }
    if (func_1C5FB8((char *)o)) {
        if (o->time_70 > (5.0000997f / STEP)) {
            o->time_70 = (5.0000997f / STEP);
        }
    }
    o->time_70 -= 1.0f;
    if (o->time_70 <= 0.0f || ((int (*)(Obj *o))func_1C6058)(o)) {
        func_1C5CF0(o);
        func_07C468(o, 1);
    }
}
