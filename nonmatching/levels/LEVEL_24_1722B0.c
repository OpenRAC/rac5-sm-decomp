/* USA REL comparison using gnu-ee-trial-divpad / gnu-ee-trial.
 * LEVEL_24.REL:1722B0 680/704 B, 170 different words, first +0x0.
 * Retry when the following can be checked against retail.
 * Recover the hit record and trace frame lifetimes around both projections and their named imports.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    float values[9];
} Rotation;

typedef struct {
    short words[6];
    unsigned short flags;
    short extra[5];
} Hit;

typedef struct Child Child;

typedef struct {
    Child *child;
    Vec3 acceleration, axis, velocity;
    float spin;
} State;

typedef struct {
    Matrix transform;
    char pad40[0x18];
    State *state;
} Object;

extern Vec3 D_001E8C08;
extern float sqrtf(float);
extern int func_01ECB8(float, float *, Hit *, Vec3 *, Vec3 *, int, int, int);
extern void func_119FA0(void *, float *, float);
extern void func_11B588(Matrix *, Matrix *, Rotation *);
extern void func_170A48(Child *, Matrix *);
extern void func_076D68(Object *, int);

static __inline__ float length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_1722B0(Object *object)
{
    State *state = object->state;
    Vec3 *position = (Vec3 *)&object->transform.position;
    Hit hit;
    float distance;
    Vec3 direction;
    Rotation rotation;
    Matrix impact;
    float magnitude, reciprocal;

    magnitude = length(&state->velocity);
    reciprocal = 1.0f / magnitude;
    direction.x = reciprocal * state->velocity.x;
    direction.y = reciprocal * state->velocity.y;
    direction.z = reciprocal * state->velocity.z;
    if (!func_01ECB8(magnitude, &distance, &hit, position, &direction, 0x28, 0, 0)) {
        func_119FA0(&rotation, &state->axis.x, state->spin);
        func_11B588(&object->transform, &object->transform, &rotation);
        state->velocity.x += state->acceleration.x;
        state->velocity.y += state->acceleration.y;
        state->velocity.z += state->acceleration.z;
        position->x += state->velocity.x;
        position->y += state->velocity.y;
        position->z += state->velocity.z;
    } else {
        reciprocal = 1.0f / length(&state->velocity);
        impact.position.x = position->x;
        impact.position.y = position->y;
        impact.position.z = position->z;
        direction.x = reciprocal * state->velocity.x;
        direction.y = reciprocal * state->velocity.y;
        direction.z = reciprocal * state->velocity.z;
        impact.up.x = D_001E8C08.x;
        impact.up.y = D_001E8C08.y;
        impact.up.z = D_001E8C08.z;
        impact.right.x = impact.up.y * direction.z - impact.up.z * direction.y;
        impact.right.y = impact.up.z * direction.x - impact.up.x * direction.z;
        impact.right.z = impact.up.x * direction.y - impact.up.y * direction.x;
        impact.right.w = 0.0f;
        impact.up.w = 0.0f;
        impact.forward.w = 0.0f;
        impact.forward.x = impact.right.y * impact.up.z - impact.right.z * impact.up.y;
        impact.forward.y = impact.right.z * impact.up.x - impact.right.x * impact.up.z;
        impact.forward.z = impact.right.x * impact.up.y - impact.right.y * impact.up.x;
        impact.position.w = 1.0f;
        func_170A48(state->child, &impact);
        func_076D68(object, 1);
    }
}
