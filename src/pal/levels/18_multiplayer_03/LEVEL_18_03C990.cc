/* RAC5 role
 * Symbol: func_03C990
 * Name: UpdatePlayerState
 * Kind: descriptive
 * Subsystem: Player / State machine
 * Confidence: high
 * Behavior: Runs the state of a player for one frame. A switch over 79 state
 *   numbers reads the pad, moves the player, turns his heading, steps the
 *   speed and height springs, starts animations and writes the number of the
 *   next state. It covers standing, walking, rolling, jumping and falling,
 *   climbing a ledge, wrench swings, aiming, sinking, death and restart. Most
 *   states end in one shared last step; some return without it.
 * Evidence: The accepted player update at 0x33DD8 calls it once per frame
 *   after the movement step. func_041AF8 is the accepted reader of the pad
 *   that also writes the next state, func_042C60 turns the heading to its
 *   target and func_047C30 starts an animation. The names of the single states
 *   are inferred from the calls and the values they change.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x03CA80
 */

/* LEVEL_18.REL:0x03CA80 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

typedef struct {
    float value;
    float target;
    float speed;
    SpringSettings settings;
} Spring;

/* A direction that turns towards its target. */
typedef struct {
    Vec4 current;
    Vec4 target;
    Vec3 speed;
    char pad_2C[4];
    SpringSettings settings;
} Heading;

typedef struct {
    Vec4 stick;
    float amount;
    int held;
    int pressed;
    float side;
    float push;
} Input;

typedef struct {
    char pad_00[8];
    float rate;
} Playback;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char mode;
    char pad_46[2];
    Playback *playback;
    char pad_4C[0x18];
    int flags;
    char pad_68[8];
    float timer;
} Object;

typedef struct {
    char pad_00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad_00[0x24];
    int layout;
} ControlSettings;

typedef struct {
    int first;
    float minimum;
    char pad_08[0x14];
    int cue;
    float limit;
    char pad_24[0x18];
    float walk_limit;
} MoveSet;

typedef struct {
    Vec4 position;
} HitPoint;

typedef struct {
    char pad_00[0x14];
    int kind;
    char pad_18[8];
} HitInfo;

typedef struct {
    int kind;
    char pad_04[0xC];
} Session;

typedef struct {
    float step;
} FrameTime;

typedef struct {
    Object *object;
} StartPoint;

/* A value that can be tuned at run time. */
typedef struct {
    float value;
} Tunable;

/* The path of the effect that follows the player's hand. */
typedef struct {
    Vec3 end;
    float time;
    Vec3 position;
    int handle;
    Vec3 tip;
    char pad_2C[4];
    Vec3 size;
    float scale;
    Vec3 start;
} EffectPath;

typedef struct {
    Matrix matrix;
    char pad_040[0x60];
    Vec3 aim;
    char pad_0AC[0x14];
    Input input;
    char pad_0E4[0x10];
    int screen;
    int gadget_slot;
    char pad_0FC[4];
    short state;
    short next_state;
    char pad_104[4];
    unsigned short sinking;
    unsigned short was_sinking;
    char pad_10C[0x14];
    float gravity;
    float dive_gravity;
    char pad_128[8];
    float ledge_time;
    char pad_134[4];
    float extra_gravity;
    char pad_13C[4];
    float air_time;
    float wait_time;
    Vec4 slide;
    char pad_158[0x10];
    int jump_phase;
    float flip_time;
    float flip_length;
    Vec4 wall_normal;
    Vec4 climb_to;
    Vec4 climb_from;
    char pad_1A4[0x10];
    Vec3 velocity;
    char pad_1C0[4];
    Heading move_heading;
    Heading heading;
    Spring speed;
    Vec3 lean;
    char pad_260[0xC];
    float stick;
    float speed_limit;
    float side;
    char pad_278[0x48];
    float roll;
    char pad_2C4[0x18];
    Spring height;
    char pad_2F4[0x10];
    Vec3 up;
    char pad_310[0x5C];
    int animation;
    char pad_370[0x22C];
    Object *body;
    char pad_5A0[4];
    Object *gadget;
    char pad_5A8[4];
    Object *shield;
    Object *vehicle;
    char pad_5B4[0x3AC];
    unsigned long flags;
    union {
        long flags;
        struct {
            int word;
            float start;
        } split;
    } more;
    char pad_970[4];
    Vec3 roll_direction;
    char pad_980[0x20];
    int gadget_id;
    char pad_9A4[0x18];
    int gadget_state;
    char pad_9C0[0xD];
    unsigned char gadget_ready;
    unsigned char swung;
    unsigned char gadget_used;
    char pad_9D0[0xC0];
    float idle_time;
    int idle_animation;
    char pad_A98[8];
    float fall_time;
    char pad_AA4[0x34];
    float state_time;
    char pad_ADC[0x20];
    Vec4 start_heading;
    char pad_B0C[0x27C];
    EffectPath effect;
} Player;

extern "C" {
extern FrameTime D_0019C1A4;
extern ControlSettings *D_001A2F34;
extern float D_001A35A0;
extern Sound *D_001A35CC;
extern MoveSet D_001A35F0;
extern MoveSet D_001A3648;
extern MoveSet D_001A3680;
extern StartPoint D_001A36E0;
extern float D_001A36FC;
extern float D_001A3700;
extern float D_001A3704;
extern Tunable D_001A3708;
extern Tunable D_001A3710;
extern Tunable D_001A3714;
extern Tunable D_001A3718;
extern Tunable D_001A371C;
extern Tunable D_001A3720;
extern Tunable D_001A3724;
extern Tunable D_001A3728;
extern Tunable D_001A372C;
extern Tunable D_001A3730;
extern Tunable D_001A3734;
extern const Vec3 D_001C4940;
extern Vec3 D_001CE2B8;
extern Vec3 D_001CE2C8;
extern float D_001E09AC;
extern float D_001E42C0;
extern int D_001E42C4;
extern char D_00002C70[];

extern float acosf(float x);
extern float fabsf(float x);
extern void *memset(void *out, int value, unsigned int size);
extern int rand(void);
extern float sqrtf(float x);
extern float tanf(float x);
extern void func_000CF0(int index, char *update, int screen);
extern void func_003350(int first, int second, float x, float y);
extern void func_0034F0(int first, int second, float x, float y);
extern void func_003520(Vec4 *direction, int first, float x, int second);
extern void func_0035D8(int first, int second, float x);
extern void func_003658(int first, int second, float x);
extern void func_013010(Heading *out, const Heading *in, int flag);
extern int func_0139D8(Vec3 *position, Vec3 *velocity, int mask, int value, float radius, float step);
extern int func_013EA0(const Vec4 *a, const Vec4 *b);
extern Session *func_0181B8(Session *out);
extern void func_0181E0(int state, int argument);
extern float func_01D050(HitPoint *point, HitInfo *hit, Vec4 *center, int mask, int value, int excluded, float radius);
extern int func_01E238(float *distance, HitInfo *hit, const Vec3 *origin, const Vec3 *direction, unsigned int mask, unsigned int value, unsigned int excluded, float reach);
extern int func_020C88(Player *player);
extern void *func_021710(unsigned int row, int column);
extern int func_0220D8(int value, int table);
extern void func_036608(Player *player);
extern void func_036DE0(Player *player);
extern void func_039A38(Player *player);
extern void func_03BBF8(Player *player, int *cue);
extern void func_03C2B0(Player *player, int notify);
extern void func_03C7D8(Player *player);
extern void func_0418B0(Player *player, int flag);
extern void func_041AF8(Player *player, int primary, int secondary);
extern void func_042078(Player *player);
extern void func_0422E0(Player *player);
extern void func_0429B8(Player *player);
extern float func_042C60(Player *player);
extern void func_0431F0(Player *player, Vec4 *direction, float speed);
extern void func_043250(Player *player);
extern void func_043270(Player *player);
extern void func_0437D0(Player *player, int mask, int filter, float reach, float radius, float extra);
extern int func_0441D8(float *height, Vec3 *position, float radius);
extern int func_044278(Player *player, float *height, float *water, int *status, Vec4 *normal, float reach, float scale);
extern void func_044598(Player *player);
extern int func_0447A0(Player *player, MoveSet *moves, int index, float limit, float minimum);
extern void func_044AE0(Player *player, float gravity);
extern void func_044B10(Player *player);
extern int func_044B80(Player *player);
extern int func_044C70(Player *player);
extern int func_044D10(Player *player);
extern int func_044D18(Player *player);
extern int func_044DD8(Player *player);
extern void func_044EA0(Player *player);
extern void func_044F68(Player *player);
extern int func_044FC8(Player *player);
extern int func_045080(Player *player);
extern int func_045700(Player *player);
extern void func_0460D8(Player *player);
extern void func_046368(Player *player);
extern void func_047898(Player *player);
extern void func_047998(Player *player);
extern int func_047C30(Player *player, unsigned int animation, int first, int second, float blend, float start);
extern void func_047D30(Player *player);
extern void func_047D80(Player *player);
extern void func_048D70(Player *player);
extern void func_0491C0(Player *player);
extern void func_04A170(Player *player);
extern void func_04AB80(Player *player);
extern void func_04B980(Player *player);
extern void func_04F3E0(Player *player);
extern void func_054B40(Player *player);
extern void func_0564E0(Player *player);
extern void func_0576B8(Player *player);
extern void func_05BD58(Player *player, Object *gadget);
extern int func_05BFC8(Player *player);
extern void func_05C000(Player *player, int flag);
extern int func_05C4B0(Player *player);
extern void func_05C4C8(Player *player, float *reach, float *radius);
extern float func_06F1C0(Object *object);
extern float func_06F1F0(Object *object);
extern int func_06F218(Object *object, int flag);
extern void func_06F298(Object *object, unsigned int animation, float start);
extern void func_06F370(Object *object, unsigned int animation, int first, int second, float blend, float start);
extern int func_06F488(Object *object);
extern void func_072BC8(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, unsigned char priority, int b0, float volume, float pitch, float near_distance, float far_distance);
extern void func_078CA8(unsigned int value);
extern int func_079B00(Playback *playback);
extern void func_094178(int screen, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_0941B0(int screen);
extern int func_0AA648(void);
extern void func_0B83B8(unsigned char value);
extern void func_102300(Vec3 *out, const Vec4 *vector, const Vec4 *axis, float angle);
extern void func_10CF58(Object *gadget);
extern void func_111160(Player *player);
extern void func_115DA8(Player *player, Player *target, void *record, int flag);
extern int func_154D08(Object *gadget);
extern int func_180450(Object *gadget);

static __inline__ const int &Min(const int &x, const int &y)
{
    return x < y ? x : y;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ float VaryBetween(float low, float high)
{
    float range = high - low;

    return low + range * Random();
}

static __inline__ const float &Clamp(const float &value, const float &low, const float &high)
{
    return value < low ? low : high < value ? high : value;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyFlat(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void CopyVec4(Vec4 *out, const Vec4 *in)
{
    out->xyz.x = in->xyz.x;
    out->xyz.y = in->xyz.y;
    out->xyz.z = in->xyz.z;
    out->w = in->w;
}

static __inline__ void CopyDirection(Vec4 *out, const Vec3 *in)
{
    out->xyz.x = in->x;
    out->xyz.y = in->y;
    out->xyz.z = in->z;
    out->w = 0.0f;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void MultiplyAdd(Vec3 *out, const Vec3 *a, const Vec3 *v, float scale)
{
    out->x = a->x + v->x * scale;
    out->y = a->y + v->y * scale;
    out->z = a->z + v->z * scale;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void Mix(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    float rest = 1.0f - t;

    out->x = a->x * rest + b->x * t;
    out->y = a->y * rest + b->y * t;
    out->z = a->z * rest + b->z * t;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ float Length(const Vec3 *v)
{
    return Sqrt(Dot(v, v));
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec3 *in)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

/* Makes a vector that is known to be long enough a unit vector. */
static __inline__ void MakeUnit(Vec3 *v)
{
    Scale(v, 1.0f / Length(v), v);
}

static __inline__ float DotFlat(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void StepSpring(float *value, float target, float *speed, float stiffness, float damping, float limit)
{
    int count = Min((int)(D_0019C1A4.step * 59.998802f), 2);

    if (count > 0) {
        do {
            *speed = (target - *value) * stiffness - *speed * damping;
            if (*speed > limit)
                *speed = limit;
            else if (*speed < -limit)
                *speed = -limit;
            *value += *speed;
        } while (--count);
    }
}

/* Gives a vector the wanted length, or replaces it when it is too short. */
static __inline__ void SetLength(Vec3 *v, float wanted, const Vec3 *fallback)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.384185791015625e-07f) {
        Copy(v, fallback);
        return;
    }
    length = Sqrt(square);
    scale = wanted / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Makes a vector a unit vector, or replaces it when it is too short. */
static __inline__ void NormalizeOr(Vec3 *v, const Vec3 *fallback)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.384185791015625e-07f) {
        Copy(v, fallback);
        return;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Brings the speed of the player closer to its target. */
static __inline__ void StepSpeed(Player *player)
{
    StepSpring(&player->speed.value, player->speed.target, &player->speed.speed, player->speed.settings.stiffness, player->speed.settings.damping, player->speed.settings.limit);
}

/* Brings the player to a stop. */
static __inline__ void Brake(Player *player)
{
    player->speed.target = 0.0f;
    StepSpring(&player->speed.value, player->speed.target, &player->speed.speed, player->speed.settings.stiffness * 1.5f, player->speed.settings.damping, player->speed.settings.limit);
}

/* Takes the direction and the amount of the stick as the wanted heading. */
static __inline__ void FollowStick(Player *player, const Input *input)
{
    if (input != 0) {
        float amount = input->amount;
        Vec4 stick = input->stick;

        if (amount != 0.0f)
            CopyVec4(&player->heading.target, &stick);
        player->stick = amount;
    }
}

/* Turns the player to the wanted heading, which is made flat. */
static __inline__ void TurnFlat(Player *player, Heading *heading)
{
    heading->target.xyz.y = 0.0f;
    Normalize(&heading->target.xyz);
    heading->target.w = 0.0f;
    player->stick = 1.0f;
    func_042C60(player);
}

static __inline__ bool CanAim(const Player *player)
{
    return ((int)(player->flags >> 58) & 1) == 0 && player->gadget_id != 1;
}

/* The wrench itself is in the player's hand. */
static __inline__ bool HoldsWrench(const Player *player)
{
    return player->gadget != 0 && player->gadget_ready && player->gadget_id == 1;
}

static __inline__ bool HasWrench(const Player *player)
{
    return player->gadget_ready && player->gadget_id == 1;
}

/* Starts to walk, or to roll with the old heading when the player holds the aim. */
static __inline__ void StartWalk(Player *player, const Input *input, const Heading *saved)
{
    if (input->amount > 0.0f) {
        if (((player->input.held & 0x40) || player->input.push < 0.0f) && player->gadget_id != 1) {
            player->roll = 0.0f;
            player->next_state = 0x34;
            func_013010(&player->heading, saved, 0);
        } else {
            player->next_state = 2;
        }
    }
}

static __inline__ int GetHeld(const Input *input)
{
    return input->held;
}

static __inline__ int IsRising(const Player *player)
{
    return player->jump_phase != 2;
}

static __inline__ bool IsOnline(void)
{
    Session session;

    return (func_0181B8(&session), session.kind == 6) && func_0AA648() != 0;
}

static __inline__ void Play(Object *object, Sound *sound, void **handle)
{
    if (sound != 0)
        func_072BC8(object, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near_distance, sound->far_distance);
}

/* Eases from one value to another. */
static __inline__ float Ease(const float &from, const float &to, float t)
{
    float value;

    if (t <= 1e-4f)
        value = from;
    else if (t >= 0.999f)
        value = to;
    else
        value = (to - from) * (t * t * -2.0f * t + t * t * 3.0f) + from;
    return value;
}

static __inline__ void EaseVec(Vec3 *out, const Vec3 *from, const Vec3 *to, float t)
{
    out->x = Ease(from->x, to->x, t);
    out->y = Ease(from->y, to->y, t);
    out->z = Ease(from->z, to->z, t);
}

void func_03C990(Player *player)
{
    Input *input = &player->input;

    func_036608(player);
    switch (player->state) {
    case 0: {
        Vec4 stick;
        float amount;
        float blend;
        int restart;

        memset(&stick, 0, sizeof(stick));
        amount = input->amount;
        if (player->input.held & 0x300)
            player->flags &= ~(1UL << 52);
        func_041AF8(player, 1, 0);
        func_048D70(player);
        StepSpring(&player->height.value, player->height.target, &player->height.speed, player->height.settings.stiffness, player->height.settings.damping, player->height.settings.limit);
        player->matrix.position.xyz.y = player->height.value;
        if (amount > 0.0f) {
            if (((player->input.held & 0x40) || player->input.push < 0.0f) && player->gadget_id != 1) {
                player->roll = 0.0f;
                player->next_state = 0x34;
            } else {
                player->next_state = 2;
            }
        }
        blend = 0.125f;
        restart = 0;
        if (player->idle_time <= 0.0f) {
            player->idle_time = RandomRange(5.00009966f, 12.0002394f);
            player->animation = player->idle_animation;
            if (player->idle_animation == 0x4A)
                player->idle_animation = 0x4B;
            else
                player->idle_animation = 0x4A;
            func_047C30(player, player->animation, 0, 1, 0.2f, 0.0f);
        } else if (player->animation == 0x4A || player->animation == 0x4B) {
            if (func_06F218(player->body, 0)) {
                blend = 0.5f;
                restart = 1;
            }
        } else {
            restart = player->animation != 0;
        }
        if (restart)
            func_047C30(player, 0, 0, 1, blend, 0.0f);
        if ((player->flags >> 52) & 1) {
            CopyDirection(&player->heading.target, &player->aim);
            TurnFlat(player, &player->heading);
        }
        func_03C2B0(player, 0);
        break;
    }
    case 23: {
        Heading saved;

        func_013010(&saved, &player->heading, 0);
        func_0422E0(player);
        func_041AF8(player, 0, 0);
        StartWalk(player, input, &saved);
        if (func_06F218(player->body, 1)) {
            player->next_state = 0;
            func_047C30(player, 0, 0, 1, 0.2f, 0.0f);
        }
        func_03C2B0(player, 1);
        break;
    }
    case 56:
    case 62: {
        Heading saved;
        int held;

        func_013010(&saved, &player->heading, 0);
        func_0422E0(player);
        func_041AF8(player, 0, 0);
        if (input->amount > 0.0f) {
            if (((player->input.held & 0x40) || player->input.push < 0.0f) && player->gadget_id != 1) {
                player->roll = 0.0f;
                player->next_state = 0x34;
                func_013010(&player->heading, &saved, 0);
            } else {
                player->next_state = 2;
                func_013010(&player->heading, &saved, 0);
            }
        }
        if (player->state == 0x3E) {
            func_021710(10, player->gadget_slot);
            if (player->gadget == 0)
                break;
            held = player->input.held;
            if (D_001A2F34->layout == 2 ? held & 0x2200 : held & 0x2000) {
                if (func_020C88(player) && player->gadget_id == 10)
                    break;
            }
            player->next_state = 0;
            func_047C30(player, 0, 0, 1, 0.2f, 0.0f);
        } else if (func_06F218(player->body, 0)) {
            player->next_state = 0;
            func_047C30(player, 0, 0, 1, 0.2f, 0.0f);
        }
        break;
    }
    case 30: {
        Heading saved;

        func_013010(&saved, &player->heading, 0);
        func_0422E0(player);
        func_041AF8(player, 0, 0);
        StartWalk(player, input, &saved);
        if (func_06F218(player->body, 0)) {
            player->next_state = 0;
            func_047C30(player, 0, 0, 1, 0.2f, 0.0f);
        }
        func_03C2B0(player, 1);
        break;
    }
    case 69: {
        Heading saved;

        func_013010(&saved, &player->heading, 0);
        func_0422E0(player);
        func_041AF8(player, 0, 0);
        StartWalk(player, input, &saved);
        if (func_06F218(player->body, 0)) {
            player->next_state = 0;
            func_047C30(player, 0x59, 0, 1, 0.2f, 0.0f);
        }
        func_03C2B0(player, 1);
        break;
    }
    case 72:
        if ((player->flags >> 52) & 1)
            func_042C60(player);
        if (player->gadget->mode != 11)
            player->next_state = 0;
        func_03C2B0(player, 1);
        break;
    case 1: {
        Vec4 stick;
        float amount;
        int held;
        int layout;
        int button;

        player->heading.settings.stiffness = 0.3f;
        player->heading.settings.damping = 0.2f;
        player->heading.settings.limit = 0.05f;
        if (player->animation == 0x10 || player->animation == 0x11) {
            float time = func_06F1F0(player->body);

            if (time < 0.16666667f)
                player->heading.settings.stiffness = 0.0f;
            else if (time > 0.3f)
                player->heading.settings.stiffness = 0.0f;
        }
        amount = input->amount;
        stick = input->stick;
        player->stick = amount;
        if (amount != 0.0f && (fabsf(input->side) > 0.5f || (input->held & 0xA0))) {
            CopyVec4(&player->heading.target, &stick);
            player->stick = 1.0f;
        } else {
            player->stick = 0.0f;
        }
        player->speed.target = 0.0f;
        func_0429B8(player);
        func_042078(player);
        func_043250(player);
        held = input->held;
        layout = D_001A2F34->layout;
        button = layout == 2 ? held & 0x800 : held & 0x200;
        if (button != (layout == 2 ? 0x800 : 0x200))
            player->next_state = 0;
        func_03C2B0(player, 0);
        if (player->side > 0.0f) {
            if (player->animation != 0x11)
                func_047C30(player, 0x11, 0, 1, 0.125f, 0.0f);
        } else if (player->side < 0.0f) {
            if (player->animation != 0x10)
                func_047C30(player, 0x10, 0, 1, 0.125f, 0.0f);
        } else {
            if (player->animation != 0xF)
                func_047C30(player, 0xF, 0, 1, 0.125f, 0.0f);
        }
        break;
    }
    case 52: {
        Heading saved;
        Vec3 position;
        float ground;
        Heading *heading = &player->heading;
        Heading *move = &player->move_heading;
        MoveSet *moves;
        int moved;

        func_03C2B0(player, 1);
        func_013010(&saved, heading, 0);
        func_013010(heading, move, 0);
        func_0422E0(player);
        func_041AF8(player, 0, 1);
        Copy(&position, &player->matrix.position.xyz);
        func_043250(player);
        if (func_0441D8(&ground, &player->matrix.position.xyz, 0.7f)) {
            Copy(&player->matrix.position.xyz, &position);
            if (player->speed_limit < D_001A3708.value)
                player->speed_limit = D_001A3708.value;
        }
        func_013010(move, heading, 0);
        func_013010(heading, &saved, 0);
        if (player->speed.target == 0.0f) {
            player->next_state = 0;
            func_047C30(player, 0, 0, 1, 0.125f, 0.0f);
            break;
        }
        if (((player->flags >> 52) & 1) == 0)
            player->next_state = 2;
        moves = &D_001A3680;
        moved = func_0447A0(player, moves, 1, moves->limit, moves->minimum);
        if ((player->flags & (1UL << 40)) && moved)
            func_03BBF8(player, &moves->cue);
        if (!moved) {
            if (func_047C30(player, 0, 0, 1, 0.2f, 0.0f))
                player->body->playback->rate = 1.0f;
        }
        CopyDirection(&heading->target, &player->aim);
        TurnFlat(player, heading);
        break;
    }
    case 2: {
        Vec3 position;
        float ground;
        int moved;

        func_03C2B0(player, 1);
        func_0422E0(player);
        func_041AF8(player, 0, 1);
        Copy(&position, &player->matrix.position.xyz);
        func_043250(player);
        if (func_0441D8(&ground, &player->matrix.position.xyz, 0.7f)) {
            Copy(&player->matrix.position.xyz, &position);
            if (player->speed_limit < D_001A3708.value)
                player->speed_limit = D_001A3708.value;
        }
        if (player->speed.target == 0.0f) {
            player->next_state = 0;
            func_047C30(player, 0, 0, 1, 0.125f, 0.0f);
            break;
        }
        if (player->flags & (1UL << 40)) {
            MoveSet *moves = &D_001A3648;

            moved = func_0447A0(player, moves, 1, moves->limit, moves->minimum);
            if (moved)
                func_03BBF8(player, &moves->cue);
        } else {
            MoveSet *moves = &D_001A35F0;

            moved = func_0447A0(player, moves, -1, moves->walk_limit, moves->minimum);
        }
        if (!moved) {
            if (func_047C30(player, 0, 0, 1, 0.2f, 0.0f))
                player->body->playback->rate = 1.0f;
        }
        if (player->animation != 3)
            player->flags |= 1UL << 32;
        break;
    }
    case 15: {
        int held;

        player->velocity.y = -(0.04f * STEP);
        func_0422E0(player);
        func_043250(player);
        held = input->held;
        if (!(D_001A2F34->layout == 2 ? held & 0x4100 : held & 0x4000)) {
            player->next_state = 4;
            player->air_time = (2.50004983f / STEP);
            func_045080(player);
        } else {
            func_044C70(player);
            func_0418B0(player, 1);
            func_045080(player);
        }
        break;
    }
    case 71:
        func_003658(20, 0, 1.0f);
        /* fall through */
    case 3:
    case 53: {
        Heading saved;
        Heading *move;
        Heading *heading;
        bool aimed;

        func_044AE0(player, player->gravity + player->extra_gravity);
        func_044B10(player);
        if (player->jump_phase == 2)
            player->flags |= 1UL << 38;
        if (func_044D10(player))
            break;
        if (func_044B80(player))
            break;
        func_044C70(player);
        if (func_044D18(player))
            break;
        if (player->state == 3 && player->ledge_time != 0.0f) {
            int held;

            player->ledge_time -= 1.0f;
            if (player->ledge_time <= 0.0f)
                player->ledge_time = 0.0f;
            held = GetHeld(&player->input);
            if (player->next_state == -1) {
                int layout = D_001A2F34->layout;
                int button = layout == 2 ? held & 0x800 : held & 0x200;

                if (button == (layout == 2 ? 0x800 : 0x200)) {
                    if (!(player->flags & (1UL << 56)) && player->shield != 0
                        && (player->speed.value > 0.001f || (player->input.held & 0x10) || player->input.push > 0.0f))
                        player->next_state = 14;
                }
            }
        }
        func_044EA0(player);
        move = &player->move_heading;
        heading = &player->heading;
        aimed = false;
        if (((player->flags >> 52) & 1) && CanAim(player)) {
            if (player->state == 0x35 || Dot(&move->current.xyz, &player->aim) < 0.0f)
                aimed = true;
        }
        if (aimed) {
            func_013010(&saved, heading, 0);
            func_013010(heading, move, 0);
        } else {
            func_013010(move, heading, 0);
        }
        func_0422E0(player);
        func_043250(player);
        if (player->roll == 1.0f) {
            Copy(&heading->current.xyz, &heading->target.xyz);
            Copy(&heading->speed, &D_001CE2B8);
        }
        if (aimed) {
            func_013010(move, heading, 0);
            func_013010(heading, &saved, 0);
            if (player->state != 0x35)
                heading->settings.stiffness = 0.05f;
            CopyDirection(&heading->target, &player->aim);
            TurnFlat(player, heading);
        }
        if (func_06F218(player->body, 0) || player->velocity.y < 0.0f)
            player->next_state = 4;
        break;
    }
    case 54: {
        float square;

        func_044AE0(player, player->gravity);
        func_044B10(player);
        func_044C70(player);
        square = Dot(&player->slide.xyz, &player->slide.xyz);
        if (!(square < 2.384185791015625e-07f)) {
            float length = Sqrt(square);

            Scale(&player->heading.target.xyz, 1.0f / length, &player->slide.xyz);
        }
        player->heading.target.w = 0.0f;
        player->speed.target = player->slide.w;
        StepSpeed(player);
        func_0431F0(player, &player->heading.target, player->speed.value);
        func_045080(player);
        player->stick = 1.0f;
        func_042C60(player);
        if (player->fall_time > 200.003983f)
            player->next_state = 0x2D;
        break;
    }
    case 4:
    case 64: {
        Heading saved;
        Heading *move;
        Heading *heading;
        bool aimed;
        float stiffness;

        func_044AE0(player, player->gravity + player->extra_gravity);
        func_044B10(player);
        func_044F68(player);
        if (func_044FC8(player))
            break;
        if (func_044D10(player))
            break;
        if (func_044B80(player))
            break;
        func_044C70(player);
        if (func_044D18(player))
            break;
        if (player->flags & (1UL << 53)) {
            if (func_045080(player))
                break;
        }
        func_044DD8(player);
        func_0418B0(player, 1);
        if ((input->pressed & 0x8000) && !(player->flags & 0x1200080000000000UL))
            player->next_state = 0x10;
        move = &player->move_heading;
        heading = &player->heading;
        aimed = false;
        if (((player->flags >> 52) & 1) && CanAim(player) && player->state != 0x40) {
            if (Dot(&move->current.xyz, &player->aim) < 0.0f)
                aimed = true;
        }
        if (aimed) {
            func_013010(&saved, heading, 0);
            func_013010(heading, move, 0);
        } else {
            func_013010(move, heading, 0);
        }
        if (player->state == 0x40) {
            FollowStick(player, &player->input);
            func_042C60(player);
            stiffness = player->speed.settings.stiffness;
            StepSpring(&player->speed.value, player->speed.target, &player->speed.speed, stiffness, player->speed.settings.damping, player->speed.settings.limit);
        } else {
            func_0422E0(player);
        }
        func_043250(player);
        if (aimed) {
            func_013010(move, heading, 0);
            func_013010(heading, &saved, 0);
            heading->settings.stiffness = 0.05f;
            CopyDirection(&heading->target, &player->aim);
            TurnFlat(player, heading);
        }
        func_045080(player);
        if (player->fall_time > 200.003983f)
            player->next_state = 0x2D;
        break;
    }
    case 5:
        Brake(player);
        func_043250(player);
        player->wait_time -= D_001E09AC;
        if (player->wait_time <= 0.0f) {
            func_0422E0(player);
            func_041AF8(player, 1, 0);
            if (player->speed.target > 0.01f) {
                if (player->wait_time <= 0.0f)
                    player->next_state = 2;
            }
        }
        if (func_06F218(player->body, 0))
            player->next_state = 0;
        func_03C2B0(player, 1);
        break;
    case 58: {
        float time = func_06F1F0(player->body);

        if (time <= 0.2f) {
            Vec3 *position;
            Vec4 center;
            HitPoint point;
            HitInfo hit;
            float distance;
            float radius;

            EaseVec(&player->matrix.position.xyz, &player->climb_from.xyz, &player->climb_to.xyz, time / 0.2f);
            Negate(&player->heading.target.xyz, &player->wall_normal.xyz);
            player->speed.target = (0.26f * STEP);
            position = &player->matrix.position.xyz;
            center.xyz.x = position->x;
            center.xyz.y = position->y + 0.75f;
            center.xyz.z = position->z;
            center.w = 0.6f;
            distance = func_01D050(&point, &hit, &center, 0x68, 0, 0, 0.6f);
            radius = center.w;
            if (fabsf(distance - radius) > 1e-4f) {
                Vec3 away;

                Subtract(&away, &center.xyz, &point.position.xyz);
                SetLength(&away, radius, &D_001CE2B8);
                center.xyz.x = point.position.xyz.x + away.x;
                center.xyz.y = point.position.xyz.y + away.y;
                center.xyz.z = point.position.xyz.z + away.z;
                player->climb_to.xyz.x += center.xyz.x - player->matrix.position.xyz.x;
                player->climb_to.xyz.z += center.xyz.z - player->matrix.position.xyz.z;
                if (hit.kind == 2)
                    player->climb_to.xyz.y += center.xyz.y - (player->matrix.position.xyz.y + 0.75f);
            }
        } else {
            func_044AE0(player, player->gravity + player->extra_gravity);
            func_044B10(player);
            CopyVec4(&player->heading.target, &player->wall_normal);
            player->speed.target = (0.26f * STEP);
            StepSpeed(player);
            func_0431F0(player, &player->wall_normal, player->speed.value);
            if (func_06F218(player->body, 0)) {
                player->air_time = 0.0f;
                player->next_state = 4;
                player->extra_gravity = 0.0f;
            }
        }
        player->speed.settings.stiffness = 0.05f;
        player->stick = 1.0f;
        func_042C60(player);
        StepSpeed(player);
        break;
    }
    case 6: {
        Heading saved;
        Heading *move = &player->move_heading;
        Heading *heading = &player->heading;
        bool aimed = false;

        func_044AE0(player, player->gravity + player->extra_gravity);
        func_044B10(player);
        if (((player->flags >> 52) & 1) && CanAim(player)) {
            if (Dot(&move->current.xyz, &player->aim) < 0.0f)
                aimed = true;
        }
        if (aimed) {
            func_013010(&saved, heading, 0);
            func_013010(heading, move, 0);
        } else {
            func_013010(move, heading, 0);
        }
        func_044C70(player);
        func_0422E0(player);
        func_043250(player);
        if (aimed) {
            func_013010(move, heading, 0);
            func_013010(heading, &saved, 0);
            CopyDirection(&heading->target, &player->aim);
            heading->settings.stiffness = 0.05f;
            TurnFlat(player, heading);
        }
        func_045080(player);
        func_044DD8(player);
        if (func_044D18(player) || player->next_state != -1) {
            player->extra_gravity = 0.0f;
            break;
        }
        if (func_06F218(player->body, 0)) {
            player->air_time = 0.0f;
            player->next_state = 4;
            player->extra_gravity = 0.0f;
        }
        break;
    }
    case 16:
        Brake(player);
        func_044AE0(player, player->gravity);
        func_044B10(player);
        func_0422E0(player);
        func_043250(player);
        if (func_06F1F0(player->body) > 0.23333333f) {
            player->next_state = 0x11;
            player->body->playback->rate = 0.1f;
        }
        break;
    case 17: {
        int landed;

        Brake(player);
        func_044AE0(player, player->gravity);
        func_044B10(player);
        func_0422E0(player);
        func_043250(player);
        landed = func_045700(player);
        if (landed) {
            if (landed == 2) {
                func_036DE0(player);
            } else {
                player->next_state = 0x12;
                player->body->playback->rate = 1.0f;
            }
        }
        func_045080(player);
        break;
    }
    case 18:
        Brake(player);
        func_044AE0(player, player->gravity);
        func_044B10(player);
        func_0422E0(player);
        func_043250(player);
        func_045080(player);
        if (player->fall_time > 200.003983f)
            player->next_state = 0x2D;
        if (player->next_state == 5)
            player->next_state = 0x13;
        break;
    case 19:
        Brake(player);
        player->wait_time -= D_001E09AC;
        if (player->wait_time <= 0.0f) {
            player->flags |= 1UL << 39;
            func_0422E0(player);
            func_041AF8(player, 1, 0);
            if (player->speed.target > 0.01f) {
                if (player->wait_time <= 0.0f)
                    player->next_state = 2;
            }
        }
        if (func_06F218(player->body, 0))
            player->next_state = 0;
        func_03C2B0(player, 1);
        break;
    case 14:
        func_06F1F0(player->body);
        player->velocity.y += player->dive_gravity;
        player->extra_gravity = player->dive_gravity - player->gravity;
        if (player->velocity.y < -(0.6f * STEP))
            player->velocity.y = -(0.6f * STEP);
        if (player->velocity.y < 0.0f) {
            if (IsRising(player))
                player->air_time = 3.47229171f;
            player->jump_phase = 2;
        }
        func_043250(player);
        if (func_045080(player))
            break;
        func_044C70(player);
        player->speed.target = D_001A35A0;
        StepSpeed(player);
        if (func_06F218(player->body, 0))
            player->next_state = 4;
        break;
    case 7:
    case 8: {
        float lowest;

        if (player->state == 7)
            player->velocity.y += player->gravity;
        else
            player->velocity.y += player->dive_gravity;
        lowest = -(0.6f * STEP);
        if (player->velocity.y < lowest)
            player->velocity.y = lowest;
        if (player->velocity.y < 0.0f) {
            if (IsRising(player))
                player->air_time = (5.00010014f / STEP);
            player->jump_phase = 2;
        }
        if (player->jump_phase == 2)
            player->flags |= 1UL << 38;
        func_0422E0(player);
        func_043250(player);
        func_044DD8(player);
        if (func_045080(player))
            break;
        func_044C70(player);
        if (player->state == 7) {
            if (func_06F218(player->body, 0))
                player->next_state = 4;
        } else {
            player->speed.target = D_001A35A0;
            StepSpeed(player);
        }
        break;
    }
    case 36: {
        float time = func_06F1F0(player->body);

        if (time >= 1.16666663f) {
            func_0422E0(player);
            func_041AF8(player, 1, 0);
            if (player->speed.target > 0.01f)
                player->next_state = 2;
            if (time < 2.33333325f)
                player->body->playback->rate = 0.2f;
            else
                player->body->playback->rate = 1.0f;
        }
        if (func_06F218(player->body, 0))
            player->next_state = 0;
        func_03C2B0(player, 0);
        break;
    }
    case 9: {
        float time = func_06F1F0(player->body);

        if (player->gadget != 0 && HasWrench(player)) {
            if (player->gadget_state != 1)
                func_10CF58(player->gadget);
            if (func_06F488(player->gadget) != 3 && !func_079B00(player->gadget->playback)) {
                func_06F298(player->gadget, 3, 0.0f);
                player->gadget->playback->rate = 1.6f;
            }
        }
        if (time < 0.4f) {
            player->heading.settings.stiffness = 0.15f;
            func_0422E0(player);
        }
        if (time >= 0.4f && time < 0.6666667f) {
            player->speed.target = (0.16f * STEP);
            StepSpeed(player);
        } else {
            Brake(player);
        }
        func_043250(player);
        func_03C2B0(player, 1);
        if (time >= 0.7f && time <= 1.0666667f) {
            if (input->pressed & 0x8000)
                player->flags |= 1UL << 59;
            if ((player->flags & (1UL << 59)) && time > 0.8f) {
                player->next_state = 10;
                break;
            }
        }
        if (func_06F218(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 10: {
        float time = func_06F1F0(player->body);

        if (!player->swung && time > 0.06666667f) {
            player->swung = 1;
            if (player->gadget != 0) {
                func_06F298(player->gadget, 3, 0.0f);
                player->gadget->playback->rate = 1.6f;
            }
        }
        if (time < 0.26666668f) {
            player->heading.settings.stiffness = 0.15f;
            func_0422E0(player);
        }
        if (time >= 0.26666668f && time < 0.53333336f) {
            player->speed.target = (0.16f * STEP);
            StepSpeed(player);
        } else {
            Brake(player);
        }
        func_043250(player);
        func_03C2B0(player, 1);
        if (time >= 0.33333334f && time <= 0.9f) {
            if (input->pressed & 0x8000)
                player->flags |= 1UL << 59;
            if ((player->flags & (1UL << 59)) && time > 0.6666667f) {
                player->next_state = 11;
                break;
            }
        }
        if (func_06F218(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 11: {
        float time = func_06F1F0(player->body);

        if (!player->swung && time > 0.2f) {
            player->swung = 1;
            if (player->gadget != 0) {
                func_06F298(player->gadget, 3, 0.0f);
                player->gadget->playback->rate = 1.6f;
            }
        }
        if (time < 0.16666667f) {
            player->heading.settings.stiffness = 0.15f;
            func_0422E0(player);
        }
        if (time >= 0.16666667f && time < 0.6f) {
            player->speed.target = (0.16f * STEP);
            StepSpeed(player);
        } else {
            Brake(player);
        }
        func_043250(player);
        func_03C2B0(player, 1);
        if (func_06F218(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 20: {
        float time;

        func_03C2B0(player, 1);
        time = func_06F1F0(player->body);
        if (!func_079B00(player->body->playback) && time > 0.8333333f) {
            func_0422E0(player);
            func_041AF8(player, 1, 0);
            if (player->speed.target > 0.01f)
                player->next_state = 2;
        } else {
            Vec4 direction;

            player->stick = 1.0f;
            if (time < 0.4f)
                player->speed.target = 0.05f;
            else
                player->speed.target = 0.0f;
            StepSpeed(player);
            Copy(&direction.xyz, &player->roll_direction);
            direction.xyz.y = 0.0f;
            direction.w = 0.0f;
            Normalize(&direction.xyz);
            func_0431F0(player, &direction, player->speed.value);
        }
        if (func_06F218(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 21: {
        Vec4 direction;

        func_044AE0(player, player->gravity);
        func_044B10(player);
        player->stick = 1.0f;
        if (func_06F1F0(player->body) < 0.33333334f)
            player->speed.target = 0.05f;
        else
            player->speed.target = 0.0f;
        StepSpeed(player);
        Copy(&direction.xyz, &player->roll_direction);
        direction.w = 0.0f;
        func_0431F0(player, &direction, player->speed.value);
        func_045080(player);
        if (func_06F218(player->body, 0)) {
            player->air_time = 0.0f;
            player->next_state = 4;
        }
        break;
    }
    case 22:
        if (HoldsWrench(player)) {
            if (func_06F488(player->gadget) != 4 && !func_079B00(player->gadget->playback))
                func_06F370(player->gadget, 4, 0, 1, 0.2f, 0.0f);
        }
        func_0491C0(player);
        func_043270(player);
        return;
    case 25:
        func_04A170(player);
        func_043270(player);
        return;
    case 55:
        player->more.flags &= ~8L;
        func_04F3E0(player);
        return;
    case 27:
        func_04AB80(player);
        break;
    case 31:
        player->more.flags &= ~8L;
        func_04B980(player);
        return;
    case 34:
        func_0564E0(player);
        return;
    case 33:
        func_054B40(player);
        return;
    case 37:
        func_0576B8(player);
        return;
    case 35: {
        float reach;
        float radius;

        if (player->next_state != -1) {
            func_05C000(player, 0);
            return;
        }
        func_05C4C8(player, &reach, &radius);
        func_0437D0(player, 0x68, 0, reach, radius, 0.0f);
        if (player->gadget != 0)
            func_05BD58(player, player->gadget);
        else
            func_05BD58(player, 0);
        if (D_001A35CC != 0 && player->gadget != 0) {
            int pressed = player->input.pressed;

            if (D_001A2F34->layout == 2 ? pressed & 0x2200 : pressed & 0x2000) {
                if (func_0220D8(player->gadget_id, -1) && !func_020C88(player))
                    Play(player->gadget, D_001A35CC, 0);
            }
        }
        if (player->gadget_id == 0x10) {
            int held = player->input.held;

            if (D_001A2F34->layout == 2 ? held & 0x2200 : held & 0x2000) {
                if (player->gadget != 0 && func_154D08(player->gadget)) {
                    func_05C000(player, 0);
                    player->next_state = 0x25;
                    player->gadget_used = 1;
                    return;
                }
            }
        }
        if (player->gadget != 0 && player->gadget_id == 1 && (player->input.held & 0x8000)) {
            if (func_180450(player->gadget))
                func_047C30(player, 0x37, 0, 1, 0.1f, 0.0f);
        }
        func_03C2B0(player, 0);
        if (player->next_state != -1) {
            func_05C000(player, 0);
            return;
        }
        if (func_05BFC8(player))
            player->next_state = 0;
        else
            player->flags = (player->flags & ~(1UL << 37)) | ((unsigned long)(func_05C4B0(player) & 1) << 37);
        func_043270(player);
        return;
    }
    case 41: {
        Vec4 direction;

        player->heading.speed.x = 0.0f;
        player->speed.value = player->speed.target = player->speed.speed = player->heading.speed.x;
        func_003350(100, 0, 10.0f, (0.05f * STEP));
        func_0034F0(100, 0, 0.75f, (0.00833333377f * STEP));
        player->state_time -= 1.0f;
        func_0B83B8(16);
        if (player->state_time <= 0.0f) {
            player->state_time = 0.0f;
            if (D_001A36E0.object != 0) {
                player->matrix.position.xyz.x = D_001A36E0.object->position.x;
                player->matrix.position.xyz.z = D_001A36E0.object->position.z;
            }
            CopyVec4(&player->heading.current, &player->start_heading);
            CopyVec4(&player->heading.target, &player->start_heading);
            player->lean.x = player->lean.y = player->lean.z = 0.0f;
            player->height.value = player->height.target = player->matrix.position.xyz.y;
            player->height.speed = 0.0f;
            player->jump_phase = 0;
            Copy(&direction.xyz, &player->heading.current.xyz);
            direction.xyz.y = 0.0f;
            func_003520(&direction, 100, 1.0f, 3);
            func_0035D8(100, 3, 1.0f);
            func_046368(player);
        }
        break;
    }
    case 39:
        if (func_06F218(player->body, 0))
            player->next_state = 0x26;
        break;
    case 42:
        func_0B83B8(16);
        if (func_06F218(player->body, 0)) {
            player->state = 0x2F;
            player->state_time = 3.47229171f;
        }
        break;
    case 47:
        func_0B83B8(16);
        player->state_time -= 1.0f;
        if (player->state_time <= 0.0f)
            func_046368(player);
        break;
    case 44: {
        Object *body;

        func_0B83B8(16);
        func_03C7D8(player);
        body = player->body;
        if (func_0139D8(&player->matrix.position.xyz, &player->velocity, 0x228, 0x200, 0.4f, 0.0691199973f))
            func_047C30(player, 6, 0, 1, 0.125f, 0.0f);
        if (func_06F488(body) == 6) {
            if (func_06F218(player->body, 0))
                func_047C30(player, 0x3E, 0, 1, 0.125f, 0.0f);
        }
    }
        /* fall through */
    case 45: {
        int screen;

        player->body->timer += 1.0f;
        if (player->body->timer < 25.0000019f)
            break;
        if (IsOnline()) {
            func_0181E0(4, 0);
            func_0B83B8(16);
        }
        screen = player->screen;
        func_094178(screen, 0xFF000000, 0x26, 0x26, 2, 0);
        if (func_0941B0(screen)) {
            func_000CF0(0, D_00002C70, player->screen - 1);
            func_046368(player);
            func_115DA8(player, player, 0, 0);
        }
        break;
    }
    case 43:
        if (func_06F488(player->body) != 0x3D)
            func_047C30(player, 0x3D, 0, 1, 0.125f, 0.0f);
        if (func_06F1F0(player->body) >= 0.8f) {
            func_094178(0, 0xFF000000, 0x26, 0x26, 2, 0);
            if (func_0941B0(0)) {
                func_0460D8(player);
                player->more.split.start = 0.0f;
                player->next_state = 0;
                player->animation = 0;
                func_06F298(player->body, 0, player->more.split.start);
                func_046368(player);
            }
        }
        break;
    case 46:
        func_03C7D8(player);
        if ((player->body->timer += (1.0f / 50)) >= (1.0f / STEP)) {
            func_094178(0, 0xFF000000, 0x26, 0x26, 2, 0);
            if (func_0941B0(0)) {
                func_000CF0(0, D_00002C70, player->screen - 1);
                func_0460D8(player);
                player->more.split.start = 0.0f;
                player->next_state = 0;
                player->animation = 0;
                func_06F298(player->body, 0, player->more.split.start);
                func_046368(player);
            }
        }
        player->matrix.position.xyz.y -= (1.0f / 50);
        break;
    case 48:
        func_111160(player);
        break;
    case 49:
        if (player->body->flags & 0x200000) {
            player->state = -1;
            player->next_state = 0x2A;
            player->body->flags &= ~0x200000;
            func_039A38(player);
        }
        return;
    case 59: {
        HitInfo hit;
        Vec3 from;
        float distance;
        int sinking = 1;

        player->height.target = VaryBetween(D_001A36FC, D_001A3700);
        Copy(&from, &player->matrix.position.xyz);
        from.y += 1.0f;
        if (func_01E238(&distance, &hit, &from, &D_001CE2C8, 0x200, 1, 0, 100.0f)) {
            if (player->sinking == 0) {
                if (distance <= 3.3f) {
                    player->sinking = sinking;
                    player->was_sinking = sinking;
                    break;
                }
            } else if (player->sinking == sinking) {
                if (distance >= 3.5f) {
                    player->sinking = 0;
                    player->was_sinking = 0;
                    break;
                }
                player->height.target = -player->height.target;
            }
        }
        StepSpring(&player->height.value, player->height.target, &player->height.speed, 0.02f, 0.2f, 1000.0f);
        player->matrix.position.xyz.y += player->height.value;
        func_0422E0(player);
        func_043250(player);
        if (player->input.amount != 0.0f) {
            float angle;

            MakeUnit(&player->heading.target.xyz);
            angle = DotFlat(&player->heading.current.xyz, &player->heading.target.xyz);
            angle = Clamp(angle, -1.0f, 1.0f);
            angle = acosf(angle);
            if (angle > D_001A3704)
                angle = D_001A3704;
            if (func_013EA0(&player->heading.current, &player->heading.target))
                angle = -angle;
            func_102300(&player->up, &player->matrix.up, &player->matrix.forward, angle);
        } else {
            Copy(&player->up, &D_001CE2C8);
        }
        break;
    }
    case 60:
        Copy(&player->up, &D_001CE2C8);
        player->next_state = 4;
        break;
    case 61: {
        float height;
        float water;
        int status;

        func_0422E0(player);
        func_041AF8(player, 0, 0);
        if (player->speed.target != 0.0f)
            player->next_state = 2;
        if (player->gadget != 0 && player->gadget->mode != 10) {
            player->next_state = 0;
            func_047C30(player, 0, 0, 1, 0.2f, 0.0f);
        }
        water = height = 0.0f;
        if (func_044278(player, &height, &water, &status, &player->slide, 0.5f, 0.75f) == 1) {
            player->next_state = 2;
            break;
        }
        player->height.target = height;
        StepSpring(&player->height.value, player->height.target, &player->height.speed, player->height.settings.stiffness, player->height.settings.damping, player->height.settings.limit);
        player->matrix.position.xyz.y = player->height.value;
        break;
    }
    case 63:
        func_044AE0(player, player->gravity + player->extra_gravity);
        func_044B10(player);
        Add(&player->matrix.position.xyz, &player->velocity);
        if (player->velocity.y < 0.0f) {
            if (func_06F488(player->body) != 5)
                func_047C30(player, 5, 0, 1, 0.125f, 0.0f);
        }
        if (func_045080(player))
            player->gravity = -0.0691199973f;
        player->stick = player->input.amount;
        if (player->input.amount < 0.3f) {
            CopyFlat(&player->heading.target.xyz, &player->velocity);
            player->heading.target.xyz.y = 0.0f;
            NormalizeOr(&player->heading.target.xyz, &player->matrix.forward.xyz);
            player->stick = 1.0f;
        } else {
            CopyFlat(&player->heading.target.xyz, &player->input.stick.xyz);
            player->heading.target.xyz.y = 0.0f;
            Normalize(&player->heading.target.xyz);
        }
        func_042C60(player);
        break;
    case 66:
        func_03C2B0(player, 1);
        if (func_06F1F0(player->body) >= 0.6666667f)
            player->next_state = 0;
        break;
    case 68:
        func_047898(player);
        break;
    case 70:
        func_047998(player);
        break;
    case 50: {
        float time = func_06F1F0(player->vehicle);
        float length = func_06F1C0(player->vehicle);

        time = time / length;
        player->matrix.position.xyz.y = (player->height.target - player->height.value) * time + player->height.value;
        player->state_time += 1.0f;
        if (player->state_time >= 25.0000019f) {
            player->state = 0x2F;
            player->state_time = 3.47229171f;
        }
        break;
    }
    case 73: {
        float part;
        float slope;

        if (D_001E42C4 == 0) {
            D_001E42C4 = 1;
            D_001E42C0 = D_001A371C.value;
        }
        part = player->flip_time / player->flip_length;
        if (part > D_001A3720.value) {
            if (part > D_001A372C.value) {
                player->flip_time += D_001A3730.value * (1.0f / 25);
                D_001E42C0 = D_001A3734.value;
            } else {
                player->flip_time += D_001A3724.value * (1.0f / 25);
                D_001E42C0 = D_001A3728.value;
            }
        } else {
            player->flip_time += D_001A3718.value * (1.0f / 25);
            D_001E42C0 = D_001A371C.value;
        }
        slope = fabsf(tanf(D_001A3714.value * (part * 2.0f - 1.0f)));
        player->velocity.y = D_001A3710.value * (slope * 2.0f * Sqrt(slope) + -1.0f) * D_001E42C0;
        if (player->velocity.y < -(0.6f * STEP))
            player->velocity.y = -(0.6f * STEP);
        if (player->flip_time >= player->flip_length) {
            if (IsRising(player))
                player->air_time = (5.00010014f / STEP);
            player->jump_phase = 2;
        }
        if (player->jump_phase == 2)
            player->flags |= 1UL << 38;
        func_0422E0(player);
        func_043250(player);
        func_044DD8(player);
        if (func_045080(player))
            break;
        func_044C70(player);
        if (func_06F218(player->body, 0))
            player->next_state = 4;
        break;
    }
    case 76: {
        float curve;

        func_078CA8(0x4000);
        Mix(&player->effect.position, &player->effect.start, &player->effect.end, player->effect.time);
        curve = player->effect.time * player->effect.time * 0.0f * player->effect.time + player->effect.time * player->effect.time * -1.0f + player->effect.time * 2.0f + 0.0f;
        player->effect.position.y = player->effect.start.y + (player->effect.end.y - player->effect.start.y) * curve;
        MultiplyAdd(&player->effect.tip, &player->effect.position, &player->matrix.forward.xyz, player->effect.scale);
        AddScaled(&player->effect.tip, &player->matrix.up.xyz, player->effect.scale * 0.5f);
        player->effect.time += (0.08f * STEP);
        if (player->effect.time > 1.0f)
            player->effect.time = 1.0f;
        return;
    }
    case 78: {
        float time;

        if (func_06F218(player->body, 0)) {
            func_078CA8(2);
            func_047D80(player);
            break;
        }
        time = func_06F1F0(player->body);
        if (time > 1.36666667f)
            func_047D30(player);
        else if (time >= 0.43333334f && time <= 1.0f) {
            player->effect.scale = (time - 0.43333334f) / 0.56666666f;
            MultiplyAdd(&player->effect.position, &player->effect.start, &player->matrix.up.xyz, player->effect.scale * 0.5f);
            MultiplyAdd(&player->effect.tip, &player->effect.start, &player->matrix.forward.xyz, player->effect.scale);
            AddScaled(&player->effect.tip, &player->matrix.up.xyz, player->effect.scale * 0.5f);
            player->effect.size.x = D_001C4940.x * player->effect.scale;
            player->effect.size.y = D_001C4940.y * player->effect.scale;
            player->effect.size.z = D_001C4940.z * player->effect.scale;
        }
        func_078CA8(0x4000);
        break;
    }
    case 13:
    case 24:
    case 26:
    case 67:
    case 77:
        return;
    }
    func_044598(player);
}
}
