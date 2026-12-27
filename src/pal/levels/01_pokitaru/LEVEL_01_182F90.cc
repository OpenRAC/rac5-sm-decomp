/* RAC5 role
 * Symbol: func_182F90
 * Name: UpdateLaserTracerScope
 * Kind: descriptive
 * Subsystem: Gadgets / Laser tracer
 * Confidence: high
 * Behavior: Runs one of four states of the laser tracer. Idle picks a target
 *   ahead of the player and opens the scope when fire is held and the player
 *   is free to use it. Opening turns the aim toward a target and raises the
 *   zoom to one. Firing spends ammunition, turns the aim from the stick and
 *   the pad buttons, pulls it toward the best target in a cone, and hands the
 *   angles to func_1820C0. Closing lowers the zoom to zero and returns to idle
 *   after a delay, or opens again when fire is held.
 * Evidence: The accepted owner update of the laser tracer passes the same
 *   object and tuning record. func_182988 searches a target inside a cone,
 *   func_1820C0 limits the heading and pitch against the scene, func_024628
 *   returns the gadget record whose count is lowered, and D_001F3FAC selects
 *   the button layout. The purpose of the three rate fields is only partly
 *   known.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x184300
 */

/* LEVEL_01.REL:0x184300 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct Axes {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
};

struct Cone {
    float width;
    float depth;
    float height;
};

struct Flags {
    unsigned int low;
    unsigned int high;
};

struct Player {
    Matrix transform;
    char pad040[0x94];
    unsigned int buttons;
    char pad0D8[0x20];
    int slot;
    char pad0FC[0x4A0];
    char *control;
};

struct Pad {
    char pad00[4];
    int held;
    char pad08[0x2C];
    float stick_y;
};

struct Gadget {
    char pad00[0x40];
    int ammo;
};

struct Settings {
    char pad00[0x24];
    int layout;
};

struct Tuning {
    float cost;
    float range;
};

struct Spring {
    float value;
    float rate;
    float target;
};

struct Beam {
    char pad00[0xA4];
    float length;
    char padA8[0x6C];
    float scale;
    char pad118[0x34];
};

struct Tracer {
    Player *player;
    float spent;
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
    Beam beam;
    float zoom;
    float zoom_target;
    char pad198[0xCC];
    float glow_rate;
    char pad268[0x28];
    float delay;
    float resistance;
};

struct Object {
    char pad00[0x45];
    unsigned char kind;
    unsigned char active;
    char pad47[0x11];
    Tracer *state;
};

extern "C" {
extern Settings *D_001F3FAC;
extern unsigned char D_001F3FC0;
extern Vec3 D_002229C0;
extern Cone D_002229D0;
extern Cone D_002229E0;
extern Cone D_002229F0;

extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);
extern int func_023CC8(Player *player);
extern Gadget *func_024628(int kind, int slot);
extern Matrix *func_03B410(Player *player);
extern Flags func_03BC48(Player *player);
extern int func_06AB80(Player *player);
extern int func_07CE90(char *control);
extern Pad *func_087EB0(int mask);
extern float func_088198(Pad *pad);
extern unsigned int func_088258(int held);
extern unsigned int func_088290(int held);
extern void func_123B48(Axes *out, Matrix *matrix);
extern void func_1264E0(Axes *out, float yaw, float pitch);
extern void func_1265C8(float *yaw, float *pitch, Vec3 *direction);
extern void func_126EB0(Vec3 *out, Matrix *matrix, Vec3 *point, int unused);
extern void func_128920(Axes *out, Axes *local, Matrix *matrix);
extern void func_17DE28(Beam *beam);
extern void func_17E628(Beam *beam);
extern int func_1820C0(Player *player, int test_only, float *out_yaw, float *out_pitch, float yaw, float pitch);
extern int func_182988(Vec3 *out, Matrix *origin, Axes *axes, Cone *cone, float range, float yaw, float pitch);
extern void func_182F38(Object *object);
extern int func_184778(Object *object, Player *player);
extern void func_1864F8(Object *object, Tuning *tuning);
extern void func_186500(Object *object, Tuning *tuning);
extern void func_186528(Object *object, Tuning *tuning);
extern void func_186540(Object *object, Tuning *tuning);
extern void func_186690(Object *object, Tuning *tuning);
extern void func_1866F8(Object *object, Tuning *tuning);
extern void func_186718(Object *object, Tuning *tuning);
extern void func_182F90(Object *object, Tuning *tuning);
}

static inline float Abs(float x)
{
    return fabsf(x);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Length(const Vec3 *v)
{
    return Sqrt(Dot(v, v));
}

static inline void Scale(Vec3 *out, float scale, const Vec3 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline bool Normalize(Vec3 *out, const Vec3 *v)
{
    float length = Dot(v, v);

    if (length < 2.3841858e-07f)
        return false;
    length = Sqrt(length);
    Scale(out, 1.0f / length, v);
    return true;
}

static inline const float &Smaller(const float &a, const float &b)
{
    return a < b ? a : b;
}

static inline const float &Larger(const float &a, const float &b)
{
    return b < a ? a : b;
}

static inline float Min(float a, float b)
{
    return (a + b - Abs(b - a)) * 0.5f;
}

static inline float Max(float a, float b)
{
    return (a + b + Abs(b - a)) * 0.5f;
}

static inline float Limit(float angle, float limit)
{
    float high = Abs(limit + angle);
    float sum = (angle - limit) + high;
    float rest = Abs(2.0f * limit - sum);

    return ((sum + 2.0f * limit) - rest) * 0.25f;
}

static inline bool SameSign(float a, float b)
{
    return !(a < 0.0f) != (b < 0.0f);
}

static inline void ToLocal(Vec3 *out, Matrix *matrix, Vec3 *point)
{
    func_126EB0(out, matrix, point, 0);
    Subtract(out, out, &D_002229C0);
}

static inline bool FindTarget(Vec3 *out, Matrix *matrix, Axes *axes, Cone *cone, float range, float yaw, float pitch)
{
    return func_182988(out, matrix, axes, cone, range, yaw, pitch);
}

static inline float SignedSquare(float x)
{
    float sign = 1.0f;

    if (x < 0.0f)
        sign = -1.0f;
    return x * x * sign;
}

static inline int Positive(int x)
{
    if (x <= 0)
        x = 0;
    return x;
}

static inline bool IsFiring(Player *player)
{
    return (D_001F3FAC->layout == 2 ? player->buttons & 0x2200 : player->buttons & 0x2000) && func_023CC8(player) && !D_001F3FC0;
}

static inline bool CanOpen(Object *object, Player *player)
{
    return IsFiring(player) && (func_03BC48(player).low & 0x20) && func_184778(object, player);
}

static inline void SpendAmmo(Tracer *tracer, Player *player, Tuning *tuning)
{
    Gadget *gadget = func_024628(11, player->slot);
    int spent;

    tracer->spent += tuning->cost;
    spent = (int)floorf(tracer->spent);
    gadget->ammo = Positive(gadget->ammo - spent);
    tracer->spent -= spent;
}

static inline void SetKind(Object *object, int kind)
{
    if (object && object->kind >= 4 && object->kind < 0xFE)
        object->kind = kind;
}

static inline void UpdateIdle(Object *object, Tuning *tuning)
{
    Tracer *tracer = object->state;
    Player *player = tracer->player;
    Matrix *matrix = func_03B410(player);
    Vec3 target;
    Axes axes;

    func_123B48(&axes, matrix);
    if (func_182988(&target, matrix, &axes, &D_002229D0, tuning->range, 0.0f, 0.0f)) {
        Vec4 delta;

        Subtract((Vec3 *)&delta, &target, (Vec3 *)&matrix->position);
        delta.y = 0.0f;
        tracer->pending = Normalize(&tracer->aim, (Vec3 *)&delta);
    }
    if (CanOpen(object, player) && !func_1820C0(player, 1, 0, 0, 0.0f, 0.0f)) {
        func_1864F8(object, tuning);
        tracer->zoom = 0.0f;
        tracer->zoom_target = 0.0f;
        func_186500(object, tuning);
    }
}

static inline void UpdateOpening(Object *object, Tuning *tuning)
{
    Tracer *tracer = object->state;
    Player *player = tracer->player;
    Matrix *matrix = func_03B410(player);
    Vec3 target;
    Axes axes;

    func_123B48(&axes, matrix);
    if (func_182988(&target, matrix, &axes, &D_002229E0, tuning->range, 0.0f, 0.0f)) {
        Vec3 local;
        Vec3 direction;

        ToLocal(&local, matrix, &target);
        if (Normalize(&direction, &local)) {
            float yaw;
            float pitch;

            func_1265C8(&yaw, &pitch, &direction);
            tracer->yaw.target = Limit(yaw, 1.0471976f);
            tracer->pitch.target = Limit(pitch, 0.45378563f);
        }
    }
    SpendAmmo(tracer, player, tuning);
    tracer->zoom = Smaller(tracer->zoom + (0.25f * STEP), 1.0f);
    tracer->zoom_target = 1.0f;
    if (tracer->zoom == 1.0f && !func_07CE90(player->control)) {
        func_186528(object, tuning);
        func_186540(object, tuning);
    } else if (!IsFiring(player)) {
        func_186528(object, tuning);
        func_1866F8(object, tuning);
    }
}

static inline void UpdateFiring(Object *object, Tuning *tuning)
{
    Tracer *tracer = object->state;
    Player *player = tracer->player;
    Pad *pad;
    int held;

    SpendAmmo(tracer, player, tuning);
    pad = func_087EB0(2);
    held = pad->held;
    if (!IsFiring(player)) {
        func_186690(object, tuning);
        func_1866F8(object, tuning);
        return;
    }
    if (tracer->smooth && !func_06AB80(player)) {
        float turn = -func_088198(pad) * (0.026179941f * STEP);
        float tilt;
        float yaw;
        float pitch;
        float speed;

        if (func_088258(held))
            turn += (0.026179941f * STEP);
        if (func_088290(held))
            turn -= (0.026179941f * STEP);
        turn = Limit(turn, (0.026179941f * STEP));
        yaw = Limit(tracer->yaw.target + turn, 1.0471976f);
        tilt = SignedSquare(pad->stick_y);
        if (held & 0x40)
            tilt += 1.0f;
        if (held & 0x10)
            tilt -= 1.0f;
        tilt = Limit(tilt, 1.0f);
        if (SameSign(tilt, tracer->pitch.target))
            speed = (1.0f - Abs(tracer->pitch.target) * 2.2036836f) * (0.014544412f * STEP) + (0.0029088825f * STEP);
        else
            speed = (0.014544412f * (STEP * STEP));
        tilt *= speed;
        pitch = Limit(tracer->pitch.target + tilt, 0.45378563f);
        if (Abs(turn) < (0.002617994f * 30.0f / 25.0f) && Abs(tilt) < speed * 0.1f)
            tracer->resistance = 0.0f;
        if (tracer->beam.length != 0.0f) {
            Matrix *matrix = func_03B410(player);
            Axes local_axes;
            Axes axes;
            Vec3 target;

            func_1264E0(&local_axes, yaw, pitch);
            func_128920(&axes, &local_axes, matrix);
            if (FindTarget(&target, matrix, &axes, &D_002229F0, Min(tracer->beam.length + 2.0f, tuning->range), turn, tilt)) {
                Vec3 local;
                Vec3 direction;
                float target_yaw;
                float target_pitch;
                float limit;
                float yaw_step;
                float pitch_step;
                float weight;

                ToLocal(&local, matrix, &target);
                Scale(&direction, 1.0f / Length(&local), &local);
                func_1265C8(&target_yaw, &target_pitch, &direction);
                limit = Max(Abs(turn), Abs(tilt));
                yaw_step = Limit(target_yaw - tracer->yaw.target, limit);
                pitch_step = Limit(target_pitch - tracer->pitch.target, limit);
                if ((!SameSign(turn, yaw_step) && Abs(turn) > (0.013089971f * STEP)) || (!SameSign(tilt, pitch_step) && Abs(tilt) > speed * 0.5f))
                    tracer->resistance = Smaller(tracer->resistance + 0.2f, 1.0f);
                else
                    tracer->resistance = Larger(tracer->resistance - 0.2f, 0.0f);
                weight = 1.0f - tracer->resistance;
                turn = Limit(turn + yaw_step * weight * 0.9f, 1.0471976f);
                tilt = Limit(tilt + pitch_step * Min(weight * 1.5f, 1.0f), 0.45378563f);
                yaw = tracer->yaw.target + turn;
                pitch = tracer->pitch.target + tilt;
            } else {
                tracer->resistance = 0.0f;
            }
        }
        func_1820C0(player, 0, &tracer->yaw.target, &tracer->pitch.target, yaw, pitch);
    }
    if (tracer->beam.scale == 0.0f) {
        tracer->delay -= 1.0f;
        if (tracer->delay < 0.0f) {
            func_17DE28(&tracer->beam);
            tracer->delay = (2.0f / STEP);
        }
    }
}

static inline void Reopen(Object *object, int active)
{
    Tracer *tracer = object->state;

    object->active = active;
    object->kind = 11;
    tracer->glow_rate = 0.08f;
}

static inline void UpdateClosing(Object *object, Tuning *tuning)
{
    Tracer *tracer = object->state;
    Player *player = tracer->player;

    tracer->zoom = Larger(tracer->zoom - (0.25f * STEP), 0.0f);
    tracer->zoom_target = 0.0f;
    if (tracer->zoom == 0.0f) {
        tracer->delay -= 1.0f;
        if (tracer->delay <= 0.0f) {
            func_186718(object, tuning);
            object->active = 0;
            func_17E628(&object->state->beam);
            SetKind(object, 0);
            func_182F38(object);
            return;
        }
    }
    if (IsFiring(player)) {
        func_186718(object, tuning);
        Reopen(object, 1);
    }
}

void func_182F90(Object *object, Tuning *tuning)
{
    switch (object->active) {
    case 0:
        UpdateIdle(object, tuning);
        break;
    case 1:
        UpdateOpening(object, tuning);
        break;
    case 2:
        UpdateFiring(object, tuning);
        break;
    case 3:
        UpdateClosing(object, tuning);
        break;
    }
}
