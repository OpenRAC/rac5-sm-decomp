/* Rykan V, gnu-ee-trial-divpad: 856/868 bytes, first difference +0xC.
 * Recover the lifetime of the selected movement delta across the dynamic collision and rider updates.
 */

typedef struct Object Object;
typedef struct MoveNode MoveNode;
typedef struct TargetState TargetState;

typedef struct {
    unsigned char pad00[0x0c];
    int mask80;
    int mask100;
    int mask200;
    unsigned char pad18[0x1c];
} ModelPart;

typedef struct {
    unsigned char pad00[4];
    ModelPart *parts;
    unsigned char pad08[0x37];
    unsigned char flags;
} Model;

struct MoveNode {
    MoveNode *next;
    unsigned char pad04[0x0b];
    unsigned char pool;
    void *source;
    MoveNode *prev;
};

struct TargetState {
    void *owner;
    float target;
    float velocity;
    float origin;
    Object *targets[4];
    unsigned int targetCount;
};

struct Object {
    unsigned char pad00[0x34];
    float height;
    unsigned char pad38[0x08];
    Model *model;
    unsigned char partIndex;
    unsigned char pad45[0x0f];
    TargetState *state;
    MoveNode *node;
    unsigned char pad5c[0x08];
    unsigned int collisionFlags;
};

typedef struct {
    float stiffness;
    float damping;
    float maxSpeed;
} MotionLimits;

typedef struct {
    unsigned char pad00[0x59c];
    Object *object;
    unsigned char pad5a0[0x508];
    float height;
} PlayerState;

extern float D_00203F1C;
extern MotionLimits D_0023A8B8;
extern PlayerState D_0024C650;
extern char D_00246BF8[][0x68];

extern float fabsf(float value);
extern int func_088610(void *lower, void *upper, void *source);
extern void func_09BC40(void *pool, void *node, float *lower, float *upper, unsigned int flags);
extern void func_1A1280(char *object);
extern void func_1A1220(char *object);

static __inline__ void unlinkNode(MoveNode *node)
{
    if (node->prev != 0) {
        node->prev->next = node->next;
        if (node->next != 0)
            node->next->prev = node->prev;
        node->prev = 0;
    }
}

int func_1A0C18(Object *object, float target)
{
    TargetState *state = object->state;
    MoveNode *node = object->node;
    int steps, maxSteps, *stepCount;
    float upper[4], lower[4];
    float previousHeight = object->height;
    float targetHeight = state->origin - (0.725f / state->target) * target;
    float stopHeight = state->origin - 0.725f;
    float stiffness = D_0023A8B8.stiffness;
    float damping = D_0023A8B8.damping;
    float speedLimit = D_0023A8B8.maxSpeed;
    float change;
    ModelPart *part;
    unsigned int flags;
    unsigned int i;

    maxSteps = 2;
    steps = (int)(D_00203F1C * 59.998802185058594f);
    stepCount = &steps;
    if (steps >= 2)
        stepCount = &maxSteps;
    steps = *stepCount;
    if (steps > 0) {
        do {
            float velocity = (targetHeight - object->height) * stiffness - state->velocity * damping;
            state->velocity = velocity;
            if (speedLimit < velocity)
                state->velocity = speedLimit;
            else if (velocity < -speedLimit)
                state->velocity = -speedLimit;
            --steps;
            object->height += state->velocity;
        } while (steps != 0);
    }

    part = &object->model->parts[object->partIndex];
    flags = (object->collisionFlags & 0x1420) | 1;
    if (part->mask80)
        flags |= 0x80;
    if (part->mask100)
        flags |= 0x100;
    if (part->mask200)
        flags |= 0x200;
    if ((object->model->flags ^ 1) == 0)
        flags |= 0x800;
    if (object->collisionFlags & 8)
        flags |= 0x400;

    if (func_088610(lower, upper, node->source)) {
        unsigned char pool = upper[0] - lower[0] > 8.0f || upper[2] - lower[2] > 8.0f;
        unlinkNode(node);
        node->pool = pool;
        func_09BC40(D_00246BF8[pool], node, lower, upper, flags);
    } else {
        unlinkNode(node);
    }
    change = object->height - previousHeight;
    if ((unsigned char)(fabsf(change) <= 0.00001f))
        func_1A1280((char *)object);
    else
        func_1A1220((char *)object);

    for (i = 0; i < state->targetCount; ++i) {
        Object *carried = state->targets[i];
        if (carried == D_0024C650.object)
            D_0024C650.height += change;
        else
            carried->height += change;
    }
    return fabsf(object->height - stopHeight) <= 0.01f;
}
