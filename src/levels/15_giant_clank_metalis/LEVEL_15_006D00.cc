/* RAC5 role
 * Symbol: func_006D00
 * Name: UpdateCameraCollision
 * Kind: descriptive
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Finishes one step of the active camera. It finds the direction
 *   in which the eye moves, relative to the target when the target moves
 *   faster, and stores it. It then lets the collision test correct yaw, pitch,
 *   distance and offsets, keeps the corrections from working against the
 *   remaining rest values, damps those, and limits the way of the eye to 50
 *   units per step. When the test reports a blocked view, it sets the speed to
 *   15 and clears the timer. It returns the result of the collision test.
 * Evidence: D_00143EBC points to the active camera record. func_002120 gives
 *   the eye position and view direction, func_001910 the position on the orbit
 *   around the target, and func_0062F0 takes the collected yaw, pitch and
 *   distance and changes them. That it tests collisions is inferred from its
 *   input record and the blocked flag.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x006D00, LEVEL_21.REL + 0x006D00; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x006D00 */
extern "C" {
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Input {
    float side;
    float height;
    float yaw;
    float pitch;
    float distance;
    float timer;
    unsigned char blocked;
} Input;

typedef struct Camera {
    char pad_00[0x40];
    unsigned long flags;
    char pad_48[0xC];
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    float radius;
    char pad_7C[0x10];
    float height;
    char pad_90[0x10];
    float yaw;
    char pad_A4[0x10];
    float pitch;
    char pad_B8[0x14];
    float distance;
    float maxDistance;
    char pad_D4[4];
    float timer;
    float speed;
    char pad_E0[0x8C];
    Vec3 target;
    char pad_178[0x20];
    Vec3 lastTarget;
    Vec3 ground;
    char pad_1B0[0xBC];
    float turn;
    char pad_270[0x18];
    float offsetSide;
    float offsetHeight;
    char pad_290[0x1C];
    float yawRest;
    float pitchRest;
    float minDistance;
    char pad_2B8[0xA4];
    Vec3 view;
    Vec3 motion;
} Camera;

extern Camera *D_00143EBC[1];

extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_001910(Vec3 *out, const Vec3 *axes, const Vec3 *target, float yaw, float pitch, float radius, float height);
extern void func_002120(Vec3 *eye, Vec3 *direction, const Vec3 *target, float yaw, float pitch, float distance);
extern int func_0062F0(Input *input);

static __inline__ unsigned char GetFlag(unsigned long flags, int bit)
{
    return (unsigned char)(flags >> bit) & 1;
}

static __inline__ int MovesFreely(unsigned long flags)
{
    return GetFlag(flags, 2) && !GetFlag(flags, 6);
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float s)
{
    out->x = s * in->x;
    out->y = s * in->y;
    out->z = s * in->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Unwind(float a)
{
    if (a > 3.1415927f)
        a -= 6.2831855f;
    else if (a < -3.1415927f)
        a += 6.2831855f;
    return a;
}

static __inline__ float Max(float a, float b)
{
    return (a + b + fabsf(b - a)) * 0.5f;
}

static __inline__ float NoMoreThanZero(float a)
{
    return (a - fabsf(a)) * 0.5f;
}

static __inline__ float NoLessThanZero(float a)
{
    return (a + fabsf(a)) * 0.5f;
}

static __inline__ float Oppose(float step, float rest)
{
    if (step < 0.0f) {
        if (rest > 0.0f)
            return NoMoreThanZero(step + rest);
        return step;
    }
    if (rest < 0.0f)
        return NoLessThanZero(step + rest);
    return step;
}

static __inline__ void Reverse(Vec3 *out, const Vec3 *in, float squared)
{
    float minus = -1.0f;
    float scale = minus / Sqrt(squared);

    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void Fill(Input *input, const Camera *camera, float yaw, float pitch, float distance)
{
    input->side = camera->offsetSide;
    input->height = camera->offsetHeight;
    input->yaw = yaw;
    input->pitch = pitch;
    input->distance = distance;
    input->timer = camera->timer;
    input->blocked = 0;
}

static __inline__ float Ratio(float distance, float blended)
{
    return blended / distance;
}

static __inline__ void Orbit(Vec3 *out, const Vec3 *target, float yaw, float pitch, float distance, float height)
{
    float ratio = Ratio(D_00143EBC[0]->maxDistance, distance);

    func_001910(out, &D_00143EBC[0]->right, target, yaw, pitch, D_00143EBC[0]->radius * ratio, height * ratio);
}

int func_006D00(float previousYaw)
{
    Vec3 look;

    AddScaled(&look, &D_00143EBC[0]->target, &D_00143EBC[0]->up, 0.3f);
    {
        Vec3 eye;
        Vec3 direction;
        Vec3 before;
        Vec3 lastLook;
        Vec3 drift;
        Vec3 moved;
        float driftSquared;
        float movedSquared;

        func_002120(&eye, &direction, &look, D_00143EBC[0]->yaw, D_00143EBC[0]->pitch, D_00143EBC[0]->distance);
        Orbit(&before, &look, previousYaw, D_00143EBC[0]->pitch, D_00143EBC[0]->distance, D_00143EBC[0]->height - 0.3f);
        AddScaled(&lastLook, &D_00143EBC[0]->lastTarget, &D_00143EBC[0]->up, 0.3f);
        Subtract(&drift, &look, &lastLook);
        Subtract(&drift, &drift, &D_00143EBC[0]->ground);
        Subtract(&moved, &eye, &before);
        driftSquared = Dot(&drift, &drift);
        movedSquared = Dot(&moved, &moved);
        if (movedSquared < driftSquared) {
            if (driftSquared > 1.0000001e-06f)
                Reverse(&D_00143EBC[0]->motion, &drift, driftSquared);
        } else {
            if (movedSquared > 1.0000001e-06f)
                Reverse(&D_00143EBC[0]->motion, &moved, movedSquared);
        }
        if (!MovesFreely(D_00143EBC[0]->flags))
            Scale(&D_00143EBC[0]->motion, &D_00143EBC[0]->up, Dot(&D_00143EBC[0]->motion, &D_00143EBC[0]->up));
        D_00143EBC[0]->view = direction;
    }
    {
        Input input;
        Vec3 from;
        Vec3 to;
        Vec3 delta;
        float yaw;
        float pitch;
        float distance;
        float yawStep;
        float pitchStep;
        float turned;
        float turn;
        float height;
        float squared;
        int result;

        yaw = D_00143EBC[0]->yaw;
        pitch = D_00143EBC[0]->pitch;
        distance = D_00143EBC[0]->distance;
        Fill(&input, D_00143EBC[0], yaw, pitch, distance);
        result = func_0062F0(&input);

        yawStep = Oppose(Unwind(input.yaw - yaw), D_00143EBC[0]->yawRest);
        D_00143EBC[0]->yawRest = (D_00143EBC[0]->yawRest + yawStep) * 0.8f;
        input.yaw = yaw + yawStep;
        pitchStep = Oppose(input.pitch - pitch, D_00143EBC[0]->pitchRest);
        D_00143EBC[0]->pitchRest = (D_00143EBC[0]->pitchRest + pitchStep) * 0.8f;
        input.pitch = pitch + pitchStep;

        turned = Unwind(input.yaw - yaw);
        turn = D_00143EBC[0]->turn;
        D_00143EBC[0]->yaw -= turn;
        turn = Oppose(turn, turned);
        D_00143EBC[0]->yaw += turn;

        height = D_00143EBC[0]->height - 0.3f;
        Orbit(&from, &look, D_00143EBC[0]->yaw, D_00143EBC[0]->pitch, D_00143EBC[0]->distance, height);
        Orbit(&to, &look, input.yaw, input.pitch, input.distance, height);
        Subtract(&delta, &to, &from);
        squared = Dot(&delta, &delta);
        if (squared > 2500.0005f) {
            float length = Sqrt(squared);
            float scale = 50.000004f / length;

            input.yaw = Unwind(D_00143EBC[0]->yaw + Unwind(input.yaw - D_00143EBC[0]->yaw) * scale);
            input.pitch = (input.pitch - D_00143EBC[0]->pitch) * scale + D_00143EBC[0]->pitch;
            input.distance = (input.distance - D_00143EBC[0]->distance) * scale + D_00143EBC[0]->distance;
        }
        D_00143EBC[0]->offsetSide = input.side;
        D_00143EBC[0]->offsetHeight = input.height;
        D_00143EBC[0]->yaw = input.yaw;
        D_00143EBC[0]->pitch = input.pitch;
        D_00143EBC[0]->distance = Max(input.distance, D_00143EBC[0]->minDistance);
        D_00143EBC[0]->timer = input.timer;
        if (input.blocked) {
            D_00143EBC[0]->speed = 15.0f;
            D_00143EBC[0]->timer = 0.0f;
        }
        return result;
    }
}

}
