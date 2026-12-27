/* RAC5 role
 * Symbol: func_04EEF8
 * Name: UpdateFlightControls
 * Kind: inferred
 * Subsystem: Player / Flight mode
 * Confidence: high
 * Behavior: Reads the pad and updates the flight controls of the player for
 *   one frame. It turns stick and buttons into a turn and a pitch input,
 *   starts and advances rolls and loops until a full turn is done, spends fuel
 *   for thrust, and handles the fire button and its delays. It then turns the
 *   heading around the vertical axis, unless that would point it further away
 *   from the followed object, moves the pitch toward its target within the
 *   limits of the current mode, and rebuilds the heading as a unit vector.
 * Evidence: It works on the flight record D_001810A8, which
 *   LEVEL_01:0x05D5C0 and 0x062310 reset and use, and on three handling rows
 *   at D_00149558, D_00149590 and D_001495C8. func_06C590 returns the pad
 *   record, func_06C938 and func_06C970 test left and right buttons, and
 *   func_052AE8 changes the player mode. The meaning of the effect passed to
 *   the three stub calls is not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x04EFF0
 */

/* LEVEL_15.REL:0x04EFF0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float value;
    float target;
    float velocity;
    float gain;
    float damping;
    float limit;
} Smoother;

typedef struct Effect Effect;

typedef struct {
    char pad00[0x2C];
    Effect *effect;
} RouteTable;

typedef struct {
    char pad00[0x54];
    RouteTable *table;
} Setup;

typedef struct {
    char pad000[0x50];
    Smoother smoothers[9];
    char pad128[0x130 - 0x128];
    float fuel;
    char pad134[0x140 - 0x134];
    float loops;
    float rolls;
    char pad148[0x154 - 0x148];
    float pitch;
    char pad158[2];
    u8 trick;
    char pad15B[0x168 - 0x15B];
    Setup *setup;
    char pad16C[0x198 - 0x16C];
    float speed;
    char pad19C[0x1A0 - 0x19C];
    float dive_time;
    float fire_delay;
    char pad1A8[4];
    float fire_time;
    char pad1B0[5];
    u8 dive;
    u8 pad1B6;
    u8 thrust;
} FlightState;

typedef struct {
    float f00;
    float f04;
    float f08;
    float pitch;
    float pitch_gain;
    float pitch_damping;
    float f18;
    float turn;
    char pad20[0x38 - 0x20];
} Handling;

typedef struct {
    int pad00;
    int buttons;
    u8 stick_x;
    char pad09[0x34 - 0x09];
    float stick_y;
} Pad;

typedef struct {
    char pad00[8];
    u8 flags;
    char pad09[0x24 - 0x09];
    int layout;
} Controls;

typedef struct {
    char pad00[0xE];
    u8 rumble;
} Feedback;

typedef struct {
    Matrix matrix;
    char pad040[0x108 - 0x40];
    u16 mode;
    char pad10A[0x200 - 0x10A];
    Vec3 heading;
    char pad20C[0x23C - 0x20C];
    float push;
} Player;

extern FlightState D_001810A8;
extern Handling D_00149558;
extern Handling D_00149590;
extern Handling D_001495C8;
extern Feedback D_001790B0;
extern Controls *D_00148C2C;
extern Vec3 D_0016C608;
extern float D_00143F04;
extern float D_0014954C;
extern int D_00149550;

extern float fabsf(float);
extern float sqrtf(float);
extern float tanf(float);
extern Matrix *func_000CC0(void);
extern int func_023BC8(u32);
extern void func_02F6D8(Player *);
extern void func_052AE8(Player *, u8, u8);
extern void func_0534D8(float);
extern void func_06C4C8(u32);
extern Pad *func_06C590(int);
extern float func_06C7D0(int, int);
extern u32 func_06C938(int);
extern u32 func_06C970(int);
extern void func_0E9DF0(Vec3 *, Vec3 *, Vec3 *, float);
extern void func_0F4E50(void);
extern void func_0F4E58(void);
extern int func_0F4E78(Effect *, float);
extern double func_13F5D8(double, double);
extern double func_13F640(double, double);
extern int func_13FB68(double, double);
extern float func_13FD48(double);
extern u32 func_13FF70(float);
extern double func_140038(float);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float LengthXZ(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static inline float Dot(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Sub(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Normalize(Vec3 *v)
{
    float d = LengthSquared(v);
    float scale;

    if (d < 2.3841858e-07f)
        return;
    d = Sqrt(d);
    scale = 1.0f / d;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline float ClampTo(float x, float high)
{
    x += fabsf(x);
    return (x + high * 2.0f - fabsf(high * 2.0f - x)) * 0.25f;
}

static inline int *MinRef(int *a, int *b)
{
    return *a < *b ? a : b;
}

static inline u32 *MinRefU(u32 *a, u32 *b)
{
    return *a < *b ? a : b;
}

static inline int Steps(void)
{
    int n = (int)(D_00143F04 * 59.998802f);
    int max = 2;

    return *MinRef(&n, &max);
}

static inline u32 StepsU(void)
{
    u32 n = func_13FF70(D_00143F04 * 59.998802f);
    u32 max = 2;

    return *MinRefU(&n, &max);
}

static inline void Step(float *value, float *velocity, float target, float gain, float damping, float limit)
{
    int n = Steps();
    int i;

    for (i = 0; i < n; i++) {
        *velocity = (target - *value) * gain - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
    }
}

static inline void StepAngle(float *value, float *velocity, float target, float gain, float damping, float limit)
{
    u32 n = StepsU();
    u32 i;

    for (i = 0; i < n; i++) {
        float difference = target - *value;

        if (difference > 3.1415927410125732f)
            difference -= 6.2831854820251465f;
        else if (difference < -3.1415927410125732f)
            difference += 6.2831854820251465f;
        *velocity = difference * gain - *velocity * damping;
        if (*velocity > limit)
            *velocity = limit;
        else if (*velocity < -limit)
            *velocity = -limit;
        *value += *velocity;
        if (*value > 3.1415927410125732f)
            *value -= 6.2831854820251465f;
        else if (*value < -3.1415927410125732f)
            *value += 6.2831854820251465f;
    }
}

static inline float Follow(Smoother *s, float t)
{
    return Lerp(s->value, s->target, t);
}

void func_04EEF8(Player *player)
{
    Vec3 delta;
    Effect *effect = 0;
    int trick;
    int boost;
    int moving;
    int slow;
    Pad *pad;
    Matrix *other;
    Handling *handling;
    float x;
    float y;
    float follow;

    if (D_001810A8.setup->table)
        effect = D_001810A8.setup->table->effect;
    trick = 0;
    func_06C4C8(0x2000);
    pad = func_06C590(0x2000);
    if (player->mode == 3 && (pad->buttons & 0x100))
        trick = D_001810A8.trick == 0;
    boost = 0;
    if ((pad->buttons & 0xA000) && D_001810A8.fuel > 0.0f && (D_00149550 <= 0 || D_0014954C != 0.0f))
        boost = 1;
    moving = D_001810A8.speed > 0.0f;
    slow = D_001810A8.speed < 1.75f;
    if (D_001810A8.thrust == 0 && (pad->buttons & 0xA000) && D_001810A8.fuel <= 0.0f)
        D_001810A8.thrust = 1;
    else if (D_001810A8.thrust == 0 && boost)
        D_001810A8.thrust = 2;
    if (D_001810A8.thrust != 0 && !(pad->buttons & 0xA000)) {
        if (D_001810A8.thrust == 1)
            ((void (*)(Effect *))func_0F4E58)(effect);
        D_001810A8.thrust = 0;
    }

    if (func_06C938(pad->buttons)) {
        x = -1.0f;
    } else if (func_06C970(pad->buttons)) {
        x = 1.0f;
    } else {
        x = func_06C7D0(pad->stick_x, 0x10);
        if (func_023BC8(4))
            x = -x;
    }
    if (pad->buttons & 0x10)
        y = -1.0f;
    else if (pad->buttons & 0x40)
        y = 1.0f;
    else
        y = pad->stick_y;
    if (((D_00148C2C->flags ^ 1) & 1) && player->mode == 3)
        y = -y;
    if (D_00149550 > 0 && D_0014954C == 0.0f) {
        y = 0.0f;
        x = 0.0f;
    }
    if ((u32)(D_001790B0.rumble - 1) < 0x3F && moving)
        D_001790B0.rumble = 0x80;

    if (trick) {
        if (x >= 1.0f)
            D_001810A8.trick = 2;
        else if (x <= 1.0f)
            D_001810A8.trick = 1;
        else if (y >= 1.0f)
            D_001810A8.trick = 3;
    }
    if (D_001810A8.trick == 1 || D_001810A8.trick == 2) {
        float value = D_001810A8.smoothers[6].value;
        float target = D_001810A8.trick == 1 ? -6.2831854820251465f : 6.2831854820251465f;
        float before = target - value;
        float left;

        Step(&D_001810A8.smoothers[6].value, &D_001810A8.smoothers[6].velocity, target, D_001810A8.smoothers[6].gain, D_001810A8.smoothers[6].damping, D_001810A8.smoothers[6].limit);
        left = target - D_001810A8.smoothers[6].value;
        if (left * before < 0.0f || left < 0.001f) {
            func_0534D8(0.0f);
            D_001810A8.trick = 0;
            D_001810A8.rolls += 1.0f;
            D_001810A8.smoothers[6].value = 0.0f;
            D_001810A8.smoothers[6].velocity = 0.0f;
        }
    }
    if (D_001810A8.trick == 3) {
        float value = D_001810A8.smoothers[7].value;
        float target = 6.2831854820251465f;
        float left;

        Step(&D_001810A8.smoothers[7].value, &D_001810A8.smoothers[7].velocity, target, D_001810A8.smoothers[7].gain, D_001810A8.smoothers[7].damping, D_001810A8.smoothers[7].limit);
        left = target - D_001810A8.smoothers[7].value;
        if (left * (target - value) < 0.0f || left < 0.001f) {
            func_0534D8(0.0f);
            D_001810A8.trick = 0;
            D_001810A8.loops += 1.0f;
            D_001810A8.smoothers[7].value = 0.0f;
            D_001810A8.smoothers[7].velocity = 0.0f;
        }
    }

    if (D_001810A8.trick)
        handling = &D_00149558;
    else if (player->mode == 3)
        handling = &D_00149590;
    else
        handling = &D_001495C8;
    if (boost && slow) {
        ((void (*)(Effect *))func_0F4E50)(effect);
        D_001810A8.fuel = ClampTo(D_001810A8.fuel - 12.5f, 500.0f);
        if (D_001810A8.speed < 12.5f)
            D_001810A8.speed = 12.5f;
    }
    if ((D_00148C2C->layout == 2 ? pad->buttons & 0x4100 : pad->buttons & 0x4000) && D_001810A8.fire_delay <= 0.0f) {
        if (player->mode == 2)
            func_052AE8(player, player->mode, 4);
        else if (D_001810A8.fire_time <= 0.0f)
            D_001810A8.fire_time = (9.0f / STEP);
    } else if (player->mode == 2 && D_001810A8.fire_time > 0.0f) {
        func_052AE8(player, player->mode, 4);
    }
    if (D_001810A8.dive) {
        D_001810A8.dive = 0;
        D_001810A8.dive_time = (80.00159454345703f / STEP);
    }
    func_02F6D8(player);

    other = func_000CC0();
    if (trick && D_001810A8.trick)
        D_001810A8.smoothers[0].target = 0.0f;
    else
        D_001810A8.smoothers[0].target = -x * handling->turn;
    follow = 0.9f;
    if (other) {
        Sub(&delta, &player->matrix.position, &other->position);
        if (Sqrt(delta.x * delta.x + delta.y * delta.y) < 3.5f) {
            follow = 0.45f;
            if (player->push > 0.8f)
                player->push = 0.8f;
        }
    }
    D_001810A8.smoothers[0].value = Follow(&D_001810A8.smoothers[0], follow);
    if (fabsf(D_001810A8.smoothers[0].value) >= 0.0001f) {
        float before = other ? Dot(&player->heading, &other->forward) : 1.0f;
        float after;

        func_0E9DF0(&delta, &player->heading, &D_0016C608, D_001810A8.smoothers[0].value);
        after = other ? Dot(&delta, &other->forward) : 1.0f;
        Normalize(&delta);
        if (before > 0.2f || after > before)
            Copy(&player->heading, &delta);
    }

    D_001810A8.smoothers[1].gain = handling->pitch_gain;
    D_001810A8.smoothers[1].damping = handling->pitch_damping;
    D_001810A8.smoothers[1].limit = 100000.0f;
    D_001810A8.smoothers[1].target = y * handling->pitch;
    if (trick && D_001810A8.trick) {
        D_001810A8.smoothers[1].target = 0.0f;
    } else if (D_001810A8.dive_time != 0.0f) {
        D_001810A8.smoothers[1].target = D_00149590.pitch;
    } else {
        double distance = func_140038(D_001810A8.pitch - y);
        double zero = 0.0;
        int sign = func_13FB68(distance, zero);
        float from = D_001810A8.pitch;

        if (sign < 0)
            distance = func_13F5D8(zero, distance);
        D_001810A8.pitch = Lerp(from, y, Lerp((0.08f * STEP), (0.03f * STEP), func_13FD48(func_13F640(distance, 0.5))));
        D_001810A8.smoothers[1].target = D_001810A8.pitch * handling->pitch;
    }
    if (func_0F4E78(D_001810A8.setup->table->effect, 0.2f) == 0) {
        float top = 0.0f;

        if (D_001810A8.smoothers[1].target > top)
            D_001810A8.smoothers[1].target = top;
    }
    StepAngle(&D_001810A8.smoothers[1].value, &D_001810A8.smoothers[1].velocity, D_001810A8.smoothers[1].target, D_001810A8.smoothers[1].gain, D_001810A8.smoothers[1].damping, D_001810A8.smoothers[1].limit);
    player->heading.y = LengthXZ(&player->heading) * tanf(D_001810A8.smoothers[1].value);
    Normalize(&player->heading);
}
