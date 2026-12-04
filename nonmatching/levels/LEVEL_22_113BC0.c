/* USA REL comparison using pinned / gnu-ee-trial.
 * LEVEL_22.REL:113BC0 820/824 B, 185 different words, first +0x24.
 * LEVEL_23.REL:13AF78 820/824 B, 185 different words, first +0x24.
 * Retry when the following can be checked against retail.
 * Check fallback block control flow and allocate local call/data bindings for both placements.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x9C];
    Vec3 velocity9C;
    char padA8[0x0C];
    Vec3 velocityB4;
    char padC0[0x0C];
    Vec3 velocityCC;
    char padD8[0x0C];
    Vec3 velocityE4;
    char padF0[0x1D];
    unsigned char locked;
    char pad10E[2];
    unsigned int startFrame;
    float duration;
} State;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
} Object;

extern unsigned int D_00153338;
extern void func_057DF0(float);
extern float func_131B00(char *);
extern float sqrtf(float);

static __inline__ void scaleVelocity(Vec3 *velocity, float speed)
{
    float squared = velocity->x * velocity->x + velocity->y * velocity->y + velocity->z * velocity->z;

    if (!(squared < 2.384185791015625e-7f)) {
        float scale = speed / sqrtf(squared);
        velocity->x *= scale;
        velocity->y *= scale;
        velocity->z *= scale;
    }
}

void func_113BC0(Object *object, unsigned char previousMode, unsigned char mode)
{
    State *state;

    if (previousMode == mode)
        return;

    state = object->state;
    switch (mode) {
    case 1:
        object->flags &= ~0x20u;
        if (!state->locked) {
            scaleVelocity(&state->velocityB4, 5.0f);
            scaleVelocity(&state->velocity9C, 5.0f);
            scaleVelocity(&state->velocityE4, 4.0f);
            scaleVelocity(&state->velocityCC, 4.0f);
        }
        break;
    case 2:
        func_057DF0(-1.0f);
        state->startFrame = D_00153338;
        state->duration = func_131B00(0) + 0.5f;
        object->timer = 0.0f;
        if (previousMode != 1)
            object->timer = 18.0f;
        break;
    }
    object->mode = mode;
}
