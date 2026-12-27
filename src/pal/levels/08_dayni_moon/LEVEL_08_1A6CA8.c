/* RAC5 role
 * Symbol: func_1A6CA8
 * Name: LaserTracerUpdate
 * Kind: descriptive
 * Subsystem: Weapons / Laser Tracer
 * Confidence: high
 * Behavior: Applies a pending aim vector and aim flag to the owning player,
 *   then clears the request. It looks up the weapon level, limits it to 3 and
 *   selects the tuning record for that level, refreshes the model data, counts
 *   the timer down and runs the sub-updates. Depending on whether the object
 *   is active and func_0703C8 returns 0 for the player, it installs
 *   func_1A4E28 or func_041918 as the player method at 0xE0. When smoothing is
 *   on, it moves yaw and pitch toward their targets with a damped spring and
 *   writes the unit direction built from both angles.
 * Evidence: The class callback names this body LaserTracer::update.
 *   func_024EA8 returns the gadget record of kind 11 for the player slot, and
 *   the tuning records at D_003E6EF8 are 0x250 bytes each. The meaning of the
 *   aim flag in the 64-bit player flags is not known.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1A8070
 */

/* LEVEL_08.REL:0x1A8070 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Methods {
    char pad00[0xE0];
    void (*idle)(void *object);
} Methods;

typedef struct Control {
    char pad00[0x48];
    Methods *methods;
} Control;

typedef struct Player {
    char pad00[0xF8];
    int slot;
    char padFC[0x2B4 - 0xFC];
    Vec3 aim;
    char pad2C0[0x59C - 0x2C0];
    Control *control;
    char pad5A0[0x960 - 0x5A0];
    unsigned long low : 49;
    unsigned long aiming : 1;
    unsigned long high : 14;
} Player;

typedef struct Spring {
    float value;
    float rate;
    float target;
} Spring;

typedef struct Tracer {
    Player *player;
    char pad04[4];
    float timer;
    unsigned char firing;
    unsigned char pending;
    char pad0E[2];
    Vec3 aim;
    unsigned char smooth;
    char pad1D[3];
    Vec3 direction;
    Spring yaw;
    Spring pitch;
    char beam[4];
} Tracer;

typedef struct Object {
    char pad00[0x46];
    unsigned char active;
    char pad47[0x58 - 0x47];
    Tracer *state;
} Object;

typedef struct Gadget {
    char pad00[0x3C];
    int level;
} Gadget;

typedef struct Tuning {
    char pad00[0x124];
    char model[0x250 - 0x124];
} Tuning;

extern Tuning D_003E6EF8[];
extern char D_003E7A28[];
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_1A6C20(Object *o, Player *player);
extern Gadget *func_024EA8(int kind, int slot);
extern void func_214FA8(void *out, void *in);
extern void func_070688(Player *player, float (*callback)(Object *o));
extern int func_0703C8(Player *player);
extern void func_1A5808(Object *o, Tuning *tuning);
extern void func_1A2DF8(Object *o, void *beam, Tuning *tuning);
extern void func_1A4460(Tracer *tracer, Tuning *tuning);
extern void func_19FE48(Object *o);
extern float func_1A6940(Object *o);
extern void func_1A4E28(void *object);
extern void func_041918(void *object);

static inline int ClampLevel(int level)
{
    int limit = 3;

    if (level < 3)
        limit = level;
    return limit;
}

static inline void SetVec(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Sin(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        return -sine;
    return sine;
}

static inline void SetIdleMethod(Player *player, void (*method)(void *object))
{
    player->control->methods->idle = method;
}

static inline void SetIdle(Object *o, unsigned char firing)
{
    Tracer *tracer = o->state;
    Player *player = tracer->player;

    if (firing) {
        SetIdleMethod(player, func_1A4E28);
    } else {
        tracer->smooth = 0;
        tracer->yaw.target = 0.0f;
        tracer->pitch.target = 0.0f;
        SetIdleMethod(player, func_041918);
    }
}

void func_1A6CA8(Object *o)
{
    Tracer *tracer = o->state;
    Player *player = tracer->player;
    Tuning *tuning;
    int level;
    Vec3 *direction;
    float yawTarget;
    float pitchTarget;
    float yawValue;
    float pitchValue;
    float yawRate;
    float pitchRate;
    float yawFinal;
    float pitchFinal;
    float yawDelta;
    float pitchDelta;
    float yawStep;
    float pitchStep;
    float yawNext;
    float pitchNext;
    float yaw;
    float pitch;
    float yawCos;
    float yawSin;
    float pitchCos;
    float pitchSin;

    if (tracer->pending) {
        player->aiming = tracer->pending;
        player->aim = tracer->aim;
    }
    tracer->pending = 0;
    func_1A6C20(o, player);
    level = func_024EA8(11, player->slot)->level;
    level = ClampLevel(level);
    tuning = &D_003E6EF8[level];
    func_214FA8(D_003E7A28, tuning->model);
    func_070688(player, func_1A6940);
    tracer->timer -= 1.0f;
    if (o->active)
        func_0703C8(player);
    tracer->firing = 0;
    func_1A5808(o, tuning);
    SetIdle(o, o->active && func_0703C8(player) == 0);
    func_1A2DF8(o, tracer->beam, tuning);
    func_1A4460(tracer, tuning);
    if (tracer->smooth) {
        direction = &tracer->direction;
        yawTarget = tracer->yaw.target;
        yawValue = tracer->yaw.value;
        pitchTarget = tracer->pitch.target;
        pitchValue = tracer->pitch.value;
        yawDelta = yawValue - yawTarget;
        pitchDelta = pitchValue - pitchTarget;
        yawRate = tracer->yaw.rate;
        pitchRate = tracer->pitch.rate;
        yawStep = (yawRate + yawDelta * (0.6666667f * STEP)) * 0.5134171f;
        pitchStep = (pitchRate + pitchDelta * (0.6666667f * STEP)) * 0.5134171f;
        yawNext = yawStep + yawDelta * 0.5134171f;
        pitchNext = pitchStep + pitchDelta * 0.5134171f;
        yaw = yawNext + yawTarget;
        pitch = pitchNext + pitchTarget;
        yawFinal = yawStep - yawNext * (0.6666667f * STEP);
        pitchFinal = pitchStep - pitchNext * (0.6666667f * STEP);
        tracer->yaw.value = yaw;
        tracer->pitch.value = pitch;
        tracer->pitch.rate = pitchFinal;
        tracer->yaw.rate = yawFinal;
        yawCos = cosf(yaw);
        yawSin = Sin(yaw, yawCos);
        pitchCos = cosf(pitch);
        pitchSin = Sin(pitch, pitchCos);
        SetVec(direction, pitchCos * yawSin, -pitchSin, pitchCos * yawCos);
    }
    func_19FE48(o);
}
