/* RAC5 role
 * Symbol: func_17BBF0
 * Name: UpdateBerry
 * Kind: descriptive
 * Subsystem: Medical Outpost / Berry
 * Confidence: high
 * Behavior: Springs the size value of the berry toward 1.5 for up to two
 *   steps, depending on the frame time, and turns its frame by 30 degrees
 *   around a stored axis. While it is not fading it accelerates downward and
 *   ages, and it is removed with func_079CF8 once its age reaches 3. While it
 *   is fading it moves its alpha to a twin object that follows its position,
 *   adds a vertical bob, and when the fade is complete it puts the twin back
 *   at its home position, clears three twin flags and removes itself. The
 *   horizontal and vertical motion is scaled by the size value.
 * Evidence: The function is the update slot of the class Lvl05Berry.
 *   func_11FD58 builds a rotation from an axis and an angle, func_121498
 *   multiplies it into the frame, and func_079CF8 tears down an object. The
 *   meaning of the individual twin flags is unknown.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x17D048
 */

/* LEVEL_05.REL:0x17D048 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Twin {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x28];
    int flags;
    unsigned int color;
} Twin;

typedef struct State {
    char axis[0xC];
    float vx;
    float vy;
    float vz;
    float size;
    float sizeSpeed;
    Twin *twin;
    char pad24[4];
    Twin *home;
    float travelled;
    unsigned char fading;
} State;

typedef struct Berry {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x1C];
    State *state;
    char pad5C[8];
    int flags;
    unsigned int color;
    char pad6C[4];
    float age;
} Berry;

extern float D_001DE61C;
extern float D_001FABC8[3];

extern void func_11FD58(void *a0, float *a1, float v);
extern void func_121498(float *o, float *a, float *b);
extern void func_079CF8(Berry *o, int notify);

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static __inline__ void Spring(float *value, float *speed, float target, float stiffness, float damping, float limit, int steps)
{
    int i;

    for (i = 0; i < steps; i++) {
        *speed = (target - *value) * stiffness - *speed * damping;
        if (*speed > limit)
            *speed = limit;
        else if (*speed < -limit)
            *speed = -limit;
        *value = *value + *speed;
    }
}

static __inline__ void SetAlpha(unsigned int *color, int alpha)
{
    *color = (*color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void MoveXZ(float *pos, const State *s, float size)
{
    pos[0] = pos[0] + s->vx * size;
    pos[2] = pos[2] + s->vz * size;
}

void func_17BBF0(Berry *o)
{
    float turn[12];
    int frames = (int)(D_001DE61C * 59.998802f);
    int two = 2;
    State *s = o->state;

    Spring(&s->size, &s->sizeSpeed, 1.8f, D_001FABC8[0], D_001FABC8[1], D_001FABC8[2], *Min(&frames, &two));
    func_11FD58(turn, (float *)s, 0.62831855f);
    func_121498((float *)o, (float *)o, turn);
    if (s->fading == 0) {
        s->vy = s->vy - (1.0f / 25.0f);
        o->age = o->age + (1.0f / 25.0f);
        if (3.0f <= o->age) {
            func_079CF8(o, 1);
            return;
        }
        o->pos[1] = o->pos[1] + s->vy * s->size;
    } else {
        Twin *twin;
        float t;
        float bob;
        int alpha;

        s->travelled = s->travelled + s->size;
        t = s->travelled / o->age;
        if (t > 1.0f)
            t = 1.0f;
        alpha = (int)(t * -255.0f) + 0xFF;
        SetAlpha(&o->color, alpha);
        twin = s->twin;
        SetAlpha(&twin->color, 0xFF - alpha);
        Copy3(twin->pos, o->pos);
        if (t == 1.0f) {
            twin->flags &= ~0x40;
            twin->flags &= ~0x10;
            twin->flags &= ~0x400;
            Copy3(twin->pos, s->home->pos);
            func_079CF8(o, 1);
            return;
        }
        if (0.5f <= t) {
            twin->flags &= ~0x20;
            bob = Lerp(0.0f, -(0.25f * STEP), (t - 0.5f) * 2.0f);
        } else {
            bob = Lerp((0.25f * STEP), 0.0f, t * 2.0f);
        }
        o->pos[1] = o->pos[1] + (s->vy * s->size + bob);
    }
    MoveXZ(o->pos, s, s->size);
}
