/* Rykan V, pinned: 1436/1364 bytes, first difference +0x0.
 * Recover the frame allocation for the two direction vectors and the four square-root call sites before changing the spring.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float slowSpeed;
    float fastSpeed;
    float stiffness;
    float damping;
    float limit;
} Motion;

typedef struct {
    char pad00[0x18];
    Vec3 destination;
    Vec3 previous;
    char pad30[0x0C];
    float speed;
    float acceleration;
    char pad44[0x10];
    Vec3 origin;
    char pad60[8];
    Motion *motion;
} State;

typedef struct {
    Vec3 right;
    char pad0c[4];
    Vec3 up;
    char pad1c[4];
    Vec3 forward;
    char pad2c[4];
    Vec3 position;
    char pad3c[9];
    unsigned char mode;
    unsigned char phase;
    char pad47[0x11];
    State *state;
} Object;

extern float D_00203F1C;
extern Vec3 D_0022CE08;
extern void func_161C68(Object *object, float *delta);
extern void func_160E60(Object *object, unsigned char mode, int nextMode);
extern void func_161BE8(int state);
extern int func_0833A0(char *object, int sequence);
extern void func_0835F8(void *object, unsigned int pose, float blend, int a, int b, float offset);

static inline Vec3 Cross(Vec3 a, Vec3 b)
{
    Vec3 cross;
    cross.x = a.y * b.z - a.z * b.y;
    cross.y = a.z * b.x - a.x * b.z;
    cross.z = a.x * b.y - a.y * b.x;
    return cross;
}

void func_1612E8(Object *object)
{
    State *state = object->state;
    Vec3 travel;
    Vec3 direction;
    Motion *motion;
    float travelLength;
    float directionLength;
    float projection;
    float ratio;
    float target;
    float stiffness;
    float damping;
    float limit;
    int steps[2];
    int count;

    travel.x = state->destination.x - state->previous.x;
    travel.y = state->destination.y - state->previous.y;
    travel.z = state->destination.z - state->previous.z;
    direction.x = state->destination.x - state->origin.x;
    direction.y = state->destination.y - state->origin.y;
    direction.z = state->destination.z - state->origin.z;
    travelLength = __builtin_sqrtf(travel.x * travel.x + travel.y * travel.y + travel.z * travel.z);
    directionLength = __builtin_sqrtf(direction.x * direction.x + direction.y * direction.y +
                                      direction.z * direction.z);
    projection = direction.x * travel.x + direction.y * travel.y + direction.z * travel.z;
    ratio = 0.0f;
    if (0.0f < projection)
        ratio = __builtin_sqrtf(projection) / travelLength;

    motion = state->motion;
    target = ratio < 0.2f ? motion->slowSpeed : motion->fastSpeed;
    stiffness = motion->stiffness;
    damping = motion->damping;
    limit = motion->limit;
    steps[1] = 2;
    steps[0] = (int)(D_00203F1C * 59.998802f);
    count = steps[steps[0] > 1];
    if (count > 0) {
        do {
            float acceleration = (target - state->speed) * stiffness - state->acceleration * damping;
            state->acceleration = acceleration;
            if (limit < acceleration)
                state->acceleration = limit;
            else if (acceleration < -limit)
                state->acceleration = -limit;
            state->speed += state->acceleration;
            --count;
        } while (count != 0);
    }

    if (0.15f < directionLength && 0.0f < ratio && 0.01f < __builtin_fabsf(ratio - 0.0f)) {
        float delta[3];
        float inverse = 1.0f / directionLength;
        float length;
        object->forward.x = inverse * direction.x;
        object->forward.y = inverse * direction.y;
        object->forward.z = inverse * direction.z;
        object->right = Cross(object->forward, D_0022CE08);
        length = object->right.x * object->right.x + object->right.y * object->right.y +
                 object->right.z * object->right.z;
        if (!(length < 2.3841858e-7f)) {
            inverse = 1.0f / __builtin_sqrtf(length);
            object->right.x *= inverse;
            object->right.z *= inverse;
            object->right.y *= inverse;
        }
        object->up = Cross(object->right, object->forward);
        delta[0] = state->speed * object->forward.x;
        delta[1] = state->speed * object->forward.y;
        delta[2] = state->speed * object->forward.z;
        func_161C68(object, delta);
        if (object->phase != 1) {
            if (ratio < 0.3f) {
                object->phase = 1;
                func_0835F8(object, 0, 0.15f, 0, 1, 0.0f);
            }
            return;
        }
        if (!func_0833A0((char *)object, 0))
            return;
    } else {
        object->position = state->destination;
    }
    func_160E60(object, object->mode, 5);
    func_161BE8((int)state);
}
