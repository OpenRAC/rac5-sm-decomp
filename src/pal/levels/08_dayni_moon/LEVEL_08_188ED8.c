/* RAC5 role
 * Symbol: func_188ED8
 * Name: activate__EnergyBlade
 * Kind: descriptive
 * Subsystem: EnergyBlade / Activation
 * Confidence: high
 * Behavior: Activates an EnergyBlade. For each of its ten blade records it
 *   starts an effect, picks a random yaw in the full circle and a pitch of 12
 *   to 18 degrees, and keeps the cosine and sine of both. It then fills two
 *   random swings per blade: an offset at a random yaw with a radius of 0.05
 *   to 0.15, and the cosine and sine of a turn of 24 to 48 degrees. The
 *   counter and the state are cleared, flag 0x400 of the actor is set and 1 is
 *   returned.
 * Evidence: First callback of the class EnergyBlade at 0x26C0D8. rand is
 *   scaled by 2 to the power -31. func_0F83D8 starts an effect with the handle
 *   that LEVEL_08:0x189828 creates and a settings record. The deactivate
 *   callback LEVEL_08:0x189358 stops the same ten effects. The names swing and
 *   turn are guesses from the values.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x18A218
 */

/* LEVEL_08.REL:0x18A218 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    Vec2 offset;
    Vec2 turn;
} Swing;

typedef struct Actor Actor;

typedef struct {
    char pad_00[0x1C];
    Actor *owner;
    Swing first;
    Swing second;
    Vec2 yaw;
    Vec2 pitch;
    unsigned char active;
    char pad_51[3];
} Blade;

typedef struct {
    int count;
    Blade blades[10];
} Work;

struct Actor {
    char pad_00[0x46];
    unsigned char state;
    char pad_47[0x11];
    Work *work;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    float rate;
} EffectSettings;

extern int D_00250AFC;
extern EffectSettings D_00250B08;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0F83D8(Blade *blade, int effect, EffectSettings *settings);

static __inline__ float Random(float low, float high)
{
    return (float)rand() * 4.656613e-10f * (high - low) + low;
}

static __inline__ float SinFromCos(float angle, float c)
{
    float squared = 1.0f - c * c;
    float s = sqrtf(squared);

    if (angle < 0.0f)
        s = -s;
    return s;
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    float cosine = cosf(angle);
    float sine = SinFromCos(angle, cosine);

    *s = sine;
    *c = cosine;
}

static __inline__ void RandomSwing(Swing *swing)
{
    float radius = Random(0.05f, 0.15f);
    float pitch = Random((0.41887906f * STEP), (0.83775812f * STEP));
    float yaw = Random(-3.1415927f, 3.1415927f);
    float s;
    float c;

    SinCos(yaw, &s, &c);
    SinCos(pitch, &swing->turn.y, &swing->turn.x);
    swing->offset.x = c * radius;
    swing->offset.y = s * radius;
}

int func_188ED8(Actor *actor)
{
    Work *work = actor->work;
    unsigned int i;

    for (i = 0; i < 10; i++) {
        Blade *blade = &work->blades[i];
        float pitch;
        float yaw;

        func_0F83D8(blade, D_00250AFC, &D_00250B08);
        pitch = Random((0.20943953f * STEP), (0.31415927f * 30.0f / 25.0f));
        yaw = Random(-3.1415927f, 3.1415927f);
        SinCos(yaw, &blade->yaw.y, &blade->yaw.x);
        SinCos(pitch, &blade->pitch.y, &blade->pitch.x);
        RandomSwing(&blade->first);
        RandomSwing(&blade->second);
        blade->owner = actor;
        blade->active = 0;
    }
    work->count = 0;
    actor->state = 0;
    actor->flags |= 0x400;
    return 1;
}
