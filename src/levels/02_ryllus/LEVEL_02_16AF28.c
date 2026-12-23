/* RAC5 role
 * Symbol: func_16AF28
 * Name: UpdateWalkStep
 * Kind: descriptive
 * Subsystem: Enemies / Ground movement
 * Confidence: medium
 * Behavior: Moves a walking enemy one step with the shared ground movement
 *   and handles the result code. It remembers the moving object it stands on.
 *   With code 0 it steers toward the player. With code 2, when it moved 0.3
 *   units or less in the plane, it returns 1 to say it is stuck. With code 4
 *   it falls by gravity, unless it is still in its start area; then it goes
 *   back to the old position and changes state. At the end the flag for having
 *   left the area and the flag for standing over no ground are refreshed.
 * Evidence: func_034100 does the step and fills the contact, func_16B840
 *   gets the lane before and after it, func_013A90 steers toward the direction
 *   built from func_01ACB0 (a shared position, assumed to be that of the
 *   player), func_16F9F8 tests the area and func_014C70 the ground. D_00222B44
 *   is the change of the falling speed per frame. The meaning of the result
 *   codes is read from what is done with them.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16AF28; one complete USA placement
 */

/* LEVEL_02.REL:0x16AF28 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x34];
    float y_34;
} Ground;

typedef struct {
    Vec3 normal_00;
    int unk_0C;
    Ground *object_10;
    int kind_14;
} Contact;

typedef struct {
    char pad_00[0x10];
    float speed_x_10;
    float speed_z_14;
    char pad_18[0x2C - 0x18];
} Walk;

typedef struct {
    char pad_00[0x14];
    void *area_14;
    char pad_18[8];
    Walk walk_20;
    unsigned char lane_4C;
    char pad_4D[0x59 - 0x4D];
    unsigned char flags_59;
} Control;

typedef struct {
    char pad_00[0x3C];
    float fall_3C;
    char pad_40[0x54 - 0x40];
    Ground *ground_54;
    float ground_y_58;
} Body;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0x54 - 0x46];
    Control *control_54;
    Body *body_58;
} Obj;

extern float D_00222B44;

extern float sqrtf(float x);
extern void func_037710(Obj *o, int enabled);
extern int func_034100(Walk *walk, Obj *o, const float *settings, unsigned int flags, Contact *hit);
extern void func_16B840(Obj *o, unsigned char previous, unsigned char current);
extern Vec3 *func_01ACB0(void);
extern void func_013A90(Obj *o, float *speed_x, float *speed_z, Vec3 *dir, const float *settings);
extern void func_1698B8(Obj *o, int state, int code);
extern int func_16F9F8(void *area, Vec4 *pos);
extern int func_014C70(Vec4 *pos, float *y, Contact *hit, float height);

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void SetGround(Body *body, unsigned int result, const Contact *hit)
{
    switch (result) {
    case 0:
    case 1:
    case 2:
        if (hit->kind_14 == 2) {
            Ground *ground = hit->object_10;

            body->ground_54 = ground;
            body->ground_y_58 = ground->y_34;
        } else {
            body->ground_54 = 0;
        }
        break;
    default:
        body->ground_54 = 0;
        break;
    }
}

static __inline__ unsigned int Step(Obj *o, const float *settings)
{
    Contact hit;
    unsigned int result;

    func_037710(o, 0);
    result = func_034100(&o->control_54->walk_20, o, settings, 0, &hit);
    SetGround(o->body_58, result, &hit);
    func_037710(o, 1);
    return result;
}

static __inline__ void DirectionToPlayer(Vec3 *d, const Vec4 *from)
{
    const Vec3 *a = func_01ACB0();

    d->x = a->x - from->x;
    d->y = 0.0f;
    d->z = a->z - from->z;
}

static __inline__ float SetLength(float *x, float *z, float wanted)
{
    float square = *x * *x + *z * *z;
    float length;

    if (square < 2.3841858e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = wanted / length;
    *x = square * *x;
    *z = square * *z;
    return length;
}

static __inline__ void FaceTarget(Obj *o, Walk *walk, const float *settings)
{
    Vec3 dir;
    Vec3 *unit = &dir;

    DirectionToPlayer(&dir, &o->pos_30);
    SetLength(&dir.x, &dir.z, 1.0f);
    func_013A90(o, &walk->speed_x_10, &walk->speed_z_14, unit, settings + 3);
}

static __inline__ void Fall(Obj *o, float gravity)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 6 of 193 words differ */
        Body *body = o->body_58;

        body->fall_3C -= gravity;
        o->pos_30.y += body->fall_3C;
    } while (0);
}

int func_16AF28(Obj *o, const float *settings)
{
    Vec4 old;
    Control *control = o->control_54;
    Walk *walk = &control->walk_20;
    unsigned char lane;
    unsigned int result;

    Copy4(&old, &o->pos_30);
    lane = control->lane_4C;
    result = Step(o, settings);
    func_16B840(o, lane, control->lane_4C);
    if (result == 0) {
        FaceTarget(o, walk, settings);
    } else if (result == 2) {
        float dx = old.x - o->pos_30.x;
        float dz = old.z - o->pos_30.z;

        if (dx * dx + dz * dz <= 0.09f)
            return 1;
    }
    if (result == 4) {
        if (!(control->flags_59 & 8)) {
            control->flags_59 |= 4;
            Fall(o, D_00222B44);
        } else {
            Copy4(&o->pos_30, &old);
            func_1698B8(o, o->state_45, 3);
        }
        return 0;
    }
    if (control->flags_59 & 8) {
        if (!func_16F9F8(control->area_14, &o->pos_30))
            control->flags_59 &= ~8;
    }
    control->flags_59 &= ~4;
    if (result == 0) {
        if (!func_014C70(&o->pos_30, 0, 0, 0.2f))
            control->flags_59 |= 4;
    }
    return 0;
}
