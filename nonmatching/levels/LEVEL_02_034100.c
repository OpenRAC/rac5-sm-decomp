/* USA LEVEL_02.REL:034100. Retained C reconstruction.
 * gnu-ee-trial-divpad, gnu-ee-trial, -quiet -O2 -G0.
 * 1316 of 1412 bytes, 341 differing words. First byte at +0x2.
 * Reopen when the original segment-cache and collision-context types are
 * recovered, and the float-to-int conversion plus the adjacent div control are
 * reconciled.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 point;
    float reserved;
} RailPoint;

typedef struct {
    float values[6];
} Segment;

typedef struct {
    char reserved00[4];
    RailPoint *points;
    char reserved08[0x0C];
    union {
        unsigned short word;
        struct {
            unsigned char byte;
            unsigned char high;
        } part;
    } count;
} Rail;

typedef struct {
    float target_x, target_z;
    char reserved08[8];
    float yaw, yaw_rate;
    Rail *rail;
    char reserved1C[4];
    float travel, rate;
    Segment *segments;
    unsigned char point, destination, reserved2E[2];
    void *attachment;
} RailState;

typedef struct {
    Vec3 right;
    char reserved0C[0x14];
    Vec3 forward;
    char reserved2C[4];
    Vec3 position;
} Transform;

typedef struct {
    float stiffness, damping, max_rate;
    float orientation[3];
    float travel, stop_distance;
} TravelSettings;

extern float D_00203F1C;
extern int func_014C20(Vec3 *, float *, void *, float);
extern void func_013A90(Transform *, float *, float *, const Vec3 *, const float *);
extern void func_034A20(RailState *, Vec3 *, unsigned int);
extern int func_035090(const RailState *);
extern int func_0350F8(RailState *, Vec3 *, unsigned char);
extern int func_035200(RailState *, Vec3 *, unsigned char);
extern int func_0355F8(const RailPoint *, const Segment *, const Vec3 *);
extern int func_035658(const RailPoint *, const Segment *, const Vec3 *);
extern void func_0359C8(void *, Vec3 *, Vec3 *, RailState *);
extern float sqrtf(float);
extern float fabsf(float);

int func_034100(RailState *state, Transform *actor, const TravelSettings *settings,
                 unsigned int flags, void *collision)
{
    Vec3 advance, delta;
    Vec3 *position;
    float amount, distance, old_x, old_z, inverse;
    int steps, on_rail;
    unsigned char point, next;

    steps = (int)(D_00203F1C * 59.99880218505859375f);
    if (steps > 2)
        steps = 2;
    for (; steps > 0; --steps) {
        state->rate = (settings->travel - state->travel) * settings->stiffness -
                      state->rate * settings->damping;
        if (state->rate > settings->max_rate)
            state->rate = settings->max_rate;
        else if (state->rate < -settings->max_rate)
            state->rate = -settings->max_rate;
        state->travel += state->rate;
    }

    if (flags & 0x20)
        advance = actor->right;
    else
        advance = actor->forward;
    position = &actor->position;
    amount = state->travel;
    advance.x *= amount;
    advance.y *= amount;
    advance.z *= amount;
    delta.x = state->target_x - position->x;
    delta.y = 0.0f;
    delta.z = state->target_z - position->z;
    distance = sqrtf(delta.x * delta.x + delta.z * delta.z);

    point = state->point;
    if (point == state->destination) {
        if (distance <= sqrtf(advance.x * advance.x + advance.z * advance.z) + settings->stop_distance) {
            old_x = position->x;
            old_z = position->z;
            position->x = state->target_x;
            position->z = state->target_z;
            func_035200(state, position, point);
            if (!(flags & 4) && !func_014C20(position, 0, collision, 0.4f)) {
                position->x = old_x;
                position->z = old_z;
            }
            return 0;
        }
    } else if ((flags & 0x10) && func_035090(state)) {
        point = state->point;
        if (point < state->destination) {
            if (!func_035658(&state->rail->points[point], &state->segments[point], position))
                goto move;
            state->point = point == 0 ? state->rail->count.part.byte - 1 : point - 1;
        } else {
            next = point + 1 < state->rail->count.word - 1 ? point + 1 : 0;
            if (!func_0355F8(&state->rail->points[point], &state->segments[point], position))
                goto move;
            state->point = next;
        }
        func_034A20(state, position, flags);
    } else {
        point = state->point;
        if (point < state->destination) {
            next = point + 1;
            if (!func_0355F8(&state->rail->points[next], &state->segments[next], position))
                goto move;
            ++state->point;
        } else {
            if (!func_035658(&state->rail->points[point], &state->segments[point], position))
                goto move;
            --state->point;
        }
        func_034A20(state, position, flags);
    }

move:
    position->x += advance.x;
    position->y += advance.y;
    position->z += advance.z;
    on_rail = func_0350F8(state, position, state->point);
    if (!(flags & 8) && 0.00001f < fabsf(distance)) {
        inverse = 1.0f / distance;
        delta.x *= inverse;
        delta.z *= inverse;
        if (state->attachment != 0)
            func_0359C8(state->attachment, &delta, position, state);
        func_013A90(actor, &state->yaw, &state->yaw_rate, &delta, settings->orientation);
    }
    if (!(flags & 4) && !func_014C20(position, 0, collision, 0.4f))
        return 4;
    return on_rail ? 2 : 1;
}
