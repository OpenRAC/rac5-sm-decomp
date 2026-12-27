/* RAC5 role
 * Symbol: func_00A150
 * Name: StepCameraToTarget
 * Kind: descriptive
 * Subsystem: Camera / Transitions
 * Confidence: high
 * Behavior: Builds the setup matrix from the target quaternion and copies
 *   the target position and the three target angles into the running springs.
 *   The position then moves one damped step toward its target and stops
 *   exactly there when the remaining distance is not positive. When flag 0x200
 *   is set, the three angles jump to their targets with zero velocity.
 *   Otherwise each angle makes one damped step, the first one with wrapping at
 *   plus and minus pi.
 * Evidence: D_002083D4 is the camera record that other camera functions of
 *   the level use, and func_12EE00 converts a quaternion to a matrix. Which
 *   rotation each angle controls is not known from this function.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x00A198
 */

/* LEVEL_04.REL:0x00A198 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Quat {
    float x, y, z, w;
} Quat;

typedef struct Mat3 {
    float m[9];
} Mat3;

typedef struct PositionSpring {
    Vec3 current_00;
    float velocity_0C;
    Vec3 target_10;
} PositionSpring;

typedef struct AngleSpring {
    float current_00;
    float velocity_04;
    float target_08;
} AngleSpring;

typedef struct Camera {
    char pad_00[0x40];
    unsigned long flags_40;
    char pad_48[0xE8 - 0x48];
    Mat3 setup_E8;
    PositionSpring position_10C;
    AngleSpring angles_128[3];
    char pad_14C[0x380 - 0x14C];
    Quat setup_target_380;
    Vec3 position_target_390;
    float angle_targets_39C[3];
} Camera;

extern Camera *D_002083D4[1];
extern const float D_00246334;
extern const float D_00246338;
extern const float D_0024633C;
extern const float D_00246340;
extern void func_12EE00(Mat3 *out, const Quat *in);
extern float sqrtf(float x);

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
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

static __inline__ void Snap(AngleSpring *spring)
{
    spring->current_00 = spring->target_08;
    spring->velocity_04 = 0.0f;
}

static __inline__ unsigned char SnapsAngles(Camera *camera)
{
    return camera->flags_40 >> 9;
}

void func_00A150(void)
{
    func_12EE00(&D_002083D4[0]->setup_E8, &D_002083D4[0]->setup_target_380);
    D_002083D4[0]->position_10C.target_10 = D_002083D4[0]->position_target_390;
    D_002083D4[0]->angles_128[0].target_08 = D_002083D4[0]->angle_targets_39C[0];
    D_002083D4[0]->angles_128[1].target_08 = D_002083D4[0]->angle_targets_39C[1];
    D_002083D4[0]->angles_128[2].target_08 = D_002083D4[0]->angle_targets_39C[2];
    StepPosition(&D_002083D4[0]->position_10C.current_00, &D_002083D4[0]->position_10C.velocity_0C, &D_002083D4[0]->position_10C.target_10, D_00246334, 2.0f);
    if (SnapsAngles(D_002083D4[0]) & 1) {
        Snap(&D_002083D4[0]->angles_128[0]);
        Snap(&D_002083D4[0]->angles_128[1]);
        Snap(&D_002083D4[0]->angles_128[2]);
    } else {
        StepAngle(&D_002083D4[0]->angles_128[0], &D_002083D4[0]->angles_128[0].velocity_04, D_00246338, 1.4f);
        StepValue(&D_002083D4[0]->angles_128[1].current_00, &D_002083D4[0]->angles_128[1].velocity_04, D_002083D4[0]->angles_128[1].target_08, D_0024633C, (2.0f * STEP));
        StepValue(&D_002083D4[0]->angles_128[2].current_00, &D_002083D4[0]->angles_128[2].velocity_04, D_002083D4[0]->angles_128[2].target_08, D_00246340, (30.0f * (1.0f / 25)));
    }
}
