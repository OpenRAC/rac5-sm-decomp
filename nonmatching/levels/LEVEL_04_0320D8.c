/* USA LEVEL_04.REL:0320D8. Computes a constrained geometric correction with optional query control.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_04.REL:0320D8: 804/860 linked bytes,
 * 203 differing words, first difference +0x0.
 * LEVEL_08.REL:035350: 804/860 linked bytes,
 * 203 differing words, first difference +0x0.
 * Reopen when the following can be tested. Trace the incoming F12 and F13
 * values through both wrapper families before resolving the shared function
 * contract.
 */

struct DirectionPair {
    float x, z;
};

struct Pose {
    char pad00[0x20];
    float forward[3];
    char pad2c[4];
    float position[3];
};

struct Control {
    float radius;
    float steering;
};

struct Step {
    char pad00[8];
    float rate;
};

extern void *memset(void *dest, int value, unsigned int size);
extern float sqrtf(float x);
extern float acosf(float x);
extern float fabsf(float x);

void func_0320D8(const struct Control *control, const struct Pose *pose, float out[2],
                 const struct Step *step, const void *reverse, float x, float z)
{
    struct DirectionPair delta, dir;
    float length;
    float dot, left, right;
    const float *bounded;
    float cosine, angle, cross, limit, turn;

    memset(&delta, 0, sizeof(delta));
    delta.x = x - pose->position[0];
    delta.z = z - pose->position[2];
    dir = delta;
    length = dir.x * dir.x + dir.z * dir.z;
    if (length < 2.384185791015625e-7f) {
        length = 0.0f;
    } else {
        float inv;
        length = sqrtf(length);
        inv = 1.0f / length;
        dir.x *= inv;
        dir.z *= inv;
    }

    dot = dir.x * pose->forward[0] + dir.z * pose->forward[2];
    left = -1.0f;
    right = 1.0f;
    bounded = &left;
    if (!(dot < left)) {
        bounded = &right;
        if (!(right < dot))
            bounded = &dot;
    }
    cosine = *bounded;
    angle = acosf(cosine);
    cross = pose->forward[2] * dir.x - pose->forward[0] * dir.z;
    if (0.0f < cross)
        angle = -angle;

    limit = (control->steering * 10.0f) * step->rate;
    turn = 1.0f;
    if (!(0.0f < angle && 0.0f < control->steering && angle < limit) &&
        !(angle < 0.0f && control->steering < 0.0f && limit < angle) &&
        angle < 0.0f)
        turn = -1.0f;

    if (reverse) {
        out[0] = turn;
        out[1] = -1.0f;
    } else {
        out[1] = 1.0f;
        if (0.0f < control->radius) {
            float projected = cosine * length;
            float distance = control->radius / step->rate;
            if (0.0f < projected && projected < distance &&
                distance - sqrtf(distance * distance - projected * projected) < fabsf(cross * length))
                out[1] = -1.0f;
        }
        out[0] = turn;
    }
}
