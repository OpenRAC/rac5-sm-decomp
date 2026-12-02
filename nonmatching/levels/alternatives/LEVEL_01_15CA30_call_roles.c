/*
 * Captures a joint matrix and blends an actor toward its linked target in state 20.
 *
 * The qualified division-padding route emits 1576 of 1592 bytes.
 * Linked comparisons differ by 264 words starting at +0x28.
 *
 * Review the two-argument matrix conversion wrapper and recover the stack and
 * float live ranges at the six square-root fallbacks.
 */

typedef struct {
    float x, y, z, w;
} PokitaruVector;

typedef struct {
    PokitaruVector axis_x, axis_y, axis_z, translation;
} PokitaruMatrix;

typedef struct {
    unsigned char reserved_00[0x54];
    PokitaruMatrix **links;
} PokitaruLinkOwner;

typedef struct {
    unsigned char reserved_00[0x34];
    PokitaruLinkOwner *link_owner;
} PokitaruProperties;

typedef struct {
    PokitaruVector orientation;
    PokitaruVector displacement;
    unsigned char reserved_20[0x40];
    int blend_frames;
    unsigned char reserved_64[4];
    PokitaruVector *goal;
    unsigned char reserved_6c[0x10];
    signed char link_index;
} PokitaruLinkState;

typedef struct {
    PokitaruMatrix transform;
    unsigned char reserved_40[5];
    unsigned char state;
    unsigned char reserved_46[0xe];
    PokitaruProperties *properties;
    PokitaruLinkState *link_state;
} PokitaruActor;

extern PokitaruVector D_003939B8[2];
extern PokitaruVector D_0021EA08;
extern float func_07CEB0(PokitaruActor *actor, PokitaruMatrix *pose, int joint);
extern void func_125128(PokitaruMatrix *result, PokitaruMatrix *left,
                        PokitaruMatrix *right);
extern int func_124258(PokitaruMatrix *result, const PokitaruMatrix *matrix);
extern void func_123068(PokitaruVector *orientation, PokitaruMatrix *matrix);
extern float func_1231B8(PokitaruVector *first, PokitaruVector *second);
extern void func_126100(PokitaruVector *result, PokitaruMatrix *matrix,
                        PokitaruVector *vector);
extern void func_122D10(PokitaruVector *result, const PokitaruVector *from,
                        const PokitaruVector *to, float fraction);
extern void *func_123018(void *matrix, void *orientation);
extern void func_15C260(PokitaruActor *actor, unsigned char current,
                        unsigned char next);

static __inline__ void normalize_axis(PokitaruVector *axis)
{
    float squared = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;
    float factor;

    if (squared < 2.384185791015625e-7f)
        return;

    factor = 1.0f / __builtin_sqrtf(squared);
    axis->x *= factor;
    axis->y *= factor;
    axis->z *= factor;
}

void func_15CA30(PokitaruActor *actor)
{
    PokitaruProperties *properties;
    PokitaruLinkState *state;
    PokitaruMatrix **links;
    PokitaruMatrix *linked;
    PokitaruMatrix joint;
    PokitaruMatrix local;
    PokitaruMatrix relative;
    PokitaruVector orientation;
    PokitaruVector delta;

    if (actor->state != 20)
        return;

    properties = actor->properties;
    state = actor->link_state;
    links = properties->link_owner->links;
    linked = links[state->link_index];

    func_07CEB0(actor, &joint, 24);
    func_125128(&joint, &joint, &actor->transform);

    if (state->blend_frames == 4) {
        float first, second;

        func_124258(&local, &joint);
        func_125128(&relative, linked, &local);
        normalize_axis(&relative.axis_x);
        normalize_axis(&relative.axis_y);
        normalize_axis(&relative.axis_z);
        func_123068(&state->orientation, &relative);

        first = __builtin_fabsf(func_1231B8(&state->orientation, &D_003939B8[0]));
        second = __builtin_fabsf(func_1231B8(&state->orientation, &D_003939B8[1]));
        state->goal = second < first ? &D_003939B8[0] : &D_003939B8[1];

        func_126100(&state->displacement, &joint, &D_0021EA08);
        state->displacement.x = linked->translation.x - state->displacement.x;
        state->displacement.y = linked->translation.y - state->displacement.y;
        state->displacement.z = linked->translation.z - state->displacement.z;
    } else if (state->goal != 0) {
        if (state->blend_frames > 0) {
            float fraction = (float)state->blend_frames * 0.25f;

            delta.x = state->displacement.x * fraction;
            delta.y = state->displacement.y * fraction;
            delta.z = state->displacement.z * fraction;
            func_122D10(&orientation, state->goal, &state->orientation, fraction);
        } else {
            delta.x = delta.y = delta.z = delta.w = 0.0f;
            orientation = *state->goal;
        }

        func_123018(&local, &orientation);
        local.translation = D_0021EA08;
        func_125128(linked, &local, &joint);
        normalize_axis(&linked->axis_x);
        normalize_axis(&linked->axis_y);
        normalize_axis(&linked->axis_z);
        linked->translation.x += delta.x;
        linked->translation.y += delta.y;
        linked->translation.z += delta.z;
    } else {
        links = properties->link_owner->links;
        ((unsigned char *)links + 0x140)[state->link_index] &= 0xfe;
        state->link_index = -1;
        func_15C260(actor, actor->state, 4);
    }
}
