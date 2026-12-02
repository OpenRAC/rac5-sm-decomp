/* USA LEVEL_22:0x112560. Updates the skyboard effect position and
 * applies the direction transform when the effect remains enabled.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { float values[16]; } Matrix;
typedef struct {
    char pad00[0xf0];
    Matrix transform;
    Vec3 center;
    Vec3 target;
    char pad148[0xc];
    Vec3 axis;
    char pad160[0x9c];
    unsigned char enabled;
    char pad1fd[3];
    float velocity;
} State;
typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3c[0x1c];
    State *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Actor;

extern char D_00186D40[];
extern float D_001752D8[];
extern int rand(void);
extern float cosf(float);
extern float fmodf(float, float);
extern void func_0FE030(Vec3 *, const Matrix *, const Vec3 *);
extern void func_0FCF78(int, Vec3 *, float);
extern void func_0FD6F8(Actor *, Actor *, Matrix *);

void func_112560(Actor *actor)
{
    State *state = actor->state;
    Vec3 *pos = &actor->position;
    Vec3 old, target, delta;
    float length, v, amount;
    Matrix rotation;

    if (!state || !D_00186D40 || !(actor->flags & 0x200) || !state->enabled)
        return;
    if (1.0f <= actor->timer) {
        float angle, x, y, planar;
        actor->timer = fmodf(actor->timer, 1.0f);
        state->target.z = (float)rand() * 0x1p-30f - 1.0f;
        angle = (float)rand() * 2.925836239e-9f - 3.141592741f;
        x = cosf(angle);
        y = __builtin_sqrtf(1.0f - x * x);
        if (angle < 0.0f)
            y = -y;
        planar = __builtin_sqrtf(1.0f - state->target.z * state->target.z);
        state->target.x = x * planar;
        state->target.y = y * planar;
        state->target.x = state->center.x + state->target.x * 0.7f;
        state->target.y = state->center.y + state->target.y * 0.7f;
        state->target.z = state->center.z + state->target.z * 0.7f;
        state->velocity = 0.0f;
    }

    target = state->target;
    delta.x = pos->x - target.x;
    delta.y = pos->y - target.y;
    delta.z = pos->z - target.z;
    length = __builtin_sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    v = (state->velocity + length * 0.01f) * 0.95f;
    amount = v + length * 0.95f;
    state->velocity = v - amount * 0.01f;
    if (amount <= 0.0f) {
        state->velocity = 0.0f;
        pos->x = target.x;
        pos->y = target.y;
        pos->z = target.z;
    } else {
        amount /= length;
        pos->x = target.x + delta.x * amount;
        pos->z = target.z + delta.z * amount;
        pos->y = target.y + delta.y * amount;
    }
    if (state->enabled) {
        func_0FE030(&state->axis, &state->transform, &state->axis);
        func_0FCF78((int)&rotation, &state->axis, 0.05235988274216652f);
        old = *pos;
        pos->x = D_001752D8[0];
        pos->y = D_001752D8[1];
        pos->z = D_001752D8[2];
        func_0FD6F8(actor, actor, &rotation);
        pos->x = old.x;
        pos->z = old.z;
        pos->y = old.y;
    }
}

/* Local comparison with pinned.
 * LEVEL_22 924/924 bytes, 222 differing words, first at +0x0.
 * LEVEL_23 924/924 bytes, 222 differing words, first at +0x0.
 * Reopening condition
 * Recover the placement of the outer transform branches and first fmodf call
 * while checking the sign and exact zero behavior.
 */
