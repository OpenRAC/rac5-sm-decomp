/* RAC5 role
 * Symbol: func_17A920
 * Name: UpdateFlyingProjectile
 * Kind: descriptive
 * Subsystem: Weapons / Projectile flight
 * Confidence: high
 * Behavior: Each frame it counts the projectile's lifetime, expires it after
 *   60 steps, lengthens its step on a damped spring and moves the position and
 *   the trail record along the direction. After three steps it strikes the
 *   player or the actor found in front of it, plays the impact sound and
 *   finishes; otherwise it traces the segment just travelled and, on a surface
 *   of kind 1, sticks there, plays the sound and enters phase 2.
 * Evidence: func_082F58 releases the object, func_17AF40 tests the player
 *   near the point, func_17B088 returns an actor whose slot at 0x20 is called
 *   with strength 1.0, and func_021E18 reports the fraction and surface of the
 *   traced segment. The weapon's name is unknown.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x17BCA0
 */

/* LEVEL_02.REL:0x17BCA0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Trail {
    char pad_00[6];
    unsigned char scroll;
    char pad_07[5];
    float head[3];
    char pad_18[8];
    float tail[3];
} Trail;

typedef struct {
    float age;
    float length;
    float length_speed;
} FlightState;

typedef struct Projectile {
    char pad_00[0x20];
    float direction[3];
    char pad_2C[4];
    float position[3];
    char pad_3C[9];
    unsigned char phase;
    char pad_46[0x54 - 0x46];
    FlightState *state;
    Trail **trail;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float lifetime;
} Projectile;

typedef struct Actor Actor;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Actor *self, int kind, float strength, int count, float *position, int extra, Projectile *source);
} ActorVTable;

struct Actor {
    char pad_00[0x40];
    ActorVTable *vtable;
};

typedef struct {
    char pad_00[0x14];
    float setting[4];
} SoundPreset;

typedef struct {
    float from[3];
    float to[3];
    float delta[3];
    float unit[3];
} Segment;

typedef struct {
    char pad_00[0x14];
    int kind;
    char pad_18[8];
} SurfaceHit;

extern float D_00203F1C;
extern float D_00237028[3];
extern SoundPreset *D_003AD504[1];

extern void func_082F58(Projectile *o, int notify);
extern void func_17B1C0(Projectile *o);
extern int func_17AF40(Projectile *o);
extern int func_040AF8(int count, int kind, float strength, float *position, float *direction, Projectile *source);
extern Actor *func_17B088(Projectile *o);
extern void func_0872A0(Projectile *o, SoundPreset *sound, void **handle, int loop, int c4, int b1,
                        unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_17B118(Projectile *o);
extern void func_1208D0(float *from, float *to, Segment *out);
extern int func_021E18(Segment *segment, float *fraction, SurfaceHit *hit);

static __inline__ void AddTo(float *v, const float *delta)
{
    v[0] += delta[0];
    v[1] += delta[1];
    v[2] += delta[2];
}

static __inline__ const int *MinRef(const int *x, const int *y)
{
    return *x < *y ? x : y;
}

static __inline__ void Spring(float *value, float target, float *speed, float stiffness, float damping, float max_speed)
{
    int steps;
    int max_steps;
    int count;
    float next;

    max_steps = 2;
    steps = (int)(D_00203F1C * 59.998802f);
    count = *MinRef(&steps, &max_steps);
    if (count > 0) {
        do {
            next = (target - *value) * stiffness - *speed * damping;
            *speed = next;
            if (next > max_speed)
                *speed = max_speed;
            else if (next < -max_speed)
                *speed = -max_speed;
            *value += *speed;
        } while (--count);
    }
}

static __inline__ void PlayPreset(Projectile *o, SoundPreset *sound)
{
    if (sound)
        func_0872A0(o, sound, 0, 0, 0, 0, 0, 1,
                    sound->setting[0], sound->setting[1], sound->setting[2], sound->setting[3]);
}

void func_17A920(Projectile *o)
{
    float step[3];
    float old[3];
    Segment segment;
    SurfaceHit surface;
    float fraction;
    FlightState *state = o->state;
    Trail **trail = o->trail;
    float length;
    float *direction;
    float *position;
    Actor *actor;

    o->lifetime += 1.0f;
    if (o->lifetime > 50.0f) {
        func_082F58(o, 1);
        return;
    }
    Spring(&state->length, (0.33333334f * STEP), &state->length_speed,
           D_00237028[0], D_00237028[1], D_00237028[2]);
    direction = o->direction;
    position = o->position;
    length = state->length;
    step[0] = length * direction[0];
    step[1] = length * direction[1];
    step[2] = length * direction[2];
    old[0] = position[0];
    old[1] = position[1];
    old[2] = position[2];
    position[0] = old[0] + step[0];
    position[1] = position[1] + step[1];
    position[2] = position[2] + step[2];
    if (*trail == 0)
        func_17B1C0(o);
    if (*trail != 0) {
        AddTo((*trail)->head, step);
        AddTo((*trail)->tail, step);
        (*trail)->scroll += 110;
    }
    state->age += 1.0f;
    if (state->age > 2.5f) {
        if (func_17AF40(o)) {
            func_040AF8(1, 1, 1.0f, position, direction, o);
            PlayPreset(o, D_003AD504[0]);
            func_17B118(o);
            return;
        }
        actor = func_17B088(o);
        if (actor) {
            actor->vtable->hit(actor, 1, 1.0f, 1, position, 0, o);
            PlayPreset(o, D_003AD504[0]);
            func_17B118(o);
            return;
        }
        func_1208D0(old, position, &segment);
        if (func_021E18(&segment, &fraction, &surface) && surface.kind == 1) {
            float x = old[0] + segment.delta[0] * fraction;
            float y = old[1] + segment.delta[1] * fraction;
            float z = old[2] + segment.delta[2] * fraction;

            o->position[0] = x;
            position[1] = y;
            position[2] = z;
            PlayPreset(o, D_003AD504[0]);
            o->lifetime = 0.0f;
            o->phase = 2;
            o->flags |= 0x8000000;
        }
    }
}
