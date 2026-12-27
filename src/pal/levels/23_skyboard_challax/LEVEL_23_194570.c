/* RAC5 role
 * Symbol: func_194570
 * Name: UpdateSpitfireShot
 * Kind: descriptive
 * Subsystem: Weapons / Spitfire
 * Confidence: high
 * Behavior: Updates one Spitfire shot. It traces the step along the
 *   velocity; a hit on anything other than the owner's own object ends the
 *   shot with func_1947D8 and removes it. Otherwise it moves the position by
 *   direction times speed, draws the trail three times while turning the trail
 *   offset by 120 degrees about the axis at 0x20, limits the remaining time to
 *   5 when func_194AA0 finds something near, lowers it by 1 and ends the shot
 *   when it reaches 0. It returns nothing.
 * Evidence: It is the update callback of the original class Spitfire.
 *   func_01F0E8 is the contact query, func_11A2C8 rotates a vector about an
 *   axis from a sine and cosine, and func_073A88 removes the object.
 *   func_194B40 always returns 0 here. The settings at D_001DC188 are read by
 *   the trail routine func_195A00 only.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x195990
 */

/* LEVEL_23.REL:0x195990 */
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

extern int D_001DC184;
extern float D_001DC188[];

extern float cosf(float x);
extern float sqrtf(float x);
extern int func_01F0E8(float distance, float *out, Contact *contact, Vec3 *origin, Vec3 *direction, unsigned int mask, unsigned int value, unsigned int flags);
extern void func_073A88(void *object, int notify);
extern void func_11A2C8(Vec3 *out, Vec3 *v, Vec3 *n, float sine, float cosine);
extern void func_1947D8(Obj *o);
extern int func_194AA0(char *object);
extern int func_194B40(void);
extern void func_195A00(int a, float size, float *settings, Vec3 *pos, Vec3 *axis, Vec3 *offset);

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
    func_11A2C8(out, v, axis, sine, cosine);
}

void func_194570(Obj *o)
{
    Contact contact;
    float t;
    Shot *shot = o->shot_58;
    unsigned int i;
    float angle;

    if (func_01F0E8(shot->speed_20, &t, &contact, &o->pos_30, &shot->dir_04, 0x28, 0, 0)) {
        if (contact.kind_14 != 2 || contact.object_10 != shot->owner_00->object_59C) {
            func_1947D8(o);
            func_073A88(o, 1);
            return;
        }
    }
    Advance(&o->pos_30, &shot->dir_04, shot->speed_20);
    angle = 2.0943952f;
    for (i = 0; i < 3; i++) {
        func_195A00(D_001DC184, shot->size_10, D_001DC188, &o->pos_30, &o->axis_20, &shot->trail_14);
        RotateAbout(&shot->trail_14, &shot->trail_14, &o->axis_20, angle);
    }
    if (func_194AA0((char *)o)) {
        if (o->time_70 > (5.0000997f / STEP)) {
            o->time_70 = (5.0000997f / STEP);
        }
    }
    o->time_70 -= 1.0f;
    if (o->time_70 <= 0.0f || ((int (*)(Obj *o))func_194B40)(o)) {
        func_1947D8(o);
        func_073A88(o, 1);
    }
}
