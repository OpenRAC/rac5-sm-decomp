/* RAC5 role
 * Symbol: func_1A6E30
 * Name: PlaceAttachedObject
 * Kind: inferred
 * Subsystem: Quodrona / Attached object
 * Confidence: medium
 * Behavior: Copies the transform of the object's carrier when it has one,
 *   then turns the object toward a target point. The stored angle is set
 *   directly on the first call or when it was invalid. Otherwise it changes by
 *   the wrapped difference, in mode 1 or 2 with a dead zone of 20 degrees on
 *   one side. The object is moved by a fixed offset turned by that angle and
 *   scaled by the distance to the target, and its height comes from the state.
 * Evidence: func_019968 returns the point whose direction gives angle
 *   through atan2f, 0.34906587f is 20 degrees, func_122328 builds a rotation
 *   from the stored angle, and D_00220E28 is scaled by length before
 *   func_123AF8 rotates it. What the object and its carrier are is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1A6E30; one complete USA placement
 */

/* LEVEL_10.REL:0x1A6E30 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Transform;

typedef struct {
    Vec3 row[3];
} Mat3;

typedef struct {
    Transform *carrier;
    char pad_04[0x80];
    float angle;
    float pad_88;
    float height;
} State;

typedef struct {
    Transform transform;
    char pad_40[0x18];
    State *state;
} Object;

extern Vec3 D_00220E28;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern Vec3 *func_019968(void);
extern void func_122328(Mat3 *out, float angle);
extern void func_123AF8(Vec3 *out, Mat3 *m, Vec3 *v);

static __inline__ void SetTransform(Transform *out, Transform *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->right.x = m->right.x;
    out->right.y = m->right.y;
    out->right.z = m->right.z;
    out->right.w = m->right.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->position.x = m->position.x;
    out->position.y = m->position.y;
    out->position.z = m->position.z;
    out->position.w = m->position.w;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Scale(Vec3 *out, float s, Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Normalize(Vec3 *v)
{
    float lengthSq = LengthSq(v);
    float length;
    float s;

    if (lengthSq < 2.384185791015625e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    s = 1.0f / length;
    v->x *= s;
    v->y *= s;
    v->z *= s;
    return length;
}

static __inline__ float WrapAngle(float a)
{
    if (a < -3.1415927f) {
        a += 6.2831855f;
    } else if (a > 3.1415927f) {
        a -= 6.2831855f;
    }
    return a;
}

static __inline__ void WrapAngleInPlace(float *angle)
{
    if (*angle < -3.1415927f) {
        *angle += 6.2831855f;
    } else if (*angle > 3.1415927f) {
        *angle -= 6.2831855f;
    }
}

void func_1A6E30(Object *o, int mode)
{
    State *state = o->state;
    Vec3 d;
    Mat3 turn;
    float angle;
    float length;
    float delta;

    if (state->carrier != 0) {
        SetTransform(&o->transform, state->carrier);
    }
    Sub(&d, func_019968(), (Vec3 *)&o->transform.position);
    angle = atan2f(d.x, d.z);
    length = Normalize(&d);
    if (mode == 0) {
        state->angle = angle;
    } else if (state->angle > 3.1415927f) {
        state->angle = angle;
    } else {
        delta = angle - state->angle;
        WrapAngleInPlace(&delta);
        if (mode == 1) {
            if (delta > 0.0f) {
                if (delta > 0.34906587f) {
                    delta -= 0.34906587f;
                } else {
                    delta = 0.0f;
                }
            }
        } else if (mode == 2) {
            if (delta < 0.0f) {
                if (delta < -0.34906587f) {
                    delta += 0.34906587f;
                } else {
                    delta = 0.0f;
                }
            }
        }
        state->angle += delta;
        WrapAngleInPlace(&state->angle);
    }
    func_122328(&turn, state->angle);
    Scale(&d, length, &D_00220E28);
    func_123AF8(&d, &turn, &d);
    Add((Vec3 *)&o->transform.position, &d);
    o->transform.position.y = state->height;
}
