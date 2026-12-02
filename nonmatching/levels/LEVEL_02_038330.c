/* Rykan V, pinned: 1084/1144 bytes, first difference +0x0.
 * Recover the branch-specific spring and matrix temporaries and the per-module local call bindings.
 */

typedef struct {
    float value[16];
} Transform;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x1C];
    float axis[3];
    float angle;
    Vec3 position;
    Vec3 velocity;
    float targetAngle;
    float angularVelocity;
    char pad4c[5];
    unsigned char enabled;
} State;

typedef struct {
    float stiffness, damping, limit;
} Spring;

extern float D_00203F1C;
extern Vec3 D_0022CE08;
extern Spring D_00222B48;
extern void func_12A328(void *rotation, float *axis, float angle);
extern void func_12BD50(float *out, float *transform, float *rotation);

static inline Vec3 Cross(Vec3 a, Vec3 b)
{
    Vec3 result;
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
    return result;
}

int func_038330(Transform *object, State *state)
{
    float *matrix = object->value;
    Vec3 across, up, forward;
    float length;
    float inverse;
    float target;
    float stiffness = D_00222B48.stiffness;
    float damping = D_00222B48.damping;
    float limit = D_00222B48.limit;
    float rotation[9];
    int steps[2];
    int count;

    if (!state->enabled)
        return 0;

    if (0.10000001f < state->velocity.y) {
        target = state->targetAngle;
    } else {
        if (__builtin_fabsf(matrix[5] - 1.0f) <= 0.02f) {
            if (matrix[5] == 1.0f)
                return 0;
            up = D_0022CE08;
            matrix[4] = up.x;
            matrix[5] = up.y;
            matrix[6] = up.z;
            across.x = matrix[0];
            across.y = matrix[1];
            across.z = matrix[2];
            forward = Cross(across, up);
            length = forward.x * forward.x + forward.y * forward.y + forward.z * forward.z;
            if (!(length < 2.3841858e-7f)) {
                inverse = 1.0f / __builtin_sqrtf(length);
                forward.x *= inverse;
                forward.y *= inverse;
                forward.z *= inverse;
            }
            matrix[8] = forward.x;
            matrix[9] = forward.y;
            matrix[10] = forward.z;
            across = Cross(up, forward);
            matrix[0] = across.x;
            matrix[1] = across.y;
            matrix[2] = across.z;
            matrix[12] = state->position.x;
            matrix[13] = state->position.y;
            matrix[14] = state->position.z;
            return 1;
        }
        target = state->targetAngle * 0.33f;
    }

    steps[1] = 2;
    steps[0] = (int)(D_00203F1C * 59.998802f);
    count = steps[steps[0] > 1];
    if (count > 0) {
        do {
            float velocity = (target - state->angle) * stiffness - state->angularVelocity * damping;
            state->angularVelocity = velocity;
            if (limit < velocity)
                state->angularVelocity = limit;
            else if (velocity < -limit)
                state->angularVelocity = -limit;
            state->angle += state->angularVelocity;
            --count;
        } while (count != 0);
    }
    func_12A328(rotation, state->axis, state->angle);
    func_12BD50(matrix, matrix, rotation);
    matrix[12] = state->position.x + matrix[4] * -0.196f;
    matrix[13] = state->position.y + matrix[5] * -0.196f;
    matrix[14] = state->position.z + matrix[6] * -0.196f;
    return 1;
}
