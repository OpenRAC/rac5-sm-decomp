/* RAC5 role
 * Symbol: func_135DE8
 * Name: PointShipAtTarget
 * Kind: descriptive
 * Subsystem: Giant Clank / Flying ship
 * Confidence: medium
 * Behavior: Rebuilds the transform of the flying ship from a target point.
 *   It stores the point, turns the direction to it, seen from a pivot of the
 *   reference frame, into yaw and pitch with the yaw reduced to three
 *   quarters, and applies this rotation to the reference frame at the
 *   transformed point. It then tilts the result by the two stored tilt values
 *   and also stores the transformed point in D_002ECBA8.
 * Evidence: func_0EABF0 and func_0EB788 transform a point and a direction,
 *   func_0EB1F8 returns yaw and pitch of a direction, func_0EB068 builds a
 *   rotation and func_0EC3A0 multiplies two transforms. The accepted caller
 *   LEVEL_15:0x136A88, UpdateShipSteering, drives the two tilt values at 0x108
 *   and 0x114 of D_002F4F88 with springs and passes the new point. An unused
 *   local of 16 bytes keeps the frame layout; no instruction touches it.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x135DE8, LEVEL_21.REL + 0x135DE8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x135DE8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct {
    char pad_00[0x60];
    Vec3 pivot;
} Frame;

typedef struct {
    char pad_000[0x84];
    Vec3 target;
    char pad_090[0xC];
    Transform aim;
    char pad_0CC[0x3C];
    float tiltX;
    char pad_10C[8];
    float tiltY;
} AimState;

extern Frame D_002F3D68;
extern AimState D_002F4F88;
extern Vec3 D_0016C618;
extern Vec3 D_002ECBA8;

extern float sqrtf(float x);
extern float asinf(float x);
extern float cosf(float x);
extern void func_0EABF0(Vec3 *out, Frame *m, Vec3 *v);
extern void func_0EB788(Vec3 *out, Frame *m, Vec3 *v, int flag);
extern void func_0EB1F8(float *yaw, float *pitch, Vec3 *dir);
extern void func_0EB068(Transform *out, float yaw, float pitch);
extern void func_0EC7A8(Transform *out, Transform *a, Frame *b);
extern void func_0EBC60(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference);
extern void func_0EC3A0(Transform *out, Transform *a, Transform *b);

static __inline__ void SetVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void SetXYZ(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(Vec3 *out, float s, Vec3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void NormalizeOr(Vec3 *out, Vec3 *v, Vec3 *fallback)
{
    float lengthSq = LengthSq(v);

    if (lengthSq < 2.384185791015625e-07f) {
        SetVec(out, fallback);
    } else {
        Scale(out, 1.0f / sqrtf(lengthSq), v);
    }
}

static __inline__ float SinFromCos(float angle, float c)
{
    float sinSq = 1.0f - c * c;
    float s = sqrtf(sinSq);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void MakeBasis(Transform *out, Vec3 *forward, Vec3 *up)
{
    func_0EBC60(&out->axis[0], &out->axis[1], forward, up);
    SetVec(&out->axis[2], forward);
    SetXYZ(&out->position, 0.0f, 0.0f, 0.0f);
}

void func_135DE8(Vec3 *target)
{
    Frame *frame = &D_002F3D68;
    Transform *aim = &D_002F4F88.aim;
    Vec3 *pivot;
    AimState *state;
    Vec3 world;
    Vec3 offset;
    Vec3 spare; /* unused; the retail frame reserves these 16 bytes */
    Vec3 local;
    Vec3 dir;
    Transform turn;
    Vec3 tilt;
    Vec3 forward;
    Transform lens;
    Vec3 up;
    float yaw;
    float pitch;
    float angle;
    float c;

    D_002F4F88.target = *target;
    pivot = &frame->pivot;
    func_0EABF0(&world, frame, target);
    Sub(&offset, &world, pivot);
    func_0EB788(&local, frame, &offset, 0);
    NormalizeOr(&dir, &local, &D_0016C618);
    func_0EB1F8(&yaw, &pitch, &dir);
    yaw *= 0.75f;
    func_0EB068(&turn, yaw, pitch);
    func_0EC7A8(aim, &turn, frame);
    aim->position = world;
    state = &D_002F4F88;
    SetXYZ(&tilt, state->tiltX, state->tiltY, 1.0f);
    Scale(&forward, 1.0f / sqrtf(LengthSq(&tilt)), &tilt);
    angle = asinf(forward.x);
    c = cosf(angle);
    SetXYZ(&up, SinFromCos(angle, c), c, 0.0f);
    MakeBasis(&lens, &forward, &up);
    func_0EC3A0(aim, &lens, aim);
    D_002ECBA8 = world;
}
