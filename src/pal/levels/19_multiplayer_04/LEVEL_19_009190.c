/* RAC5 role
 * Symbol: func_009190
 * Name: UpdateSecondaryCameraPose
 * Kind: descriptive
 * Subsystem: Camera / Follow
 * Confidence: medium
 * Behavior: Springs the second pose of the active camera (focus point, yaw,
 *   pitch and distance) toward its target values after adding the change of
 *   the current pose, or copies the three angle targets when bit 9 of the
 *   camera flags is set. When func_005AB8 allows it, it moves the eye point
 *   from the old to the new orbit position in steps of 0.9 radius and keeps it
 *   out of the geometry, pushes it away from nearby surfaces through a damped
 *   spring, narrows a blend value when geometry is close, and writes the
 *   reached yaw, pitch and distance back into the pose.
 * Evidence: The record at D_0019BE5C and the spring steps agree with
 *   LEVEL_01_00A320, which moves the first pose of the same camera.
 *   func_001D00 turns two angles and a length into a point and func_001E00
 *   does the reverse; func_01D7F0, func_01D560 and func_020448 are the
 *   accepted collision tests. func_000E08 stores two floats of another record;
 *   what the blend value controls is not known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x009198
 */

/* LEVEL_19.REL:0x009198 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    Vec3 row[3];
} Mat3;

typedef struct {
    Vec4 point;
    Vec4 move;
    Vec4 offset;
    Vec4 direction;
} Contact;

typedef struct {
    Vec3 current_00;
    float velocity_0C;
    Vec3 target_10;
} PositionSpring;

typedef struct {
    float current_00;
    float velocity_04;
    float target_08;
} AngleSpring;

typedef struct {
    char pad_00[0x40];
    unsigned long flags_40;
    char pad_48[0x88];
    float distance_D0;
    char pad_D4[0x1BC];
    float inner_290;
    float outer_294;
    char pad_298[0x34];
    Mat3 frame_2CC;
    PositionSpring position_2F0;
    AngleSpring angles_30C[3];
    Vec3 push_speed_330;
    float radius_33C;
    float wide_radius_340;
    float near_344;
    float far_348;
    float near_value_34C;
    float far_value_350;
    char pad_354[0x2C];
    Vec4 frame_target_380;
    Vec3 position_target_390;
    float angle_targets_39C[3];
    char pad_3A8[0x18];
    Vec3 position_change_3C0;
    float angle_changes_3CC[3];
} Camera;

extern Camera *D_0019BE5C[1];
extern const float D_001DA9DC;
extern const float D_001DA9E0;
extern const float D_001DA9E4;
extern const float D_001DA9E8;
extern const float D_001DA9EC;

extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);
extern float func_000DF8(void);
extern void func_000E08(float near, float far);
extern void func_001D00(Vec3 *out, Mat3 *matrix, Vec3 *base, float yaw, float pitch, float length);

extern void func_001E00(Vec3 *point, Mat3 *matrix, Vec3 *base, float *yaw, float *pitch, float *length);
extern unsigned char func_005AB8(void);
extern float func_01D560(Vec3 *hit, Vec3 *buffer, Vec3 *from, float step, int mask, int value, int excluded);
extern int func_01D7F0(float *out, float *point, float *move, float *offset, float *distance, float *direction, float *from, int mask, float radius, int value, int excluded);
extern int func_020448(Vec3 *out, Vec3 *position, int mask, int value, int excluded, float radius);
extern void func_102880(Mat3 *out, Vec4 *rotation);
extern void func_105358(Mat3 *out, Mat3 *in, int flag);
extern void func_105648(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *world_up, Vec3 *alternate);

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void Scale(Vec3 *out, Vec3 *a, float k)
{
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, float k)
{
    out->x += a->x * k;
    out->y += a->y * k;
    out->z += a->z * k;
}

static __inline__ void Negate(Vec3 *out, Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Clear(Vec3 *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
}

static __inline__ void Copy(Vec3 *out, Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void SetAxes(Mat3 *axes, Vec3 *forward, Mat3 *frame)
{
    func_105648(&axes->row[0], &axes->row[1], forward, &frame->row[1], &frame->row[0]);
    Copy(&axes->row[2], forward);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float Magnitude(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    return Sqrt(square);
}

static __inline__ float ClampSymmetric(float value, float limit)
{
    float sum = value - limit + fabsf(value + limit);

    return (sum + limit * 2.0f - fabsf(limit * 2.0f - sum)) * 0.25f;
}

static __inline__ float Positive(float value)
{
    return (value + fabsf(value)) * 0.5f;
}

static __inline__ float Negative(float value)
{
    return (value - fabsf(value)) * 0.5f;
}

static __inline__ float StepSpring(float *velocity, float distance, float gain, float damping)
{
    float speed = (*velocity + distance * damping) * gain;
    float left = speed + distance * gain;

    *velocity = speed - left * damping;
    return left;
}

static __inline__ void StepPosition(Vec3 *current, float *velocity, Vec3 *target, float gain, float damping)
{
    float tx = target->x;
    float ty = target->y;
    float tz = target->z;
    float dx = current->x - tx;
    float dy = current->y - ty;
    float dz = current->z - tz;
    float square = dx * dx + dy * dy + dz * dz;
    float distance = sqrtf(square);
    float left = StepSpring(velocity, distance, gain, damping);

    if (left <= 0.0f) {
        *velocity = 0.0f;
        current->x = tx;
        current->y = ty;
        current->z = tz;
    } else {
        float ratio = left / distance;

        current->x = tx + dx * ratio;
        current->y = ty + dy * ratio;
        current->z = tz + dz * ratio;
    }
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > 3.1415927f)
        angle -= 6.2831855f;
    else if (angle < -3.1415927f)
        angle += 6.2831855f;
    return angle;
}

static __inline__ void StepAngle(AngleSpring *spring, float *velocity, float gain, float damping)
{
    float target = spring->target_08;
    float left = StepSpring(velocity, WrapAngle(spring->current_00 - target), gain, damping);

    spring->current_00 = WrapAngle(left + target);
}

static __inline__ void StepValue(float *current, float *velocity, float target, float gain, float damping)
{
    float distance = *current - target;

    *current = StepSpring(velocity, distance, gain, damping) + target;
}

static __inline__ void StepToZero(float *current, float *velocity, float gain, float damping)
{
    float distance = *current;
    float speed = (*velocity + distance * damping) * gain;
    float left = speed + distance * gain;

    *current = left;
    *velocity = speed - left * damping;
}

static __inline__ void Snap(AngleSpring *spring)
{
    spring->current_00 = spring->target_08;
    spring->velocity_04 = 0.0f;
}

static __inline__ unsigned char SnapsAngles(Camera *camera)
{
    return camera->flags_40 >> 9;
}

static __inline__ void ClearPlanes(Vec4 *plane, Vec4 *end)
{
    for (; plane != end; plane++)
        plane->w = 1e30f;
}

/* Reduces a speed that points against the correction, without changing its sign. */
static __inline__ float Brake(float speed, float change)
{
    if (speed < 0.0f) {
        if (change > 0.0f)
            return Negative(speed + change);
    } else if (change < 0.0f) {
        return Positive(speed + change);
    }
    return speed;
}

void func_009190(void)
{
    Vec3 point;
    Vec3 eye;
    Vec3 delta;
    float distance;

    func_001D00(&point, &D_0019BE5C[0]->frame_2CC, &D_0019BE5C[0]->position_2F0.current_00,
                D_0019BE5C[0]->angles_30C[0].current_00, D_0019BE5C[0]->angles_30C[1].current_00,
                D_0019BE5C[0]->angles_30C[2].current_00);
    func_102880(&D_0019BE5C[0]->frame_2CC, &D_0019BE5C[0]->frame_target_380);
    D_0019BE5C[0]->position_2F0.target_10 = D_0019BE5C[0]->position_target_390;
    D_0019BE5C[0]->angles_30C[0].target_08 = D_0019BE5C[0]->angle_targets_39C[0];
    D_0019BE5C[0]->angles_30C[1].target_08 = D_0019BE5C[0]->angle_targets_39C[1];
    D_0019BE5C[0]->angles_30C[2].target_08 = D_0019BE5C[0]->angle_targets_39C[2];
    D_0019BE5C[0]->position_2F0.current_00.x += D_0019BE5C[0]->position_change_3C0.x;
    D_0019BE5C[0]->position_2F0.current_00.y += D_0019BE5C[0]->position_change_3C0.y;
    D_0019BE5C[0]->position_2F0.current_00.z += D_0019BE5C[0]->position_change_3C0.z;
    D_0019BE5C[0]->angles_30C[0].current_00 += D_0019BE5C[0]->angle_changes_3CC[0];
    D_0019BE5C[0]->angles_30C[1].current_00 = ClampSymmetric(D_0019BE5C[0]->angles_30C[1].current_00 + D_0019BE5C[0]->angle_changes_3CC[1], 1.5207964f);
    D_0019BE5C[0]->angles_30C[2].current_00 += D_0019BE5C[0]->angle_changes_3CC[2];
    StepPosition(&D_0019BE5C[0]->position_2F0.current_00, &D_0019BE5C[0]->position_2F0.velocity_0C, &D_0019BE5C[0]->position_2F0.target_10, D_001DA9DC, 2.0f);
    if (SnapsAngles(D_0019BE5C[0]) & 1) {
        Snap(&D_0019BE5C[0]->angles_30C[0]);
        Snap(&D_0019BE5C[0]->angles_30C[1]);
        Snap(&D_0019BE5C[0]->angles_30C[2]);
    } else {
        StepAngle(&D_0019BE5C[0]->angles_30C[0], &D_0019BE5C[0]->angles_30C[0].velocity_04, D_001DA9E0, 1.4f);
        StepValue(&D_0019BE5C[0]->angles_30C[1].current_00, &D_0019BE5C[0]->angles_30C[1].velocity_04, D_0019BE5C[0]->angles_30C[1].target_08, D_001DA9E4, (2.0f * STEP));
        StepValue(&D_0019BE5C[0]->angles_30C[2].current_00, &D_0019BE5C[0]->angles_30C[2].velocity_04, D_0019BE5C[0]->angles_30C[2].target_08, D_001DA9E8, (30.0f * (1.0f / 25)));
    }
    if (!func_005AB8()) {
        Clear(&D_0019BE5C[0]->push_speed_330);
        return;
    }
    func_001D00(&eye, &D_0019BE5C[0]->frame_2CC, &D_0019BE5C[0]->position_2F0.current_00,
                D_0019BE5C[0]->angles_30C[0].current_00, D_0019BE5C[0]->angles_30C[1].current_00,
                D_0019BE5C[0]->angles_30C[2].current_00);
    Subtract(&delta, &eye, &point);
    distance = Length(&delta);
    {
        float stride = D_0019BE5C[0]->radius_33C * 0.9f;
        Vec3 step;

        if (stride > 0.1f) {
            float count = floorf(distance / stride) + 1.0f;
            float part = 1.0f / count;
            int steps = (int)count;
            int i;

            Scale(&step, &delta, part);
            eye = point;
            for (i = 0; i < steps; i++) {
                Contact contact;
                float reached;

                Add(&eye, &step);
                func_01D7F0(&eye.x, &contact.point.x, &contact.move.x, &contact.offset.x, &reached, &contact.direction.x, &eye.x,
                            0x1020, D_0019BE5C[0]->radius_33C, 0, 0x10);
            }
        }
    }
    {
        Vec3 look;
        Vec3 forward;
        Mat3 axes;
        struct {
            Vec4 head;
            Vec4 planes[6];
        } box;
        Mat3 inverse;
        Vec3 push;
        float scale;
        float ratio;
        float pushed;
        float distance;
        float yaw;
        float pitch;
        float reach;
        float turn;
        float tilt;
        float slide;

        ClearPlanes(box.planes, box.planes + 6);
        Subtract(&look, &D_0019BE5C[0]->position_2F0.current_00, &eye);
        scale = 1.0f / Magnitude(&look);
        Scale(&forward, &look, scale);
        SetAxes(&axes, &forward, &D_0019BE5C[0]->frame_2CC);
        func_105358(&inverse, &axes, 0);
        ratio = D_0019BE5C[0]->inner_290 / D_0019BE5C[0]->outer_294;
        ratio += (1.0f - ratio) * (D_0019BE5C[0]->angles_30C[2].current_00 / D_0019BE5C[0]->distance_D0);
        if (func_020448(&push, &eye, 0x1020, 0, 0x10, D_0019BE5C[0]->wide_radius_340 * ratio))
            pushed = Length(&push);
        else
            pushed = 0.0f;
        if (pushed > 0.00048828125f) {
            float over = pushed - (D_0019BE5C[0]->wide_radius_340 - D_0019BE5C[0]->radius_33C);
            Vec3 before;
            Vec3 after;
            Vec3 change;
            int i;

            if (over > 0.0f)
                AddScaled(&eye, &push, over / pushed);
            Negate(&before, &push);
            after = before;
            for (i = 0; i < 3; i++)
                StepToZero(&after.x + i, &D_0019BE5C[0]->push_speed_330.x + i, D_001DA9EC, (0.6666667f * STEP));
            Subtract(&change, &after, &before);
            Add(&eye, &change);
        }
        distance = func_01D560(&look, &forward, &eye, D_0019BE5C[0]->far_348, 0x20, 0, 0x10);
        if (distance < D_0019BE5C[0]->far_348) {
            float t = Positive((distance - D_0019BE5C[0]->near_344) * (1.0f / (D_0019BE5C[0]->far_348 - D_0019BE5C[0]->near_344)));

            func_000E08(D_0019BE5C[0]->far_value_350 + (D_0019BE5C[0]->near_value_34C - D_0019BE5C[0]->far_value_350) * t, func_000DF8());
        }
        func_001E00(&eye, &D_0019BE5C[0]->frame_2CC, &D_0019BE5C[0]->position_2F0.current_00, &yaw, &pitch, &reach);
        pitch = ClampSymmetric(pitch, 1.4922565f);
        turn = WrapAngle(yaw - D_0019BE5C[0]->angles_30C[0].current_00);
        tilt = pitch - D_0019BE5C[0]->angles_30C[1].current_00;
        slide = reach - D_0019BE5C[0]->angles_30C[2].current_00;
        D_0019BE5C[0]->angles_30C[0].velocity_04 = Brake(D_0019BE5C[0]->angles_30C[0].velocity_04, turn);
        D_0019BE5C[0]->angles_30C[1].velocity_04 = Brake(D_0019BE5C[0]->angles_30C[1].velocity_04, tilt);
        D_0019BE5C[0]->angles_30C[2].velocity_04 = Brake(D_0019BE5C[0]->angles_30C[2].velocity_04, slide);
        D_0019BE5C[0]->angles_30C[0].current_00 = WrapAngle(D_0019BE5C[0]->angles_30C[0].current_00 + turn);
        D_0019BE5C[0]->angles_30C[1].current_00 += tilt;
        D_0019BE5C[0]->angles_30C[2].current_00 += slide;
    }
}
