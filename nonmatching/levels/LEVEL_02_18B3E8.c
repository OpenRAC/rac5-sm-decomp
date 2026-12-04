/* Rykan V, pinned: 1164/1188 bytes, first difference +0x4.
 * Recover the direction, spring and grid bounds lifetimes and keep the reciprocal ahead of the first distance guard.
 */

typedef struct GridNode GridNode;

typedef struct {
    char pad00[0x0C];
    unsigned int mask80;
    unsigned int mask100;
    unsigned int mask200;
    char pad18[0x1C];
} ModelPart;

typedef struct {
    char pad00[4];
    ModelPart *parts;
    char pad08[0x37];
    unsigned char flags;
} Model;

struct GridNode {
    GridNode *next;
    char pad04[0x0B];
    unsigned char pool;
    void *mesh;
    GridNode **link;
};

typedef struct {
    GridNode grid;
    char pad18[0x0C];
    float orientation[3];
    float approachVelocity;
} State;

typedef struct {
    char pad00[0x30];
    float position[4];
    Model *model;
    unsigned char part;
    char pad45[0x0F];
    void **path;
    State *state;
    char pad5c[8];
    unsigned int flags;
} Object;

typedef struct {
    float stiffness;
    float damping;
    float maxSpeed;
} Spring;

typedef struct {
    char pad00[0x30];
    float position[4];
} Player;

extern Player D_0024C650;
extern float D_00203F1C;
extern Spring D_00238768;
extern float D_00238738[];
extern float D_0022CE08[];
extern void func_015B60(float *point, void *path, float *target, int *segment, float *fraction,
                        int start, int end);
extern void func_0141B0(Object *object, float *orientation, float *direction, float *parameters, float *up);
extern char D_00246BF8[][0x68];
extern int func_088610(void *lower, void *upper, void *mesh);
extern void func_09BC40(void *pool, void *node, float *lower, float *upper, unsigned int flags);

static inline void Unlink(GridNode *node)
{
    if (node->link != 0) {
        *node->link = node->next;
        if (node->next != 0)
            node->next->link = node->link;
        node->link = 0;
    }
}

float func_18B3E8(Object *object)
{
    State *state = object->state;
    float point[3];
    float direction[4];
    float stepsDistance;
    float length;
    float inverse;
    float stiffness, damping, maxSpeed;
    float lower[4], upper[4];
    int segment;
    float fraction;
    int i;
    Model *model;
    ModelPart *part;
    unsigned int flags;

    func_015B60(point, *object->path, D_0024C650.position, &segment, &fraction, 0, 0);
    stiffness = D_00238768.stiffness;
    damping = D_00238768.damping;
    maxSpeed = D_00238768.maxSpeed;
    point[0] -= object->position[0];
    point[1] -= object->position[1];
    point[2] -= object->position[2];
    length = __builtin_sqrtf(point[0] * point[0] + point[1] * point[1] + point[2] * point[2]);
    inverse = 1.0f / length;
    direction[0] = inverse * point[0];
    direction[1] = inverse * point[1];
    direction[2] = inverse * point[2];

    if (1e-5f < length) {
        int steps[2];
        int count;
        steps[1] = 2;
        steps[0] = (int)(D_00203F1C * 59.998802f);
        count = steps[steps[0] > 1];
        stepsDistance = length;
        if (count > 0) {
            do {
                float speed = (0.0f - stepsDistance) * stiffness - state->approachVelocity * damping;
                state->approachVelocity = speed;
                if (maxSpeed < speed)
                    state->approachVelocity = maxSpeed;
                else if (speed < -maxSpeed)
                    state->approachVelocity = -maxSpeed;
                stepsDistance += state->approachVelocity;
                --count;
            } while (count != 0);
        }
        for (i = 0; i < 3; ++i)
            object->position[i] += direction[i] * (length - stepsDistance);
    }

    direction[0] = D_0024C650.position[0] - object->position[0];
    direction[1] = (D_0024C650.position[1] - object->position[1]) + 1.0f;
    direction[2] = D_0024C650.position[2] - object->position[2];
    length = direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2];
    if (length < 2.3841858e-7f) {
        length = 0.0f;
    } else {
        length = __builtin_sqrtf(length);
        inverse = 1.0f / length;
        direction[0] *= inverse;
        direction[2] *= inverse;
        direction[1] *= inverse;
    }
    if (1e-5f < length) {
        direction[3] = 1.0f;
        func_0141B0(object, state->orientation, direction, D_00238738, D_0022CE08);
    }

    model = object->model;
    part = &model->parts[object->part];
    flags = (object->flags & 0x1420) | 1;
    if (part->mask80)
        flags |= 0x80;
    if (part->mask100)
        flags |= 0x100;
    if (part->mask200)
        flags |= 0x200;
    if (model->flags == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    if (func_088610(lower, upper, state->grid.mesh)) {
        unsigned int pool = upper[0] - lower[0] > 8.0f || upper[2] - lower[2] > 8.0f;
        Unlink(&state->grid);
        state->grid.pool = pool;
        func_09BC40(D_00246BF8[pool], &state->grid, lower, upper, flags | 0x10);
    } else {
        Unlink(&state->grid);
    }
    return length;
}
