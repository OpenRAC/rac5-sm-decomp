/* RAC5 role
 * Symbol: func_032A00
 * Name: UpdateUpperBodyPose
 * Kind: inferred
 * Subsystem: Player / Upper body aim
 * Confidence: medium
 * Behavior: Turns the upper body of a player. While the player is locked to
 *   a view it measures the angle from the stick direction, or from the aim
 *   direction, to the body, signs it by the side it lies on, and asks for
 *   state 0x34 above 120 degrees and for state 2 below 110 degrees. The angle
 *   becomes a rotation about the up axis that the body follows smoothly. Six
 *   more angles for waist, head, recoil and lean follow their targets with
 *   damped springs, at most two steps per call, and are multiplied into the
 *   joint rotations. At the end it stores the side direction used for
 *   movement.
 * Evidence: func_0DBA60 returns the angle between two vectors, func_0DB2B8
 *   builds a rotation from an axis and an angle, func_0DAE58 multiplies two
 *   rotations and func_0D9FF0 moves one toward another. The spring steps count
 *   frames of D_000FD40C seconds. func_01E308 returns the class of the held
 *   gadget; the lean is 15 or 30 degrees for class 3 and follows a kick of up
 *   to 20 degrees for class 5. Joint names are inferred from the rotation axes
 *   and the order of use; no caller is decompiled.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x032A90
 */

/* LEVEL_20.REL:0x032A90 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef Vec4 Quat;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    float value;
    float target;
    float rate;
    float stiffness;
    float damping;
    float limit;
} AngleSpring;

typedef struct {
    char pad_00[0x26];
    unsigned char started;
    char pad_27;
    Vec3 last_front;
    Quat hips;
    char pad_44[0x34];
    Quat turn;
    Quat turn_target;
    float turn_rate;
    Quat waist;
    char pad_AC[0x34];
    Quat head;
    char pad_F0[0x34];
    AngleSpring waist_pitch;
    AngleSpring head_pitch;
    AngleSpring waist_yaw;
    AngleSpring head_yaw;
    AngleSpring recoil;
    AngleSpring lean;
    float heading;
    float f_1B8;
    float f_1BC;
} Pose;

typedef struct {
    Matrix matrix;
    char pad_40[0x60];
    Vec4 stick;
    char pad_B0[0x24];
    unsigned int buttons;
    char pad_D8[4];
    float f_DC;
    float f_E0;
    char pad_E4[0x1C];
    short state;
    short next_state;
    char pad_104[0xD0];
    Vec4 last_direction;
    char pad_1E4[0x1C];
    Vec4 movement;
    Vec4 momentum;
    char pad_220[0x50];
    float f_270;
    char pad_274[0x34];
    Vec3 look;
    Vec3 aim;
    float speed;
    Vec3 f_2C4;
    Vec3 f_2D0;
    char pad_2DC[0x90];
    Pose pose;
    char pad_52C[0x70];
    Matrix *body;
    char pad_5A0[4];
    void *f_5A4;
    char pad_5A8[0x3B8];
    long flags;
    char pad_968[0x38];
    int gadget;
    char pad_9A4[0x29];
    unsigned char f_9CD;
} Player;

typedef struct {
    char pad_00[0xE4];
    Player *player;
} Link;

typedef struct {
    char pad_00[0x48];
    Link *link;
} Object;

extern "C" {
extern float D_000FD40C;
extern const Vec4 D_0012DDC8;
extern const Vec4 D_0012DDD8;
extern const Vec4 D_0012DDE8;
extern float D_0013B91C;

extern float atan2f(float y, float x);
extern float fmodf(float x, float y);
extern float sqrtf(float x);
extern int func_01E308(Player *player);
extern void func_030560(Object *object);
extern int func_05EDC8(Matrix *body);
extern void func_0D9FF0(Quat *value, float *rate, Quat *target, float stiffness, float dt);
extern void func_0DAE58(Quat *out, Quat *a, Quat *b);
extern void func_0DB2B8(Quat *out, const Vec4 *axis, float angle);
extern float func_0DBA60(const Vec4 *a, const Vec4 *b, int normalized);
extern void func_0DBF70(Vec3 *out, const Vec4 *v, const Vec4 *axis, float angle);
extern unsigned int func_0F9448(float value);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Copy3(Vec4 *out, const Vec4 *in, float w)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = w;
}

static inline void Set3(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Scale(Vec4 *out, const Vec4 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void GetDirection(Vec4 *out, const Vec4 *v, const Vec4 *fallback)
{
    float square = LengthSquared(v);

    if (square < 2.384185791015625e-07f) {
        Copy(out, fallback);
    } else {
        float length = Sqrt(square);
        float k = 1.0f / length;

        out->x = k * v->x;
        out->y = k * v->y;
        out->z = k * v->z;
    }
}

static inline void Normalize(Vec4 *v)
{
    float length = Sqrt(LengthSquared(v));
    float k = 1.0f / length;

    Scale(v, v, k);
}

static inline void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline float SignedLength(const Vec4 *v, const Vec4 *axis)
{
    float length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float sign = 1.0f;

    if (Dot(axis, v) < 0.0f)
        sign = -1.0f;
    return length * sign;
}

static inline bool GetBit(unsigned long flags, unsigned int bit)
{
    return (int)(flags >> bit) & 1;
}

static inline bool CanTurn(const Player *player)
{
    return !GetBit(player->flags, 58) && player->gadget != 1;
}

static inline bool IsHolding(const Player *player)
{
    return player->f_5A4 != 0 && player->f_9CD && player->gadget != 1;
}

static inline const unsigned int &Min(const unsigned int &a, const unsigned int &b)
{
    return a < b ? a : b;
}

static inline float WrapAngle(float angle)
{
    if (angle > 3.1415927410125732f)
        angle -= 6.2831854820251465f;
    else if (angle < -3.1415927410125732f)
        angle += 6.2831854820251465f;
    return angle;
}

static inline void WrapAngle(float *angle)
{
    if (*angle > 3.1415927410125732f)
        *angle -= 6.2831854820251465f;
    else if (*angle < -3.1415927410125732f)
        *angle += 6.2831854820251465f;
}

static inline void SpringAngle(float *angle, float *rate, float target, float stiffness, float damping, float limit)
{
    unsigned int count = Min(func_0F9448(D_000FD40C * 59.998802185058594f), 2);
    unsigned int i;
    float next;

    for (i = 0; i < count; i++) {
        next = WrapAngle(target - *angle);
        *rate = next * stiffness - *rate * damping;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *angle += *rate;
        WrapAngle(angle);
    }
}

static inline float ReduceAngle(float x)
{
    float a = fmodf(x, 6.2831855f);

    if (a < -3.1415927f)
        a += 6.2831855f;
    else if (a >= 3.1415927f)
        a -= 6.2831855f;
    return a;
}

static inline float Mix(float a, float b, float t)
{
    return t * (b - a) + a;
}

static inline float ToRadians(float degrees)
{
    return degrees * 3.1415927f / 180.0f;
}

static inline float RecoilLean(float time)
{
    float angle = 0.0f; /* FAKEMATCH: the first value is never read; both branches below set it, and it only changes the code around them; without it the code is 8 bytes longer */

    if (time < 0.108f)
        angle = ToRadians(Mix(0.0f, -20.0f, time / 0.108f));
    else
        angle = -0.3490658700466156f;
    return angle;
}

static inline float GetYaw(const Quat *q)
{
    Vec4 v;

    Set3(&v, 1.0f - 2.0f * (q->y * q->y + q->z * q->z), 2.0f * (q->x * q->y + q->z * q->w), 2.0f * (q->x * q->z - q->y * q->w));
    return atan2f(v.y, v.x);
}

static inline void Reject(Vec4 *v, const Vec4 *axis)
{
    Vec4 part;

    Scale(&part, axis, Dot(v, axis));
    v->x -= part.x;
    v->y -= part.y;
    v->z -= part.z;
}

extern "C" void func_032A00(Object *object)
{
    int locked = 0;
    Player *player;
    Pose *pose;
    Vec4 direction;
    Vec4 vector;
    Vec4 turn;
    const Vec4 *wanted;
    float heading;
    float pitch;
    float yaw;
    float lean;
    float angle;

    func_030560(object);
    player = object->link->player;
    Copy(&direction, &player->stick);
    direction.y = 0.0f;
    GetDirection(&direction, &direction, &D_0012DDC8);
    pose = &player->pose;
    wanted = &direction;
    heading = 0.0f;
    if (GetBit(player->flags, 52) && (player->flags & (1L << 44)) && CanTurn(player)) {
        float side;
        float dot;
        float change;

        locked = 1;
        change = 0.0f; /* FAKEMATCH: the value is set again before it is read; it only decides how retail builds a zero; without it 616 of 1432 words differ */
        if (player->state == 0x34) {
            Normalize(&player->movement);
            if (player->flags & (1L << 49)) {
                angle = func_0DBA60(wanted, (Vec4 *)&player->aim, 1); /* computed and not used */
                dot = Dot(&player->body->right, (Vec4 *)&player->aim);
                if (dot < 0.0f)
                    angle = -angle; /* FAKEMATCH: the angle is set again before it is read, and retail does not hold this test; the code around it is ordered by it; without it 101 of 1432 words differ */
                change = func_0DBA60(wanted, &player->last_direction, 1);
                if (change < 1.9198622f)
                    player->next_state = 2;
                heading = func_0DBA60((Vec4 *)&player->aim, &player->movement, 1);
                dot = Dot(&player->body->right, (Vec4 *)&player->aim);
                if (dot < 0.0f)
                    heading = -heading;
            } else {
                change = func_0DBA60(&direction, &player->last_direction, 1);
                if (change < 1.9198622f)
                    player->next_state = 2;
                heading = func_0DBA60(&direction, &player->body->front, 1);
                if (Dot(&player->body->right, &direction) < 0.0f)
                    heading = -heading;
                pose->f_1BC = 0.0f;
                pose->heading = heading;
            }
        } else {
            float turned = 0.0f; /* FAKEMATCH: the first value is never read; it only changes the order of the code around it; without it 67 of 1432 words differ */

            Normalize(&player->movement);
            if (player->flags & (1L << 49)) {
                heading = func_0DBA60((Vec4 *)&player->aim, &player->movement, 1);
                turned = func_0DBA60(&direction, &player->movement, 1);
                side = Dot(&player->body->right, (Vec4 *)&player->aim);
            } else {
                heading = func_0DBA60(&direction, &player->body->front, 1);
                turned = heading;
                if ((player->buttons & 0x20) || player->f_DC < 0.0f) {
                    if (func_01E308(player) == 3 && player->gadget == 10)
                        heading += -0.3490658700466156f;
                }
                if (player->buttons & 0x300)
                    player->flags &= ~(1L << 52);
                side = Dot(&player->body->right, wanted);
                if (side < 0.0f)
                    pose->heading = -heading;
                else
                    pose->heading = heading;
                pose->f_1BC = 0.0f;
            }
            if (player->state == 2 || player->state == 0 || player->state == 0x1E || player->state == 0x17
                || player->state == 0x48 || player->state == 0x45 || player->state == 0x3E || player->state == 0x38) {
                if (((player->buttons & 0x40) || player->f_E0 < 0.0f) && player->gadget != 1) {
                    if (turned > 2.0943952f) {
                        player->speed = 0.0f;
                        player->next_state = 0x34;
                    } else if (player->speed >= 12.500249f) {
                        Normalize(&player->momentum);
                        if (func_0DBA60(wanted, &player->momentum, 1) > 2.0943952f && func_0DBA60(&player->movement, &player->momentum, 1) > 1.5707964f) {
                            player->speed = 0.0f;
                            player->next_state = 0x34;
                        }
                    }
                }
            }
            if (side < 0.0f)
                heading = -heading;
        }
        if (pose->started) {
            vector.x = player->body->front.x;
            vector.y = 0.0f;
            vector.z = player->body->front.z;
            Cross(&turn, &vector, (Vec4 *)&pose->last_front);
            angle = atan2f(SignedLength(&turn, &D_0012DDC8), Dot(&vector, (Vec4 *)&pose->last_front));
            func_0DB2B8(&turn, &D_0012DDD8, angle);
            func_0DAE58(&pose->turn, &turn, &pose->turn);
        }
        pose->started = 1;
        pose->last_front.x = player->body->front.x;
        pose->last_front.z = player->body->front.z;
    } else if (player->flags & (1L << 49)) {
        heading = func_0DBA60((Vec4 *)&player->aim, &player->matrix.front, 1);
        if (Dot(&player->matrix.right, (Vec4 *)&player->aim) < 0.0f)
            heading = -heading;
    }
    func_0DB2B8(&pose->turn_target, &D_0012DDD8, heading);
    func_0D9FF0(&pose->turn, &pose->turn_rate, &pose->turn_target, (0.33333334f * STEP), D_0013B91C);
    pose->hips = pose->turn;
    if (func_01E308(player) == 5 && player->f_9CD && (player->flags & (1L << 49)) && player->state != 0x1F) {
        Copy3(&vector, (Vec4 *)&player->aim, 0.0f);
        yaw = func_0DBA60((Vec4 *)&player->f_2D0, &vector, 1);
        pitch = -func_0DBA60((Vec4 *)&player->f_2C4, &vector, 1);
    } else {
        yaw = 0.0f;
        pitch = yaw;
    }
    SpringAngle(&pose->waist_pitch.value, &pose->waist_pitch.rate, pitch, pose->waist_pitch.stiffness, pose->waist_pitch.damping, pose->waist_pitch.limit);
    func_0DB2B8(&pose->waist, &D_0012DDE8, pose->waist_pitch.value);
    SpringAngle(&pose->recoil.value, &pose->recoil.rate, pose->recoil.target, pose->recoil.stiffness, pose->recoil.damping, pose->waist_yaw.limit);
    SpringAngle(&pose->waist_yaw.value, &pose->waist_yaw.rate, pose->waist_yaw.target, pose->waist_yaw.stiffness, pose->waist_yaw.damping, pose->waist_yaw.limit);
    angle = ReduceAngle(pose->waist_yaw.value + pose->recoil.value);
    func_0DB2B8(&vector, &D_0012DDD8, angle);
    func_0DAE58(&pose->waist, &pose->waist, &vector);
    SpringAngle(&pose->head_pitch.value, &pose->head_pitch.rate, yaw, pose->head_pitch.stiffness, pose->head_pitch.damping, pose->head_pitch.limit);
    func_0DB2B8(&pose->head, &D_0012DDE8, pose->head_pitch.value);
    SpringAngle(&pose->head_yaw.value, &pose->head_yaw.rate, pose->head_yaw.target, pose->head_yaw.stiffness, pose->head_yaw.damping, pose->head_yaw.limit);
    func_0DB2B8(&vector, &D_0012DDD8, pose->head_yaw.value);
    func_0DAE58(&pose->head, &pose->head, &vector);
    lean = 0.0f;
    if (func_01E308(player) == 3) {
        if ((player->state == 0 || player->state == 0x38) && player->gadget != 10)
            lean = 0.2617994f;
        else if (func_05EDC8(player->body) == 0x40)
            lean = 0.5235988f;
        else if (GetBit(player->flags, 52) && ((player->buttons & 0x20) || player->f_DC < 0.0f))
            lean = 0.2617994f;
    } else if (player->f_270 != lean && func_01E308(player) == 5 && (player->flags & (1L << 33)) && IsHolding(player)
               && (!GetBit(player->flags, 52) || (GetBit(player->flags, 52) && ((player->buttons & 0x10) || player->f_E0 > 0.0f)))) {
        lean = RecoilLean(player->f_270);
    }
    SpringAngle(&pose->lean.value, &pose->lean.rate, lean, pose->lean.stiffness, pose->lean.damping, pose->lean.limit);
    func_0DB2B8(&vector, &D_0012DDC8, pose->lean.value);
    func_0DAE58(&pose->hips, &pose->hips, &vector);
    if (locked) {
        Copy((Vec4 *)&player->look, wanted);
        Reject((Vec4 *)&player->look, &player->matrix.up);
    } else {
        angle = GetYaw(&pose->turn);
        func_0DBF70(&player->look, &player->movement, &D_0012DDC8, angle);
    }
}
