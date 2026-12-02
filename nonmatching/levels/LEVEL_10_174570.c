/* USA LEVEL_10.REL at 0x174570. gnu-ee-trial-divpad linked 1680/1688 bytes.
 * 371 differing words. First difference +0x44.
 * Compare wrapped angles and the separate damping steps with the player-state initialization controls.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Row;
typedef struct { Row right, up, forward, position; } Transform;
typedef struct { Vec3 right, up, forward; } Matrix3;
typedef struct {
    char pad00[0x1B4];
    Vec3 displacement;
} Body;
typedef struct {
    Transform *transform;
    Body *body;
    Matrix3 basis;
    char pad2C[0x50];
    float input;
    char pad80[8];
    float requested_heading;
    float speed;
    float speed_change;
    float target_speed;
    float heading;
    float heading_change;
    float target_heading;
    float previous_speed;
    float requested_speed;
    float speed_coupling;
    float speed_damping;
    float facing_limit;
    float heading_coupling;
    float heading_damping;
    Vec3 vertical;
    Vec3 displacement;
    float vertical_rate;
    float lateral_memory;
} Sub;

extern float cosf(float angle);
extern float sqrtf(float value);
extern float D_0039F1F8;
extern void func_123AF8(Vec3 *out, const Matrix3 *matrix, const Vec3 *vector);
extern void func_124B90(Vec3 *out, const Matrix3 *matrix, const Vec3 *vector, int mode);
extern void func_124EF8(Vec3 *right, Vec3 *up, Vec3 *forward,
                        const Vec3 *reference, const Vec3 *fallback);

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

static __inline__ float Limit(float value, float low, float high)
{
    float raised = (value - low) + __builtin_fabsf(value + low);
    return ((raised + high) - __builtin_fabsf(high - raised)) * 0.25f;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *vector, float scale)
{
    out->x += vector->x * scale;
    out->y += vector->y * scale;
    out->z += vector->z * scale;
}

static __inline__ void Add(Vec3 *out, const Vec3 *vector)
{
    out->x += vector->x;
    out->y += vector->y;
    out->z += vector->z;
}

void func_174570(Sub *sub)
{
    float speed_delta, speed_impulse, speed_step;
    float heading_delta, heading_impulse, heading_step;
    float angle, sine, cosine, vertical_step, vertical_speed, lateral2;
    Vec3 direction, forward, local;
    Transform *transform;

    if (sub->input > 0.00009999999747378752f) {
        float delta;
        sub->target_speed = sub->previous_speed +
                            (sub->requested_speed - sub->previous_speed) * sub->input;
        delta = WrapAngle(sub->requested_heading - sub->target_heading);
        sub->target_heading = WrapAngle(sub->target_heading +
                               Limit(delta, sub->facing_limit, sub->facing_limit * 2.0f));
    } else {
        sub->target_speed = 0.0f;
    }

    speed_delta = sub->speed - sub->target_speed;
    speed_impulse = sub->speed_change + speed_delta * sub->speed_coupling;
    speed_step = speed_impulse * sub->speed_damping + speed_delta * sub->speed_damping;
    sub->speed = speed_step + sub->target_speed;
    sub->speed_change = speed_impulse * sub->speed_damping - speed_step * sub->speed_coupling;

    heading_delta = WrapAngle(sub->heading - sub->target_heading);
    heading_impulse = sub->heading_change + heading_delta * sub->heading_coupling;
    heading_step = heading_impulse * sub->heading_damping +
                   heading_delta * sub->heading_damping;
    sub->heading_change = heading_impulse * sub->heading_damping -
                          heading_step * sub->heading_coupling;
    sub->heading = WrapAngle(heading_step + sub->target_heading);

    angle = sub->heading;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    direction.x = cosine;
    direction.y = 0.0f;
    direction.z = sine;
    func_123AF8(&forward, &sub->basis, &direction);
    transform = sub->transform;
    func_124EF8(&transform->right.xyz, &transform->up.xyz, &forward,
                &sub->basis.up, &sub->basis.right);
    transform->forward.xyz.x = forward.x;
    transform->forward.xyz.y = forward.y;
    transform->forward.xyz.z = forward.z;

    sub->vertical_rate = Limit(sub->vertical_rate - 0.0009259260259568691f,
                               0.0f, 0.08888889849185944f);
    vertical_step = sub->vertical_rate - 0.03333333507180214f;
    AddScaled(&sub->vertical, &sub->basis.up, vertical_step);
    vertical_speed = sub->vertical.x * sub->basis.up.x +
                     sub->vertical.y * sub->basis.up.y +
                     sub->vertical.z * sub->basis.up.z;
    if (vertical_speed < -1.6666667461395264f) {
        float correction = -vertical_speed < -1.6666667461395264f ? 1.0f : 0.0f;
        AddScaled(&sub->vertical, &sub->basis.up, correction);
    }

    func_124B90(&local, &sub->basis, &sub->vertical, 0);
    lateral2 = local.x * local.x + local.z * local.z;
    if (lateral2 > 9.99999905104687e-9f) {
        float length = sqrtf(lateral2);
        float drag = D_0039F1F8;
        float memory = (sub->lateral_memory + length * 0.5f) * drag;
        float force = memory + length * drag;
        float scale = force / length;
        sub->lateral_memory = memory - force * 0.5f;
        local.x *= scale;
        local.z *= scale;
    } else {
        local.x = 0.0f;
        local.z = 0.0f;
    }
    func_123AF8(&sub->vertical, &sub->basis, &local);
    AddScaled(&sub->displacement, &sub->transform->forward.xyz, sub->speed);
    Add(&sub->displacement, &sub->vertical);
    Add(&sub->transform->position.xyz, &sub->displacement);
    sub->body->displacement.x = sub->displacement.x;
    sub->body->displacement.y = sub->displacement.y;
    sub->body->displacement.z = sub->displacement.z;
}
