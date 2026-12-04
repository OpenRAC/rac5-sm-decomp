/* Rykan V, gnu-ee-trial-divpad: 872/872 bytes, first difference +0x4.
 * The guarded square roots preserve three named fallback relocations.
 * Reopen when the frame allocation of the spring vectors is established.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float fullSpeed;
    float slowSpeed;
    float acceleration;
    float damping;
    float limit;
} Motion;

typedef struct {
    unsigned char pad00[0x18];
    Vec3 previous;
    Vec3 target;
    unsigned char pad30[0x0c];
    float speed;
    float velocity;
    unsigned char pad44[0x24];
    Motion *motion;
} State;

typedef struct {
    unsigned char pad00[0x30];
    Vec3 position;
    unsigned char pad3c[0x1c];
    State *state;
} Object;

extern float D_00203F1C;
extern float fabsf(float);
extern void func_161BE8(int state);
extern void func_161C68(Object *object, float *offset);

int func_161840(Object *object)
{
    State *state = object->state;
    float offset[3];
    Vec3 direction;
    float distance;
    float dot;
    float factor;
    Motion *motion;
    float speed, acceleration, damping, limit;
    int ticks[2];
    int *selected;
    int remaining;
    float *currentSpeed = &state->speed;
    float *velocity = &state->velocity;

    offset[0] = state->target.x - object->position.x;
    offset[1] = state->target.y - object->position.y;
    offset[2] = state->target.z - object->position.z;
    direction.x = state->target.x - state->previous.x;
    direction.y = state->target.y - state->previous.y;
    direction.z = state->target.z - state->previous.z;
    distance = __builtin_sqrtf(offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2]);
    dot = offset[0] * direction.x + offset[1] * direction.y + offset[2] * direction.z;
    if (0.0f < dot) {
        float projection = __builtin_sqrtf(dot);
        float length = __builtin_sqrtf(direction.x * direction.x + direction.y * direction.y +
                             direction.z * direction.z);
        factor = 1.0f - projection / length;
    } else {
        factor = 1.0f;
    }

    motion = state->motion;
    speed = factor < 0.8f ? motion->slowSpeed : motion->fullSpeed;
    limit = motion->limit;
    damping = motion->damping;
    acceleration = motion->acceleration;
    ticks[1] = 2;
    ticks[0] = (int)(D_00203F1C * 59.998802185058594f);
    selected = ticks[0] < 2 ? &ticks[0] : &ticks[1];
    remaining = *selected;
    if (remaining > 0) {
        do {
            float next = (speed - *currentSpeed) * acceleration - *velocity * damping;
            *velocity = next;
            if (limit < next)
                *velocity = limit;
            else if (next < -limit)
                *velocity = -limit;
            --remaining;
            *currentSpeed += *velocity;
        } while (remaining != 0);
    }

    if (distance > 0.15f && factor < 1.0f && 0.01f < fabsf(factor - 1.0f)) {
        float scale = *currentSpeed / distance;
        offset[0] *= scale;
        offset[1] *= scale;
        offset[2] *= scale;
        func_161C68(object, offset);
        return 0;
    }

    object->position.x = state->target.x;
    object->position.y = state->target.y;
    object->position.z = state->target.z;
    func_161BE8((int)state);
    return 1;
}
