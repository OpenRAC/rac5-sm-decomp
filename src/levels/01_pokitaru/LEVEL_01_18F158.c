/* RAC5 role
 * Symbol: func_18F158
 * Name: StartArcJump
 * Kind: descriptive
 * Subsystem: Actor movement / Ballistic jump
 * Confidence: medium
 * Behavior: Prepares a jump of an actor to a target point. It stores the
 *   horizontal unit direction, derives the travel time from the horizontal
 *   distance, and picks an apex height h above the higher of the two end
 *   points. A quadratic gives the time of the apex, from which it stores the
 *   vertical acceleration and the initial vertical speed. It stores the
 *   rounded-up time and calls func_18EBB0 with code 14.
 * Evidence: The roots come from the quadratic formula with a square root of
 *   the discriminant, and the stored values are 2 * fall / (T - t)^2 and its
 *   negative times t. func_1EB278 converts the rounded float to an unsigned
 *   integer. func_18EBB0 receives the actor's kind byte and a code whose
 *   meaning is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x18F158; one complete USA placement
 */

/* LEVEL_01.REL:0x18F158 */
typedef struct { float x, y; } Vec2;
typedef struct {
    char pad[0x488];
    Vec2 dir;
    float v490;
    float pad2;
    float v498;
    float pad3;
    int v4A0;
} Arc;
typedef struct {
    char pad0[0x30];
    float x, y, z;
    char pad1[0x45 - 0x3C];
    unsigned char kind;
    char pad2[0x58 - 0x46];
    Arc *arc;
} Actor;

extern float sqrtf(float x);
extern float ceilf(float x);
extern unsigned int func_1EB278(float input);
extern void func_18EBB0(Actor *a, int kind, int n);

static __inline__ int SolveQuadratic(float a, float b, float c, float *r1, float *r2)
{
    float disc;
    float root;
    float q;

    disc = b * b - (a * 4.0f) * c;
    *r2 = 0.0f;
    *r1 = *r2;
    if (disc < 0.0f) {
        return 0;
    }
    root = sqrtf(disc);
    q = 0.5f / a;
    *r2 = q * (-b + root);
    *r1 = q * (-b - root);
    return 1;
}

void func_18F158(Actor *obj, float *tgt, float h)
{
    Arc *a = obj->arc;
    Vec2 *dir = &a->dir;
    float *ty;
    float *p;
    float len;
    float inv;
    float dist;
    float T;
    float base;
    float rise;
    float fall;
    float k;
    float r1;
    float r2;
    float t;
    float u;

    dir->x = tgt[0] - obj->x;
    dir->y = tgt[2] - obj->z;
    inv = dir->x * dir->x + dir->y * dir->y;
    if (inv < 2.3841858e-7f) {
        dist = 0.0f;
    } else {
        len = sqrtf(inv);
        inv = 1.0f / len;
        dir->x = inv * dir->x;
        dir->y = inv * dir->y;
        dist = len;
    }
    ty = &tgt[1];
    T = dist / 0.26666668f;
    p = &obj->y;
    if (obj->y < *ty) {
        p = ty;
    }
    base = *p + h;
    fall = *ty - base;
    rise = base - obj->y;
    SolveQuadratic(rise + fall, (T * -2.0f) * rise, rise * (T * T), &r1, &r2);
    t = (r2 > 0.0f && r2 < T) ? r2 : r1;
    u = T - t;
    k = (fall + fall) / (u * u);
    a->v498 = k;
    a->v490 = -k * t;
    a->v4A0 = func_1EB278(ceilf(T));
    func_18EBB0(obj, obj->kind, 14);
}
