/* RAC5 role
 * Symbol: func_0FDCB8
 * Name: UpdateSwayTransform
 * Kind: descriptive
 * Subsystem: Camera / Sway
 * Confidence: medium
 * Behavior: Advances a sway of three axes and builds its transform. Each
 *   axis is a damped spring around a rest value. The offsets, scaled by a gain
 *   and the time, tilt a forward vector that is normalized, and a roll angle
 *   from its x part tilts the up hint. The result is an orthonormal basis with
 *   a zero position.
 * Evidence: func_0EBC60 builds the right and up vectors from a forward
 *   vector and a hint, and asinf and cosf give the roll. The record keeps
 *   offset, velocity and rest as three groups of three floats. What the
 *   transform is applied to is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0FDCB8, LEVEL_21.REL + 0x0FDCB8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0FDCB8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float gain;
    float rollScale;
    float stiffness;
    float damping;
} SwaySettings;

typedef struct {
    SwaySettings *settings;
    float offset[3];
    float velocity[3];
    float rest[3];
} Sway;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Transform;

extern float asinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0EBC60(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *hint);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Orient(Transform *transform, Vec3 *forward, Vec3 *hint)
{
    func_0EBC60(&transform->right, &transform->up, forward, hint);
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline float Length(const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    return Sqrt(square);
}

static inline void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static inline void Normalize(Vec3 *out, const Vec3 *in)
{
    float length = Length(in);
    float inverse = 1.0f / length;

    Scale(out, in, inverse);
}

void func_0FDCB8(Transform *transform, Sway *sway, float time)
{
    SwaySettings *settings = sway->settings;
    float stiffness = settings->stiffness;
    float damping = settings->damping;
    float gain;
    float angle;
    float cosine;
    float sine;
    Vec3 direction;
    Vec3 forward;
    Vec3 hint;
    int i;

    for (i = 0; i < 3; i++) {
        float *offset = &sway->offset[i];
        float rest = sway->rest[i];
        float distance = *offset - rest;
        float speed = (sway->velocity[i] + distance * stiffness) * damping;
        float target = speed + distance * damping;

        *offset = target + rest;
        sway->velocity[i] = speed - target * stiffness;
    }
    gain = settings->gain * time;
    Set(&direction, gain * sway->offset[0], gain * sway->offset[1], gain * sway->offset[2] + 1.0f);
    Normalize(&forward, &direction);
    angle = settings->rollScale * asinf(forward.x);
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    hint.x = sine;
    hint.y = cosine;
    hint.z = 0.0f;
    Orient(transform, &forward, &hint);
    Copy(&transform->forward, &forward);
    Set(&transform->position, 0.0f, 0.0f, 0.0f);
}
