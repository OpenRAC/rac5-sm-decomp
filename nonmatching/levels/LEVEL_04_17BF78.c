/* Metalis and Dayni Moon planar motion callback. The GNU EE
 * division-padding route links 404 of 428 bytes at both placements,
 * with 97 differing words from +0x08. The named sqrtf call is displaced.
 * Revisit the tangent and direction lifetimes around normalization and
 * recheck the named import call at its retail offset.
 */
typedef struct {
    float x, z;
} Planar;

typedef struct {
    float phase;
    char pad04[8];
    float speed;
    Planar direction;
    char pad18[0x108 - 0x18];
    unsigned int sample;
    unsigned int previousSample;
    char pad110[8];
    unsigned short countdown;
} MotionState;

typedef struct {
    char pad00[0x20];
    float axisX;
    float axisY;
    float axisZ;
    char pad2C[0x45 - 0x2C];
    unsigned char mode;
    char pad46[0x58 - 0x46];
    MotionState *motion;
    char pad5C[0x70 - 0x5C];
    float pendingTime;
} MotionObject;

extern float sqrtf(float);

void func_17BF78(MotionObject *object, char *other, float *delta, float *output, int alternate)
{
    MotionState *state = object->motion;
    float projection;
    Planar tangential;
    Planar *direction = &state->direction;
    float lengthSquared, length, inverse;

    if (alternate) {
        if (object->mode == 4)
            object->mode = 0;
    } else if (object->mode != 3) {
        if (state->phase < 0.0f) {
            object->mode = 0;
            state->countdown = 30;
            state->previousSample = state->sample;
        } else {
            object->mode = 1;
            object->pendingTime = 15.0f;
        }
    }

    projection = object->axisX * delta[0] + object->axisZ * delta[1];
    state->phase += projection;
    tangential.x = delta[0] + object->axisX * -projection;
    tangential.z = delta[1] + object->axisZ * -projection;
    direction->x = tangential.x + direction->x * state->speed;
    direction->z = tangential.z + direction->z * state->speed;
    lengthSquared = direction->x * direction->x + direction->z * direction->z;
    if (!(lengthSquared < 0.0000002384185791015625f)) {
        length = sqrtf(lengthSquared);
        inverse = 1.0f / length;
        direction->x *= inverse;
        direction->z *= inverse;
        state->speed = length;
    }
}
