/* RAC5 role
 * Symbol: func_0DC240
 * Name: CreateStreakParticle
 * Kind: descriptive
 * Subsystem: Particles / Streaks
 * Confidence: high
 * Behavior: Creates one streak particle: a line from a start point to a
 *   second point at a given length along a direction. Stores the width and the
 *   color for both ends, the velocity from direction and speed, the lifetime,
 *   the gravity, the end color, a ground height, the mode and drop flags and
 *   the step of the color fade. Does nothing when no particle is free.
 * Evidence: func_093BC8 returns a cleared particle record for a group and a
 *   texture, here D_00297DDC, and func_0DC400 is stored as its update
 *   callback. The fade step is one thirtieth divided by the lifetime. The
 *   names of the flags come from their use in the update callback, which is
 *   not accepted yet.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0DC240; 17 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0DC240 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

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
    char pad_04[4];
    unsigned int head_color;
    Vec3 head;
    float head_width;
    unsigned int tail_color;
    Vec3 tail;
    float tail_width;
    StreakState state;
} Streak;

extern unsigned short D_00297DDC;
extern Streak *func_093BC8(int group, int kind, int texture, int mode, int sorted);
extern void func_0DC400(Streak *streak);

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

void func_0DC240(unsigned char group, const Vec3 *position, const Vec3 *direction, float speed, float length, float width, unsigned int color,
                 unsigned int end_color, float gravity, float lifetime, unsigned char mode, float ground, unsigned char drops, int sorted)
{
    Streak *streak = func_093BC8(group, 1, D_00297DDC, 0, sorted != 0);
    StreakState *state;

    if (streak) {
        streak->head_color = color;
        streak->tail_color = color;
        streak->update = func_0DC400;
        streak->head.x = position->x;
        streak->head.y = position->y;
        streak->head.z = position->z;
        streak->head_width = width;
        streak->tail_width = width;
        AddScaled(&streak->tail, &streak->head, direction, length);
        state = &streak->state;
        Scale(&state->velocity, direction, speed);
        state->color = color;
        state->end_color = end_color;
        state->tail = -length;
        state->gravity = gravity;
        state->mode = mode;
        state->ground = ground;
        state->time = 0.0f;
        state->lifetime = lifetime;
        state->drops = drops;
        state->fade_step = 0.033333335f / lifetime;
        state->group = group;
        state->speed = speed;
        state->fade = 0.0f;
    }
}
