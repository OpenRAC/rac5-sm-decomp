/* Rykan V, gnu-ee-trial-divpad: 864/916 bytes, first difference +0x0.
 * Recover the original stack locals used across the collision and orientation calls.
 */

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float m[3][3];
} Mat3;

typedef struct {
    float m[3][4];
} Mat34;

typedef struct {
    unsigned char pad00[0x18];
    unsigned char active;
} ParentState;

typedef struct {
    unsigned char pad00[0x54];
    ParentState *state;
} Parent;

typedef struct {
    unsigned char pad00[0x10];
    float speed;
    float velocity;
    float targetX;
    float targetZ;
    float axis[3];
    unsigned char pad2c[8];
    Parent *parent;
} State;

typedef struct {
    Mat34 matrix;
    Vec4 position;
    unsigned char pad40[0x14];
    State *state;
} Object;

typedef struct {
    float acceleration;
    float damping;
    float limit;
} Motion;

extern Motion D_002333A0;
extern float D_00203F1C;
extern int func_014AA0(int position, int output, int mode, float range);
extern void func_12A328(void *output, float *axis, float angle);
extern void func_12B100(Mat34 *output, Mat34 *input, Mat3 *rotation);

int func_162408(Object *object)
{
    State *state = object->state;
    int active = state->parent->state->active != 0;
    float targetSpeed = active ? 0.2666666805744171f : 0.13333334028720856f;
    float acceleration = D_002333A0.acceleration;
    float damping = D_002333A0.damping;
    float limit = D_002333A0.limit;
    int steps[2];
    int remaining;
    float dx, dz, distance;

    steps[1] = 2;
    steps[0] = (int)(D_00203F1C * 59.998802185058594f);
    remaining = *(steps[0] < 2 ? &steps[0] : &steps[1]);
    if (remaining > 0) {
        do {
            float next = (targetSpeed - state->speed) * acceleration - state->velocity * damping;
            state->velocity = next;
            if (limit < next)
                state->velocity = limit;
            else if (next < -limit)
                state->velocity = -limit;
            --remaining;
            state->speed += state->velocity;
        } while (remaining != 0);
    }

    dx = state->targetX - object->position.x;
    dz = state->targetZ - object->position.z;
    distance = dx * dx + dz * dz;
    if (distance < 2.384185791015625e-7f) {
        distance = 0.0f;
    } else {
        float scale;
        distance = __builtin_sqrtf(distance);
        scale = 1.0f / distance;
        dx *= scale;
        dz *= scale;
    }

    if (distance <= state->speed + 0.1f) {
        float oldX = object->position.x;
        float oldZ = object->position.z;
        object->position.x = state->targetX;
        object->position.z = state->targetZ;
        object->position.y -= 1.313f;
        if (!func_014AA0((int)&object->position, 0, 1, 0.2f)) {
            object->position.x = oldX;
            object->position.z = oldZ;
        }
        object->position.y += 1.313f;
        return 0;
    } else {
        Vec4 before = object->position;
        Mat3 rotation;
        float height;
        float speed = state->speed;
        object->position.x += speed * dx;
        object->position.y += speed * 0.0f;
        object->position.z += speed * dz;
        object->position.y -= 1.313f;
        if (!func_014AA0((int)&object->position, (int)&height, 1, 2.0f))
            object->position = before;
        object->position.y += 1.313f;
        func_12A328(&rotation, state->axis, active ? 0.20943953096866608f : 0.10471976548433304f);
        func_12B100(&object->matrix, &object->matrix, &rotation);
        return 1;
    }
}
