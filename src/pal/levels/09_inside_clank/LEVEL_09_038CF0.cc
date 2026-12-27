/* RAC5 role
 * Symbol: func_038CF0
 * Name: Hero::updateUpperBodyPose
 * Kind: inferred
 * Subsystem: Player / Upper body aim
 * Confidence: medium
 * Behavior: Default pose callback of the player's upper body. It takes the
 *   horizontal direction of the camera, or of the default view D_002019C0, and
 *   computes how far the body must turn to it or to the aim direction. While
 *   the player strafes with a weapon it also asks for the turn-in-place state
 *   0x34 when the angle is larger than 120 degrees, and leaves that state
 *   below 110 degrees. The turn is smoothed into the arm rotation. Seven angle
 *   joints of the pose (pitch, roll, yaw, sway, turn, lean, body) hold the
 *   rest: six of them move to their targets with damped springs, at most two
 *   steps per call, and are multiplied into the two joint rotations and the
 *   start rotation. At the end it stores the side direction used for movement:
 *   the camera direction without its up part while strafing, else the heading
 *   turned by the arm angle.
 * Evidence: The Laser Tracer update LEVEL_01_184430.c installs func_038CF0
 *   at the same method slot when it stops firing, in place of its own pose
 *   callback, and that callback writes the same block at 0x36C of the player.
 *   The spring step is the one of LEVEL_01_0550E0.c. func_11CE90 returns the
 *   angle between two vectors, func_11C6E8 builds a quaternion from an axis
 *   and an angle, func_11C288 multiplies two of them. Joint names are chosen
 *   from their axes and are inferred.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x038E20
 */

/* LEVEL_09.REL:0x038E20 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float angle;
    float target;
    float rate;
    float stiffness;
    float damping;
    float limit;
} Joint;

typedef struct {
    char pad000[0x26];
    u8 tracking;
    char pad027;
    Vec3 forward;
    Vec4 start;
    char pad044[0x34];
    Vec4 arm;
    Vec4 previous;
    float blend;
    Vec4 first;
    char pad0AC[0x34];
    Vec4 second;
    char pad0F0[0x34];
    Joint pitch;
    Joint roll;
    Joint yaw;
    Joint turn;
    Joint sway;
    Joint lean;
    Joint body;
} Pose;

typedef struct {
    Matrix matrix;
    char pad040[0x94];
    int buttons;
    char pad0D8[4];
    float stick_x;
    float stick_y;
    char pad0E4[0x1C];
    short state;
    short next_state;
    char pad104[0xD0];
    Vec4 look;
    char pad1E4[0x1C];
    Vec4 heading;
    Vec4 target;
    char pad220[0x50];
    float speed;
    char pad274[0x34];
    Vec3 side;
    Vec3 aim;
    float idle_time;
    Vec3 aim_up;
    Vec3 aim_side;
    char pad2DC[0x90];
    Pose pose;
    char pad538[0x64];
    Matrix *body;
    char pad5A0[4];
    int gadget;
    char pad5A8[0x3B8];
    union {
        u64 flags;
        struct {
            u64 bits00 : 33;
            u64 moving : 1;
            u64 bits34 : 10;
            u64 controlled : 1;
            u64 bits45 : 4;
            u64 aiming : 1;
            u64 bits50 : 2;
            u64 strafing : 1;
            u64 bits53 : 5;
            u64 busy : 1;
            u64 bits59 : 5;
        };
    };
    char pad968[0x38];
    int weapon;
    char pad9A4[0x29];
    u8 armed;
} Player;

typedef struct {
    char pad00[0xE4];
    Player *player;
} Model;

typedef struct {
    char pad00[0x48];
    Model *model;
} Object;

extern "C" {
extern float D_001D909C;
extern float D_0021C7CC;
extern Matrix D_002019C0;
extern Vec4 D_00201A88;
extern Vec4 D_00201A98;
extern Vec4 D_00201AA8;

extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern float fmodf(float x, float y);
extern Matrix *func_0011D8(void);
extern int func_022CC8(Player *player);
extern void func_036610(Object *object);
extern int func_0798C0(Matrix *body);
extern void func_11A968(Vec4 *out, float *blend, const Vec4 *target, float rate, float step);
extern void func_11C288(Vec4 *out, const Vec4 *a, const Vec4 *b);
extern void func_11C6E8(Vec4 *out, const Vec4 *axis, float angle);
extern float func_11CE90(const void *a, const void *b, int normalized);
extern void func_11D648(Vec3 *out, const Vec4 *in, const Vec4 *axis, float angle);
extern u32 func_1D50E0(float x);
void func_038CF0(Object *object);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Dot(const Vec4 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Dot4(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float DotUp(const Vec3 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Normalize(Vec4 *v)
{
    float inverse = 1.0f / Sqrt(v->x * v->x + v->y * v->y + v->z * v->z);

    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
}

static inline void NormalizeOr(Vec4 *v, const Vec4 *fallback)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 2.3841858e-07f) {
        Copy(v, fallback);
    } else {
        float inverse = 1.0f / Sqrt(squared);

        v->x = inverse * v->x;
        v->y = inverse * v->y;
        v->z = inverse * v->z;
    }
}

static inline const Matrix *GetView(void)
{
    return func_0011D8() ? func_0011D8() : &D_002019C0;
}

static inline const u32 &Min(const u32 &a, const u32 &b)
{
    return a < b ? a : b;
}

static inline void WrapAngle(float *angle)
{
    if (*angle > 3.1415927f) {
        *angle -= 6.2831855f;
    } else if (*angle < -3.1415927f) {
        *angle += 6.2831855f;
    }
}

static inline float WrapValue(float angle)
{
    if (angle > 3.1415927f) {
        angle -= 6.2831855f;
    } else if (angle < -3.1415927f) {
        angle += 6.2831855f;
    }
    return angle;
}

static inline void SpringAngle(float *angle, float *rate, float target, float stiffness, float damping, float limit)
{
    u32 count = Min(func_1D50E0(D_001D909C * 59.998802f), 2);

    for (u32 i = 0; i < count; i++) {
        float next = WrapValue(target - *angle);

        *rate = next * stiffness - *rate * damping;
        if (*rate > limit) {
            *rate = limit;
        } else if (*rate < -limit) {
            *rate = -limit;
        }
        *angle += *rate;
        WrapAngle(angle);
    }
}

static inline float NormalizeAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f) {
        angle += 6.2831855f;
    } else if (angle >= 3.1415927f) {
        angle -= 6.2831855f;
    }
    return angle;
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float Length(const Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline float SignedAngle(const Vec4 *a, const Vec3 *b, const Vec4 *axis, Vec4 *cross)
{
    float length;
    float sign;

    Cross(cross, a, b);
    length = Length(cross);
    sign = 1.0f;
    if (Dot4(axis, cross) < 0.0f) {
        sign = -1.0f;
    }
    return atan2f(length * sign, Dot(a, b));
}

static inline float Lerp(float from, float to, float t)
{
    return from + (to - from) * t;
}

static inline float Radians(float degrees)
{
    return degrees * 3.1415927f / 180.0f;
}

static inline int GetFlag(u64 flags, int bit)
{
    return (int)(flags >> bit) & 1;
}

static inline bool IsStrafing(const Player *player)
{
    return GetFlag(player->flags, 52);
}

static inline bool HasWeapon(const Player *player)
{
    return !GetFlag(player->flags, 58) && player->weapon != 1;
}

static inline bool HasGadget(const Player *player)
{
    return player->gadget && player->armed && player->weapon != 1;
}

static inline void CopyAim(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Store(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void GetRight(Vec3 *out, const Vec4 *q)
{
    Set(out, 1.0f - 2.0f * (q->y * q->y + q->z * q->z), 2.0f * (q->x * q->y + q->z * q->w), 2.0f * (q->x * q->z - q->y * q->w));
}

static inline void Scale(Vec3 *out, const Vec4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static inline void Subtract(Vec3 *v, const Vec3 *a)
{
    v->x -= a->x;
    v->y -= a->y;
    v->z -= a->z;
}

void func_038CF0(Object *object)
{
    int turned = 0;
    Vec4 direction;
    Vec4 value;
    Vec4 step;
    Vec3 right;
    const Vec4 *facing;
    Player *player;
    Pose *pose;
    float turn;
    float pitch;
    float roll;
    float lean;
    float angle;

    func_036610(object);
    player = object->model->player;
    Copy(&direction, &GetView()->forward);
    direction.y = 0.0f;
    NormalizeOr(&direction, &D_00201A88);
    pose = &player->pose;
    facing = &direction;
    turn = 0.0f;
    if (IsStrafing(player) && player->controlled && HasWeapon(player)) {
        float side;

        turned = 1;
        side = 0.0f; /* FAKEMATCH: the value is set again before it is read; it only decides how retail builds a zero; without it 616 of 1440 words differ */
        if (player->state == 0x34) {
            float dot;

            Normalize(&player->heading);
            if (player->aiming) {
                angle = func_11CE90(facing, &player->aim, 1); /* computed and not used: the look angle replaces it below */
                dot = Dot(&player->body->right, &player->aim);
                if (dot < 0.0f) { /* FAKEMATCH: the angle is set again before it is read, and retail does not hold this test; the code around it is ordered by it; without it 101 of 1440 words differ */
                    angle = -angle;
                }
                side = func_11CE90(facing, &player->look, 1);
                if (side < 1.9198622f) {
                    player->next_state = 2;
                }
                turn = func_11CE90(&player->aim, &player->heading, 1);
                dot = Dot(&player->body->right, &player->aim);
                if (dot < 0.0f) {
                    turn = -turn;
                }
            } else {
                side = func_11CE90(facing, &player->look, 1);
                if (side < 1.9198622f) {
                    player->next_state = 2;
                }
                turn = func_11CE90(facing, &player->body->forward, 1);
                if (Dot4(&player->body->right, facing) < 0.0f) {
                    turn = -turn;
                }
                pose->body.rate = 0.0f;
                pose->body.angle = turn;
            }
        } else {
            float distance = 0.0f; /* FAKEMATCH: the first value is never read; it only changes the order of the code around it; without it 67 of 1440 words differ */

            Normalize(&player->heading);
            if (player->aiming) {
                turn = func_11CE90(&player->aim, &player->heading, 1);
                distance = func_11CE90(facing, &player->heading, 1);
                side = Dot(&player->body->right, &player->aim);
            } else {
                turn = func_11CE90(facing, &player->body->forward, 1);
                distance = turn;
                if ((player->buttons & 0x20) || player->stick_x < 0.0f) {
                    if (func_022CC8(player) == 3 && player->weapon == 10) {
                        turn += -0.34906587f;
                    }
                }
                if (player->buttons & 0x300) {
                    player->strafing = 0;
                }
                side = Dot4(&player->body->right, facing);
                if (side < 0.0f) {
                    pose->body.angle = -turn;
                } else {
                    pose->body.angle = turn;
                }
                pose->body.rate = 0.0f;
            }
            if (player->state == 2 || player->state == 0 || player->state == 0x1E || player->state == 0x17 || player->state == 0x48
                || player->state == 0x45 || player->state == 0x3E || player->state == 0x38) {
                if (((player->buttons & 0x40) || player->stick_y < 0.0f) && player->weapon != 1) {
                    if (distance > 2.0943952f) {
                        player->idle_time = 0.0f;
                        player->next_state = 0x34;
                    } else if (player->idle_time >= 25.000498f) {
                        Normalize(&player->target);
                        if (func_11CE90(facing, &player->target, 1) > 2.0943952f
                            && func_11CE90(&player->heading, &player->target, 1) > 1.5707964f) {
                            player->idle_time = 0.0f;
                            player->next_state = 0x34;
                        }
                    }
                }
            }
            if (side < 0.0f) {
                turn = -turn;
            }
        }
        if (pose->tracking) {
            value.x = player->body->forward.x;
            value.y = 0.0f;
            value.z = player->body->forward.z;
            angle = SignedAngle(&value, &pose->forward, &D_00201A88, &step);
            func_11C6E8(&step, &D_00201A98, angle);
            func_11C288(&pose->arm, &step, &pose->arm);
        }
        pose->tracking = 1;
        pose->forward.x = player->body->forward.x;
        pose->forward.z = player->body->forward.z;
    } else if (player->aiming) {
        turn = func_11CE90(&player->aim, &player->matrix.forward, 1);
        if (Dot(&player->matrix.right, &player->aim) < 0.0f) {
            turn = -turn;
        }
    }
    func_11C6E8(&pose->previous, &D_00201A98, turn);
    func_11A968(&pose->arm, &pose->blend, &pose->previous, (0.33333334f * STEP), D_0021C7CC);
    pose->start = pose->arm;
    if (func_022CC8(player) == 5 && player->armed && player->aiming && player->state != 0x1F) {
        CopyAim(&value, &player->aim);
        value.w = 0.0f;
        roll = func_11CE90(&player->aim_side, &value, 1);
        pitch = -func_11CE90(&player->aim_up, &value, 1);
    } else {
        roll = 0.0f;
        pitch = 0.0f;
    }
    SpringAngle(&pose->pitch.angle, &pose->pitch.rate, pitch, pose->pitch.stiffness, pose->pitch.damping, pose->pitch.limit);
    func_11C6E8(&pose->first, &D_00201AA8, pose->pitch.angle);
    SpringAngle(&pose->sway.angle, &pose->sway.rate, pose->sway.target, pose->sway.stiffness, pose->sway.damping, pose->yaw.limit);
    SpringAngle(&pose->yaw.angle, &pose->yaw.rate, pose->yaw.target, pose->yaw.stiffness, pose->yaw.damping, pose->yaw.limit);
    angle = NormalizeAngle(pose->yaw.angle + pose->sway.angle);
    func_11C6E8(&value, &D_00201A98, angle);
    func_11C288(&pose->first, &pose->first, &value);
    SpringAngle(&pose->roll.angle, &pose->roll.rate, roll, pose->roll.stiffness, pose->roll.damping, pose->roll.limit);
    func_11C6E8(&pose->second, &D_00201AA8, pose->roll.angle);
    SpringAngle(&pose->turn.angle, &pose->turn.rate, pose->turn.target, pose->turn.stiffness, pose->turn.damping, pose->turn.limit);
    func_11C6E8(&value, &D_00201A98, pose->turn.angle);
    func_11C288(&pose->second, &pose->second, &value);
    lean = 0.0f;
    if (func_022CC8(player) == 3) {
        if ((player->state == 0 || player->state == 0x38) && player->weapon != 10) {
            lean = 0.2617994f;
        } else if (func_0798C0(player->body) == 0x40) {
            lean = 0.5235988f;
        } else if (IsStrafing(player)) {
            if ((player->buttons & 0x20) || player->stick_x < 0.0f) {
                lean = 0.2617994f;
            }
        }
    } else if (player->speed != 0.0f && func_022CC8(player) == 5 && player->moving && HasGadget(player)) {
        if (!IsStrafing(player) || (IsStrafing(player) && ((player->buttons & 0x10) || player->stick_y > 0.0f))) {
            float speed = player->speed;
            float tilt = 0.0f; /* FAKEMATCH: the first value is never read; both branches below set it, and it only changes the code around them; without it the code is 8 bytes longer */

            if (speed < 0.108f) {
                tilt = Radians(Lerp(0.0f, -20.0f, speed / 0.108f));
            } else {
                tilt = -0.34906587f;
            }
            lean = tilt;
        }
    }
    SpringAngle(&pose->lean.angle, &pose->lean.rate, lean, pose->lean.stiffness, pose->lean.damping, pose->lean.limit);
    func_11C6E8(&value, &D_00201A88, pose->lean.angle);
    func_11C288(&pose->start, &pose->start, &value);
    if (turned) {
        Store(&player->side, facing);
        Scale(&right, &player->matrix.up, DotUp(&player->side, &player->matrix.up));
        Subtract(&player->side, &right);
    } else {
        GetRight(&right, &pose->arm);
        angle = atan2f(right.y, right.x);
        func_11D648(&player->side, &player->heading, &D_00201A88, angle);
    }
}
