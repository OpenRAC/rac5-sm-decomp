/* RAC5 role
 * Symbol: func_0DD840
 * Name: UpdateStreak
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Per-frame update of a streak particle. It adds 1/30 to its age
 *   and releases the particle when its lifetime is over or when it no longer
 *   moves. Otherwise it moves the head by the velocity, places the tail behind
 *   it along the direction of flight, applies gravity to the velocity and
 *   blends the color of the head. When a ground height is set and the head has
 *   reached it, it starts the stored number of small streaks in random upward
 *   directions, marks the particle and releases it. Returns nothing.
 * Evidence: The function that creates streaks, LEVEL_01:0x0DC240, stores
 *   this function as the update callback and is called again here for the
 *   splash. func_097D08 gives a particle back, and D_001FF398 is the particle
 *   being updated in other particle callbacks. func_11F268 blends two packed
 *   colors. The accepted LEVEL_01:0x1394D0 and LEVEL_01:0x172560 clear the
 *   pointer of a particle right after the same release call.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0DD840; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0DD840 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct StreakState {
    Vec3 velocity;
    float time;
    float lifetime;
    float tail;
    float gravity;
    unsigned int color;
    unsigned int end_color;
    float ground;
    float speed;
    float fade;
    float fade_step;
    unsigned char mode;
    unsigned char drops;
    unsigned char group;
} StreakState;

typedef struct Streak {
    void (*update)(struct Streak *streak);
    char pad_04;
    unsigned char released;
    char pad_06[2];
    unsigned int head_color;
    Vec3 head;
    float head_width;
    unsigned int tail_color;
    Vec3 tail;
    float tail_width;
    StreakState state;
} Streak;

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001FF398;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_097D08(Streak *streak);
extern void func_0DD680(unsigned char group, const Vec3 *position, const Vec3 *direction, float speed, float length,
                        float width, unsigned int color, unsigned int end_color, float gravity, float lifetime,
                        unsigned char mode, float ground, unsigned char drops, int sorted);
extern unsigned int func_11F268(unsigned int a, unsigned int b, float t);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

/* Gives a particle back to the cache, or only forgets it while it is the active one. */
#define RELEASE(p)                          \
    do {                                    \
        if ((p) != 0) {                     \
            if ((p) == D_001FF398.record) { \
                D_001FF398.record = 0;      \
            } else {                        \
                func_097D08(p);             \
            }                               \
        }                                   \
        (p) = 0;                            \
    } while (0)

static inline void Accumulate(Vec3 *v, const Vec3 *step)
{
    v->x += step->x;
    v->y += step->y;
    v->z += step->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Scale(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void ScaleBy(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void Set4(Vec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static inline int Direction(Vec3 *out, const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float one = 1.0f;
    float length;
    float scale;

    if (square < 2.384185791015625e-7f) {
        return 0;
    }
    length = Sqrt(square);
    scale = one / length;
    Scale(out, scale, v);
    return 1;
}

static inline float RandomHeight(void)
{
    return rand() * (2.0f / 2147483648.0f) - 1.0f;
}

static inline float RandomAngle(void)
{
    return rand() * (6.2831855f / 2147483648.0f) - 3.1415927f;
}

static inline float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static inline void RandomDirection(Vec3 *v)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    v->z = RandomHeight();
    angle = RandomAngle();
    cosine = cosf(angle);
    sine = SineOf(angle, cosine);
    radius = Sqrt(1.0f - v->z * v->z);
    v->x = cosine * radius;
    v->y = sine * radius;
}

void func_0DD840(Streak *streak)
{
    StreakState *state = &streak->state;
    Vec3 direction;
    unsigned char moving;

    if (streak->released == 0) {
        state->time += 0.033333335f;
        if (state->time >= state->lifetime) {
            RELEASE(streak);
            return;
        }
        Accumulate(&streak->head, &state->velocity);
        moving = Direction(&direction, &state->velocity);
        if (!moving) {
            RELEASE(streak);
            return;
        }
        ScaleBy(&direction, state->tail);
        Add(&streak->tail, &direction, &streak->head);
        state->velocity.y -= state->gravity;
        streak->tail_color = streak->head_color;
        streak->head_color = func_11F268(state->color, state->end_color, state->fade);
        if (state->mode != 0 && state->ground >= streak->head.y) {
            unsigned char i;

            for (i = 0; i < state->drops; i++) {
                Vec4 position;
                Vec3 up;

                Set4(&position, streak->head.x, state->ground, streak->head.z, 1.0f);
                RandomDirection(&up);
                up.y += 1.0f;
                func_0DD680(state->group, (Vec3 *)&position, &up, state->speed, state->tail * -0.15f, 0.02f,
                            state->color, state->end_color, 0.0f, state->lifetime, 0, 0.0f, 0, 1);
            }
            streak->released = 1;
            RELEASE(streak);
        }
        state->fade += state->fade_step;
    }
}
