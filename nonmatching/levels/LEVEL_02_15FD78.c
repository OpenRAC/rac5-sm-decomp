/* Rykan V, pinned: 1104/1264 bytes, first difference +0x0.
 * Recover the lifetime of the segment, direction and marker temporaries while preserving the identical endpoints passed to the second trace.
 */

typedef struct {
    char pad00[0x30];
    float position[4];
} BoundObject;

typedef struct {
    BoundObject *bound;
    char pad04[0xC8];
    char marker[1];
} Child;

typedef struct {
    char pad00[8];
    float speed;
    char pad0c[0xA4];
    float impact[3];
    float speedScale;
    char padc0[4];
    unsigned char hasImpact;
    unsigned char ascendingHit;
    char padc6[2];
    float riseFactor;
    char padcc[4];
    float minimumScale;
    float bearing;
} Trajectory;

typedef struct {
    char pad00[0x10];
    float up[4];
    float forward[4];
    char pad30[0x24];
    Trajectory *trajectory;
    Child *child;
} Object;

extern float D_00224528;
extern void func_160800(char *object, int enabled);
extern void func_037710(char *object, int enabled);
extern int func_021E18(float *segment, float *hit, float *result);
extern void func_07F070(float offset, void *marker, float *point, float *normal, int mode);
extern float func_129CE8(float *forward, float *direction, int mode);

static inline void MarkImpact(Object *object, Trajectory *state, const float *start,
                              const float *delta, float fraction, float *normal)
{
    float position[3];
    int i;

    for (i = 0; i < 3; ++i) {
        position[i] = start[i] + delta[i] * fraction;
        state->impact[i] = position[i];
    }
    for (i = 0; i < 3; ++i)
        position[i] += normal[i] * 0.04f;
    func_07F070(D_00224528, object->child->marker, position, normal, 2);
}

void func_15FD78(Object *object)
{
    const float halfGravity = -0.005444445f;
    Trajectory *state = object->trajectory;
    Child *child = object->child;
    unsigned char hadImpact = state->hasImpact;
    float speed = state->speedScale * state->speed;
    float horizontalSpeed = speed * 0.6f;
    float verticalSpeed;
    float elapsed;
    float horizontal;
    float vertical;
    float segment[6];
    float delta[3];
    float result[8];
    float fraction;
    float direction[4];
    float bearing;
    int i;

    state->hasImpact = 0;
    func_160800((char *)object, 0);
    func_037710((char *)child->bound, 0);

    verticalSpeed = (state->riseFactor * state->speedScale) * state->speed;
    elapsed = -verticalSpeed / -0.01088889f;
    horizontal = elapsed * horizontalSpeed;
    vertical = verticalSpeed * elapsed + (elapsed * elapsed) * halfGravity;
    for (i = 0; i < 3; ++i) {
        segment[i] = child->bound->position[i];
        delta[i] = horizontal * object->forward[i] + object->up[i] * vertical;
        segment[3 + i] = segment[i] + delta[i];
    }
    if (func_021E18(segment, &fraction, result)) {
        MarkImpact(object, state, segment, delta, fraction, result);
        state->ascendingHit = 1;
        state->hasImpact = 1;
    } else {
        elapsed *= 10.0f;
        horizontal = horizontalSpeed * elapsed;
        vertical = (elapsed * elapsed) * halfGravity;
        for (i = 0; i < 3; ++i) {
            float apex = segment[3 + i];
            float end = (apex + object->up[i] * vertical) + object->forward[i] * horizontal;
            delta[i] = end - apex;
            /* The second probe receives the computed endpoint in both slots. */
            segment[i] = end;
            segment[3 + i] = end;
        }
        if (func_021E18(segment, &fraction, result)) {
            MarkImpact(object, state, segment, delta, fraction, result);
            state->ascendingHit = 0;
            state->hasImpact = 1;
        }
    }

    if (hadImpact && !state->hasImpact) {
        for (i = 0; i < 3; ++i)
            direction[i] = state->impact[i] - child->bound->position[i];
        direction[3] = 0.0f;
        bearing = func_129CE8(object->forward, direction, 0);
        if (state->minimumScale < state->speedScale &&
            __builtin_fabsf(bearing - state->bearing) <= 0.0001f)
            state->speedScale = state->minimumScale;
        state->bearing = bearing;
    }
    func_160800((char *)object, 1);
    func_037710((char *)child->bound, 1);
}
