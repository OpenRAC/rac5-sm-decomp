/* Local USA REL link with gnu-ee-trial-divpad emits 1096 of 1124 bytes.
 * The first difference is +0x28.
 * Revisit the forwarded arguments and frame-time bindings before changing temporary lifetimes.
 */
/* Steps a two-axis spring toward the target and normalizes the heading. */
typedef struct {
    float x, y;
} Vec2;

typedef struct {
    float stiffness, damping, limit;
} SpringSettings;

extern float D_001DE61C;
extern float sqrtf(float);

static __inline__ void Spring(float *value, float *velocity, float target,
                              const SpringSettings *settings)
{
    float stiffness = settings->stiffness;
    float damping = settings->damping;
    float limit = settings->limit;
    int frames = (int)(D_001DE61C * 59.998802185058594f);
    int maxFrames = 2;
    int steps = *(frames < maxFrames ? &frames : &maxFrames);

    if (steps > 0) {
        do {
            float next = (target - *value) * stiffness - *velocity * damping;
            *velocity = next;
            if (limit < next)
                *velocity = limit;
            else if (next < -limit)
                *velocity = -limit;
            --steps;
            *value = *value + *velocity;
        } while (steps != 0);
    }
}

void func_013D70(Vec2 *heading, Vec2 *velocity, const Vec2 *target,
                 const SpringSettings *settings)
{
    float dot = heading->x * target->x + heading->y * target->y;
    float scale;

    if (dot < 0.0f) {
        Vec2 side;
        float length2;

        dot = -dot;
        side.x = target->x + heading->x * dot;
        side.y = target->y + heading->y * dot;
        length2 = side.x * side.x + side.y * side.y;
        if (length2 < 2.384185791015625e-7f) {
            side.x = -heading->y;
            side.y = heading->x;
        } else {
            scale = 1.0f / sqrtf(length2);
            side.x = scale * side.x;
            side.y = scale * side.y;
        }
        Spring(&heading->x, &velocity->x, side.x, settings);
        Spring(&heading->y, &velocity->y, side.y, settings);
    } else {
        Spring(&heading->x, &velocity->x, target->x, settings);
        Spring(&heading->y, &velocity->y, target->y, settings);
    }

    scale = 1.0f / sqrtf(heading->x * heading->x + heading->y * heading->y);
    heading->y = scale * heading->y;
    heading->x = scale * heading->x;
}
