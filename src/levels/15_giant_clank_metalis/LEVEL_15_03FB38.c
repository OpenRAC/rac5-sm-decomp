/* RAC5 role
 * Symbol: func_03FB38
 * Name: GetTurnAngle
 * Kind: descriptive
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Counts down a turn timer, then returns 0 when the wanted move is
 *   shorter than 0.1. Otherwise it returns the angle between the move
 *   direction and the side axis, negated when the move points against the
 *   forward axis; angles below 5 degrees or above 135 degrees also give 0. A
 *   non-zero result rearms the timer.
 * Evidence: The side axis is the normalized cross product of the axis at
 *   +0x200 with D_0016C608, func_0E9578 receives both directions, and the
 *   timer at +0x550 is set from the setting D_00149410. The meaning of the
 *   setting is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03FB38; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x03FB38 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 dir;
    float length;
} Move;

typedef struct {
    char pad_00[0xC0];
    Move move_C0;
    char pad_D4[0x200 - 0xD4];
    Vec3 forward_200;
    char pad_20C[0x550 - 0x20C];
    int turn_timer_550;
} Actor;

extern Vec3 D_0016C608;
extern unsigned int D_00149410;

extern float sqrtf(float x);
extern float func_0E9578(Vec4 *a, Vec3 *b, int c);
extern int func_13FF70(float x);

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float sq;
    float inv;

    sq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (sq < 2.3841858e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(sq);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static __inline__ float Dot(Vec3 *a, Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

float func_03FB38(Actor *o)
{
    Vec4 dir;
    Vec3 up;
    Move *move;
    float angle;

    move = &o->move_C0;
    if (o->turn_timer_550 != 0) {
        if (--o->turn_timer_550 == 0) {
            o->turn_timer_550 = 0;
        }
    }
    dir = move->dir;
    if (move->length < 0.1f) {
        return 0.0f;
    }
    Cross(&up, &o->forward_200, &D_0016C608);
    Normalize(&up);
    angle = func_0E9578(&dir, &up, 1);
    if (Dot(&o->forward_200, &dir) < 0.0f) {
        angle = -angle;
    }
    if (angle < 0.08726647f || angle > 2.3561945f) {
        return 0.0f;
    }
    o->turn_timer_550 = func_13FF70((float)D_00149410 * 0.016666999f * 60.0f);
    return angle;
}
