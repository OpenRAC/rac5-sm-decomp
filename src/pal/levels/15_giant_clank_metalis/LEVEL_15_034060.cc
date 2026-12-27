/* RAC5 role
 * Symbol: func_034060
 * Name: UpdatePlayerState
 * Kind: inferred
 * Subsystem: Player / State machine
 * Confidence: medium
 * Behavior: Runs the state of the player for one frame. A switch on the
 *   state number with 79 values handles each state: most apply gravity and
 *   motion, step the springs of the speed and of the height, turn the heading
 *   toward its target, start animations and write the next state when they
 *   end. When the player is locked to a direction and moves against it, a
 *   saved copy of the turning record is used. Several states only call their
 *   own function. States that do not return early end with the common ground
 *   update.
 * Evidence: State number at 0x100 and next state at 0x102 as in the exact
 *   func_03CCE8 and func_033970 of this round. The spring step is the one of
 *   the exact func_03A930. The exact multiplayer function LEVEL_16:0x03E150 is
 *   the same state machine. The exact LEVEL_01:0x037A60 calls this function
 *   with the player. The meaning of single states, buttons and flag bits is
 *   inferred.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x034110
 */

/* LEVEL_15.REL:0x034110 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float value;
    float target;
    float rate;
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    Vec4 heading;
    Vec4 target;
    Vec4 rate;
    float stiffness;
    float damping;
    float limit;
} Turning;

typedef struct {
    Vec4 stick;
    float amount;
    int pressed;
    int held;
    float strafe;
    float stick_y;
} Pad;

typedef struct {
    char pad_00[8];
    float rate;
} Playback;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[9];
    unsigned char kind;
    char pad_46[2];
    Playback *playback;
    char pad_4C[0x18];
    unsigned int flags;
    char pad_68[8];
    float time;
} Moby;

/* Bits of the player flags. */
#define PLAYER_DIVING (1UL << 32)
#define PLAYER_CAN_STAND (1UL << 37)
#define PLAYER_FAST_FALL (1UL << 38)
#define PLAYER_LANDING (1UL << 39)
#define PLAYER_WADING (1UL << 40)
#define PLAYER_FLAG_43 (1UL << 43)
#define PLAYER_LOCKED_BIT 52
#define PLAYER_LOCKED (1UL << 52)
#define PLAYER_CAN_LAND (1UL << 53)
#define PLAYER_FLAG_56 (1UL << 56)
#define PLAYER_FLAG_57 (1UL << 57)
#define PLAYER_FREE_LOOK_BIT 58
#define PLAYER_COMBO (1UL << 59)
#define PLAYER_FLAG_60 (1UL << 60)

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
    char pad_040[0x60];
    Vec3 lock_direction;
    char pad_0AC[0x14];
    Pad pad;
    char pad_0E4[0x14];
    int slot;
    char pad_0FC[4];
    short state;
    short next_state;
    char pad_104[4];
    unsigned short near_ground;
    unsigned short was_near_ground;
    char pad_10C[0x14];
    float gravity;
    float fall_gravity;
    char pad_128[8];
    float edge_frames;
    char pad_134[4];
    float extra_gravity;
    char pad_13C[4];
    float air_time;
    float land_delay;
    Vec3 slope;
    float slope_speed;
    char pad_158[0x10];
    int air_state;
    float float_time;
    float float_length;
    Vec4 wall_direction;
    Vec3 pull_end;
    char pad_190[4];
    Vec3 pull_start;
    char pad_1A0[0x14];
    Vec3 velocity;
    char pad_1C0[4];
    Turning free_turning;
    Turning turning;
    Spring speed;
    Spring gain;
    float stick;
    float idle;
    float side;
    char pad_278[0x48];
    float field_2C0;
    char pad_2C4[0x18];
    Spring height;
    char pad_2F4[0x10];
    Vec3 tilt;
    char pad_310[0x5C];
    int animation;
    char pad_370[0x22C];
    Moby *body;
    char pad_5A0[4];
    Moby *gadget;
    char pad_5A8[4];
    int held;
    Moby *vehicle;
    char pad_5B4[0x3AC];
    unsigned long flags;
    unsigned long flags_64 : 3;
    unsigned long flag_67 : 1;
    unsigned long flags_68 : 28;
    float health;
    char pad_970[4];
    Vec3 path_direction;
    char pad_980[0x20];
    int gadget_id;
    char pad_9A4[0x18];
    int target_kind;
    char pad_9C0[0xD];
    unsigned char gadget_ready;
    unsigned char swung;
    signed char field_9CF;
    char pad_9D0[0xC0];
    float idle_wait;
    int idle_animation;
    char pad_A98[8];
    float air_height;
    char pad_AA4[0x34];
    float counter;
    char pad_ADC[0x20];
    Vec4 start_heading;
    char pad_B0C[0x27C];
    Vec3 beam_from;
    float beam_time;
    Vec3 beam_start;
    int beam;
    Vec3 beam_end;
    char pad_DB4[4];
    Vec3 beam_scale;
    float beam_size;
    Vec3 beam_origin;
} Player;

typedef struct {
    Vec3 normal;
    short part;
    short flags;
    void *object;
    int kind;
} Hit;

typedef struct {
    int state;
    float field_04;
    int field_08;
} Connection;

typedef struct {
    char pad_00[0x24];
    int controls;
} Settings;

typedef struct {
    char pad_00[0x14];
    float near_volume;
    float far_volume;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    float low;
    float high;
    int id;
    float start_frame;
    float end_frame;
    char pad_14[4];
    int side;
} Range;

typedef struct {
    Range ranges[1];
} RangeList;

typedef struct {
    float value;
} Tuning;

typedef struct {
    Moby *moby;
} MobyLink;

extern "C" {
extern Tuning D_00143F04;
extern Settings *D_00148C2C;
extern Tuning D_0014926C;
extern Sound *D_00149294;
extern Range D_001492B8[3];
extern Range D_00149310[2];
extern Range D_00149348[2];
extern MobyLink D_001493A8;
extern Tuning D_001493C4;
extern Tuning D_001493C8;
extern Tuning D_001493CC;
extern Tuning D_001493D0;
extern Tuning D_001493D8;
extern Tuning D_001493DC;
extern Tuning D_001493E0;
extern Tuning D_001493E4;
extern Tuning D_001493E8;
extern Tuning D_001493EC;
extern Tuning D_001493F0;
extern Tuning D_001493F4;
extern Tuning D_001493F8;
extern Tuning D_001493FC;
extern const Vec3 D_00162B60;
extern char D_00163E48[];
extern Vec3 D_0016C5F8;
extern Vec3 D_0016C608;
extern float D_0017D170;
extern int D_0017D174;
extern char D_00002B60[];

extern void *memset(void *out, int value, unsigned int size);
extern void *memcpy(void *out, const void *in, unsigned int size);
extern float sqrtf(float x);
extern float tanf(float x);
extern float acosf(float x);
extern int rand(void);
extern void func_000BE0(int mode, void *callback, int argument);
extern void func_003240(int first, int second, float x, float y);
extern void func_0033E0(int first, int second, float x, float y);
extern void func_003410(Vec3 *direction, int first, float amount, int second);
extern void func_0034C8(int first, float amount, int second);
extern void func_003548(int first, int second, float amount);
extern void func_012AE8(Turning *out, Turning *in, int all);
extern int func_012D30(Vec3 *position, Vec3 *velocity, int mask, int value, float radius, float lift);
extern int func_012DD8(Vec4 *a, Vec4 *b);
extern Connection *func_0169E8(Connection *out);
extern void func_016A10(int state, int argument);
extern float func_01B0D8(Vec4 *out, Hit *hit, const Vec4 *center, int mask, int value, unsigned int excluded, float radius);
extern int func_01BBD0(float distance, float *out, Hit *hit, const Vec3 *origin, const Vec3 *direction, unsigned int mask, unsigned int value,
                       unsigned int excluded);
extern int func_01E150(Player *player);
extern int func_01E990(int slot, int index);
extern int func_01F3F8(int value, int table);
extern void func_02F6D8(Player *player);
extern void func_02FCB0(Player *player);
extern void func_0312D0(Player *player);
extern void func_0332B8(Player *player, Range *range);
extern void func_033970(Player *player, int notify);
extern void func_033EA8(Player *player);
extern void func_039580(Player *player, int argument);
extern void func_0397C8(Player *player, int primary, int secondary);
extern void func_039D48(Player *player);
extern void func_039FB0(Player *player);
extern void func_03A688(Player *player);
extern float func_03A930(Player *player);
extern void func_03AED0(Player *player, void *direction, float scale);
extern void func_03AF30(Player *player);
extern void func_03AF50(Player *player);
extern void func_03B4B0(Player *player, float step, float radius, float lift, int mask, int value);
extern int func_03BB70(float radius, float *out, Vec3 *position);
extern int func_03BC10(Player *player, float *height, float *water, int *status, Vec3 *normal, float reach, float scale);
extern void func_03BF30(Player *player);
extern int func_03C138(Player *player, Range *ranges, int index, float limit, float minimum);
extern void func_03C478(Player *player, float amount);
extern void func_03C4A8(Player *player);
extern int func_03C518(Player *player);
extern int func_03C608(Player *player);
extern int func_03C6A8(Player *player);
extern int func_03C980(Player *player);
extern int func_03CA40(Player *player);
extern void func_03CB08(Player *player);
extern void func_03CBD0(Player *player);
extern int func_03CC30(Player *player);
extern int func_03CCE8(Player *player);
extern int func_03D378(Player *player);
extern void func_03DD00(Player *player);
extern void func_03DFF0(Player *player);
extern void func_03EA10(Player *player);
extern void func_03EB10(Player *player);
extern int func_03EDA8(Player *player, unsigned int index, float blend, int first, int second, float rate);
extern int func_03EDD8(Player *player, float blend, unsigned int index);
extern void func_03EEA0(Player *player);
extern void func_03EEF0(Player *player);
extern void func_03F5E8(Player *player);
extern void func_03FA38(Player *player);
extern void func_0410D0(Player *player);
extern void func_042190(Player *player);
extern void func_042B60(Player *player);
extern void func_0448C0(Player *player);
extern void func_0456C0(Player *player);
extern void func_0490B0(Player *player);
extern void func_04EC88(Player *player);
extern void func_0548B8(Player *player);
extern void func_056288(Player *player);
extern void func_0572E0(Player *player);
extern void func_05B8D0(Player *player, Moby *gadget);
extern int func_05BB40(Player *player);
extern void func_05BB78(Player *player, int flag);
extern int func_05BEF8(Player *player);
extern void func_05BF10(Player *player, float *x, float *y);
extern void func_05DE60(Moby *moby, void *table, int argument);
extern float func_061830(Moby *moby);
extern float func_061860(Moby *moby);
extern int func_061888(Moby *moby, int argument);
extern void func_061910(Moby *moby, float time, unsigned int index);
extern void func_0619E8(Moby *moby, unsigned int index, float blend, int first, int second, float rate);
extern int func_061B00(Moby *moby);
extern void func_065480(Moby *moby, Sound *sound, int c, int d, int e, int f, int g, int h, float near_volume, float far_volume, float near_distance,
                        float far_distance);
extern void func_06C4C8(unsigned int buttons);
extern int func_06D288(Playback *playback);
extern void func_0868C8(int index, unsigned int color, unsigned char first, unsigned char second, unsigned char third, int extra);
extern int func_086900(int index);
extern int func_09C8C8(void);
extern void func_0AA660(unsigned char value);
extern void func_0E9DF0(Vec3 *out, const Vec3 *v, const Vec3 *axis, float angle);
extern void func_0F0630(Moby *moby);
extern int func_0F4DE8(Moby *moby);
extern int func_0F4EC0(Vec3 *from, Vec3 *to, Vec3 *scale);
extern int func_0F4F00(Moby *moby);

void func_034060(Player *player);
}

static inline float RandomUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * RandomUnit();
}

static inline const int &Min(const int &a, const int &b)
{
    return a < b ? a : b;
}

static inline const float &Clamp(const float &value, const float &low, const float &high)
{
    return value < low ? low : high < value ? high : value;
}

static inline void StepSpring(float *value, float target, float *rate, float stiffness, float damping, float limit)
{
    int count = Min((int)(D_00143F04.value * 59.998802185058594f), 2);

    if (count > 0) {
        do {
            float next = (target - *value) * stiffness - *rate * damping;

            *rate = next;
            if (next > limit)
                *rate = limit;
            else if (next < -limit)
                *rate = -limit;
            *value += *rate;
        } while (--count);
    }
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static inline void SetPoint(Vec4 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 0.0f;
}

static inline void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static inline void SetLevel(Vec4 *out, const Vec3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void Blend(Vec3 *out, const Vec3 *a, const Vec3 *b, float s, float t)
{
    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Dot(const Vec4 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void NormalizeTo(Vec4 *out, const Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        out->x = inverse * v->x;
        out->y = inverse * v->y;
        out->z = inverse * v->z;
    }
}

static inline void NormalizeFast(Vec4 *v)
{
    float length = sqrtf(LengthSquared(v));
    float inverse = 1.0f / length;

    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
}

static inline float DotLevel(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static inline void Normalize(Vec4 *v)
{
    float square = LengthSquared(v);

    if (!(square < 2.384185791015625e-07f)) {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        v->x *= inverse;
        v->y *= inverse;
        v->z *= inverse;
    }
}

/* Normalizes a direction; a direction without length is replaced by another one. */
static inline void NormalizeOr(Vec4 *v, const Vec3 *fallback)
{
    float square = LengthSquared(v);

    if (square < 2.384185791015625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float length = sqrtf(square);
        float inverse = 1.0f / length;

        v->x = inverse * v->x;
        v->y = inverse * v->y;
        v->z = inverse * v->z;
    }
}

/* Gives a direction a length; a direction without length is replaced by another one. */
static inline void SetLengthOr(Vec3 *v, float length, const Vec3 *fallback)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f) {
        v->x = fallback->x;
        v->y = fallback->y;
        v->z = fallback->z;
    } else {
        float root = sqrtf(square);
        float scale = length / root;

        v->x = scale * v->x;
        v->y = scale * v->y;
        v->z = scale * v->z;
    }
}

/* Moves from one value to another with a smooth start and end. */
static inline float Ease(const float &from, const float &to, float t)
{
    float value;

    if (t <= 0.0001f)
        value = from;
    else if (t >= 0.999f)
        value = to;
    else
        value = (to - from) * (t * t * -2.0f * t + t * t * 3.0f) + from;
    return value;
}

static inline void EaseBetween(Vec3 *out, const Vec3 *from, const Vec3 *to, float t)
{
    out->x = Ease(from->x, to->x, t);
    out->y = Ease(from->y, to->y, t);
    out->z = Ease(from->z, to->z, t);
}

/* Starts the next state when the stick is moved; state 0x34 gets the old heading back. */
static inline void StartWalk(Player *player, const Pad *pad, Turning *saved)
{
    if (pad->amount > 0.0f) {
        if (((player->pad.pressed & 0x40) || player->pad.stick_y < 0.0f) && player->gadget_id != 1) {
            player->field_2C0 = 0.0f;
            player->next_state = 0x34;
            func_012AE8(&player->turning, saved, 0);
        } else {
            player->next_state = 2;
        }
    }
}

/* The heading follows the stick. */
static inline void SetStick(Player *player, const Pad *pad)
{
    if (pad) {
        float amount = pad->amount;
        Vec4 stick;

        memcpy(&stick, &pad->stick, sizeof(stick));
        if (amount != 0.0f)
            Copy(&player->turning.target, &stick);
        player->stick = amount;
    }
}

/* Levels the target heading and turns to it at full stick. */
static inline void TurnToTarget(Player *player, Turning *turning)
{
    turning->target.y = 0.0f;
    Normalize(&turning->target);
    turning->target.w = 0.0f;
    player->stick = 1.0f;
    func_03A930(player);
}

static inline void TurnTo(Player *player, Turning *turning, const Vec3 *direction)
{
    SetPoint(&turning->target, direction);
    TurnToTarget(player, turning);
}

static inline int GetFlag(const Player *player, int bit)
{
    return (int)(player->flags >> bit) & 1;
}

static inline bool IsStrafing(const Player *player)
{
    return !GetFlag(player, PLAYER_FREE_LOOK_BIT) && player->gadget_id != 1;
}

static inline int IsFalling(const Player *player)
{
    return player->air_state == 2;
}

static inline bool IsWrenchReady(const Player *player)
{
    return player->gadget && player->gadget_ready && player->gadget_id == 1;
}

static inline bool IsOnline(void)
{
    Connection connection;

    return (func_0169E8(&connection), connection.state == 6) && func_09C8C8();
}

static inline void Raise(float *value, float low)
{
    if (*value < low)
        *value = low;
}

static inline int IsPressed(const Pad *pad, int buttons)
{
    return pad->pressed & buttons;
}

/* Some buttons are not the same in the two control layouts. */
#define LAYOUT_BUTTONS(second, others) (D_00148C2C->controls == 2 ? (second) : (others))
#define AIM_BUTTONS LAYOUT_BUTTONS(0x800, 0x200)
#define FIRE_BUTTONS LAYOUT_BUTTONS(0x2200, 0x2000)

void func_034060(Player *player)
{
    Pad *pad = &player->pad;

    func_02F6D8(player);
    switch (player->state) {
    case 0: {
        Vec4 direction;
        float amount;
        float blend;
        int moving;

        memset(&direction, 0, sizeof(direction));
        amount = pad->amount;
        if (player->pad.pressed & 0x300)
            player->flags &= ~PLAYER_LOCKED;
        func_0397C8(player, 1, 0);
        func_03F5E8(player);
        StepSpring(&player->height.value, player->height.target, &player->height.rate, player->height.stiffness, player->height.damping,
                   player->height.limit);
        player->position.y = player->height.value;
        if (0.0f < amount) {
            if (((player->pad.pressed & 0x40) || player->pad.stick_y < 0.0f) && player->gadget_id != 1) {
                player->field_2C0 = 0.0f;
                player->next_state = 0x34;
            } else {
                player->next_state = 2;
            }
        }
        blend = 0.125f;
        moving = 0;
        if (player->idle_wait <= 0.0f) {
            player->idle_wait = RandomRange(10.000199f, 24.000479f);
            player->animation = player->idle_animation;
            if (player->idle_animation == 0x4A)
                player->idle_animation = 0x4B;
            else
                player->idle_animation = 0x4A;
            func_03EDA8(player, player->animation, 0.2f, 0, 1, 0.0f);
        } else {
            int animation = player->animation;

            if ((unsigned int)(animation - 0x4A) < 2) {
                if (func_061888(player->body, 0)) {
                    blend = 0.5f;
                    moving = 1;
                }
            } else {
                moving = animation != 0;
            }
        }
        if (moving)
            func_03EDA8(player, 0, blend, 0, 1, 0.0f);
        if (GetFlag(player, PLAYER_LOCKED_BIT))
            TurnTo(player, &player->turning, &player->lock_direction);
        func_033970(player, 0);
        break;
    }
    case 23: {
        Turning saved;

        func_012AE8(&saved, &player->turning, 0);
        func_039FB0(player);
        func_0397C8(player, 0, 0);
        StartWalk(player, pad, &saved);
        if (func_061888(player->body, 1)) {
            player->next_state = 0;
            func_03EDA8(player, 0, 0.2f, 0, 1, 0.0f);
        }
        func_033970(player, 1);
        break;
    }
    case 56:
    case 62: {
        Turning saved;

        func_012AE8(&saved, &player->turning, 0);
        func_039FB0(player);
        func_0397C8(player, 0, 0);
        if (0.0f < pad->amount) {
            if (((player->pad.pressed & 0x40) || player->pad.stick_y < 0.0f) && player->gadget_id != 1) {
                player->field_2C0 = 0.0f;
                player->next_state = 0x34;
                func_012AE8(&player->turning, &saved, 0);
            } else {
                player->next_state = 2;
                func_012AE8(&player->turning, &saved, 0);
            }
        }
        if (player->state == 62) {
            func_01E990(10, player->slot);
            if (player->gadget == 0)
                break;
            if (player->pad.pressed & FIRE_BUTTONS) {
                if (func_01E150(player) && player->gadget_id == 10)
                    break;
            }
            player->next_state = 0;
            func_03EDA8(player, 0, 0.2f, 0, 1, 0.0f);
        } else {
            if (func_061888(player->body, 0)) {
                player->next_state = 0;
                func_03EDA8(player, 0, 0.2f, 0, 1, 0.0f);
            }
        }
        break;
    }
    case 30: {
        Turning saved;

        func_012AE8(&saved, &player->turning, 0);
        func_039FB0(player);
        func_0397C8(player, 0, 0);
        StartWalk(player, pad, &saved);
        if (func_061888(player->body, 0)) {
            player->next_state = 0;
            func_03EDA8(player, 0, 0.2f, 0, 1, 0.0f);
        }
        func_033970(player, 1);
        break;
    }
    case 69: {
        Turning saved;

        func_012AE8(&saved, &player->turning, 0);
        func_039FB0(player);
        func_0397C8(player, 0, 0);
        StartWalk(player, pad, &saved);
        if (func_061888(player->body, 0)) {
            player->next_state = 0;
            func_03EDA8(player, 0x59, 0.2f, 0, 1, 0.0f);
        }
        func_033970(player, 1);
        break;
    }
    case 72:
        if (GetFlag(player, PLAYER_LOCKED_BIT))
            func_03A930(player);
        if (player->gadget->kind != 11)
            player->next_state = 0;
        func_033970(player, 1);
        break;
    case 1: {
        Vec4 stick;
        float amount;

        player->turning.stiffness = 0.3f;
        player->turning.damping = 0.2f;
        player->turning.limit = 0.05f;
        if ((unsigned int)(player->animation - 0x10) < 2) {
            float time = func_061860(player->body);

            if (time < 0.16666667f)
                player->turning.stiffness = 0.0f;
            else if (0.3f < time)
                player->turning.stiffness = 0.0f;
        }
        amount = pad->amount;
        stick = pad->stick;
        player->stick = amount;
        if (amount != 0.0f && (0.5f < __builtin_fabsf(pad->strafe) || (pad->pressed & 0xA0))) {
            Copy(&player->turning.target, &stick);
            player->stick = 1.0f;
        } else {
            player->stick = 0.0f;
        }
        player->speed.target = 0.0f;
        func_03A688(player);
        func_039D48(player);
        func_03AF30(player);
        if ((pad->pressed & AIM_BUTTONS) != AIM_BUTTONS)
            player->next_state = 0;
        func_033970(player, 0);
        if (player->side > 0.0f) {
            if (player->animation != 0x11)
                func_03EDA8(player, 0x11, 0.125f, 0, 1, 0.0f);
        } else if (player->side < 0.0f) {
            if (player->animation != 0x10)
                func_03EDA8(player, 0x10, 0.125f, 0, 1, 0.0f);
        } else {
            if (player->animation != 0xF)
                func_03EDA8(player, 0xF, 0.125f, 0, 1, 0.0f);
        }
        break;
    }
    case 52: {
        Turning saved;
        Vec3 position;
        Turning *turning = &player->turning;
        Turning *free_turning = &player->free_turning;
        float depth;
        int played;

        func_033970(player, 1);
        func_012AE8(&saved, turning, 0);
        func_012AE8(turning, free_turning, 0);
        func_039FB0(player);
        func_0397C8(player, 0, 1);
        Copy(&position, &player->position);
        func_03AF30(player);
        if (func_03BB70(0.7f, &depth, &player->position)) {
            Copy(&player->position, &position);
            if (player->idle < D_001493D0.value)
                player->idle = D_001493D0.value;
        }
        func_012AE8(free_turning, turning, 0);
        func_012AE8(turning, &saved, 0);
        if (player->speed.target == 0.0f) {
            player->next_state = 0;
            func_03EDA8(player, 0, 0.125f, 0, 1, 0.0f);
            break;
        }
        if (!GetFlag(player, PLAYER_LOCKED_BIT))
            player->next_state = 2;
        played = func_03C138(player, D_00149348, 1, D_00149348[1].high, D_00149348[0].high);
        if ((player->flags & PLAYER_WADING) && played)
            func_0332B8(player, &D_00149348[1]);
        if (!played) {
            if (func_03EDA8(player, 0, 0.2f, 0, 1, 0.0f))
                player->body->playback->rate = 1.0f;
        }
        TurnTo(player, turning, &player->lock_direction);
        break;
    }
    case 2: {
        Vec3 position;
        float depth;
        int played;

        func_033970(player, 1);
        func_039FB0(player);
        func_0397C8(player, 0, 1);
        Copy(&position, &player->position);
        func_03AF30(player);
        if (func_03BB70(0.7f, &depth, &player->position)) {
            Copy(&player->position, &position);
            if (player->idle < D_001493D0.value)
                player->idle = D_001493D0.value;
        }
        if (player->speed.target == 0.0f) {
            player->next_state = 0;
            func_03EDA8(player, 0, 0.125f, 0, 1, 0.0f);
            break;
        }
        if (player->flags & PLAYER_WADING) {
            played = func_03C138(player, D_00149310, 1, D_00149310[1].high, D_00149310[0].high);
            if (played)
                func_0332B8(player, &D_00149310[1]);
        } else {
            played = func_03C138(player, D_001492B8, -1, D_001492B8[2].high, D_001492B8[0].high);
        }
        if (!played) {
            if (func_03EDA8(player, 0, 0.2f, 0, 1, 0.0f))
                player->body->playback->rate = 1.0f;
        }
        if (player->animation != 3)
            player->flags |= PLAYER_DIVING;
        break;
    }
    case 15: {
        int held;

        player->velocity.y = -(0.02f * STEP);
        func_039FB0(player);
        func_03AF30(player);
        held = pad->pressed;
        if ((D_00148C2C->controls == 2 ? held & 0x4100 : held & 0x4000) == 0) {
            player->next_state = 4;
            player->air_time = (5.0000997f / STEP);
            func_03CCE8(player);
        } else {
            func_03C608(player);
            func_039580(player, 1);
            func_03CCE8(player);
        }
        break;
    }
    case 71:
        func_003548(20, 0, 1.0f);
        /* Falls through: the rest is the same as a jump. */
    case 3:
    case 53: {
        Turning saved;
        Turning *free_turning;
        Turning *turning;
        int behind;

        func_03C478(player, player->gravity + player->extra_gravity);
        func_03C4A8(player);
        if (player->air_state == 2)
            player->flags |= PLAYER_FAST_FALL;
        if (func_03C6A8(player))
            break;
        if (func_03C518(player))
            break;
        func_03C608(player);
        if (func_03C980(player))
            break;
        if (player->state == 3) {
            if (player->edge_frames != 0.0f) {
                int pressed;

                player->edge_frames -= 1.0f;
                if (player->edge_frames <= 0.0f)
                    player->edge_frames = 0.0f;
                pressed = player->pad.pressed;
                if (player->next_state == -1) {
                    if ((pressed & AIM_BUTTONS) == AIM_BUTTONS) {
                        if (!(player->flags & PLAYER_FLAG_56) && player->held != 0
                            && (0.001f < player->speed.value || IsPressed(&player->pad, 0x10) || 0.0f < player->pad.stick_y))
                            player->next_state = 14;
                    }
                }
            }
        }
        func_03CB08(player);
        free_turning = &player->free_turning;
        turning = &player->turning;
        behind = 0;
        if (GetFlag(player, PLAYER_LOCKED_BIT) && IsStrafing(player)) {
            if (player->state == 53 || Dot(&free_turning->heading, &player->lock_direction) < 0.0f)
                behind = 1;
        }
        if (behind) {
            func_012AE8(&saved, turning, 0);
            func_012AE8(turning, free_turning, 0);
        } else {
            func_012AE8(free_turning, turning, 0);
        }
        func_039FB0(player);
        func_03AF30(player);
        if (player->field_2C0 == 1.0f) {
            Copy((Vec3 *)&turning->heading, (Vec3 *)&turning->target);
            Copy((Vec3 *)&turning->rate, &D_0016C5F8);
        }
        if (behind) {
            func_012AE8(free_turning, turning, 0);
            func_012AE8(turning, &saved, 0);
            if (player->state != 53)
                turning->stiffness = 0.05f;
            TurnTo(player, turning, &player->lock_direction);
        }
        if (func_061888(player->body, 0))
            player->next_state = 4;
        else if (player->velocity.y < 0.0f)
            player->next_state = 4;
        break;
    }
    case 54:
        func_03C478(player, player->gravity);
        func_03C4A8(player);
        func_03C608(player);
        NormalizeTo(&player->turning.target, &player->slope);
        player->turning.target.w = 0.0f;
        player->speed.target = player->slope_speed;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness, player->speed.damping,
                   player->speed.limit);
        func_03AED0(player, &player->turning.target, player->speed.value);
        func_03CCE8(player);
        player->stick = 1.0f;
        func_03A930(player);
        if (200.00398f < player->air_height)
            player->next_state = 0x2D;
        break;
    case 4:
    case 64: {
        Turning saved;
        Turning *free_turning;
        Turning *turning;
        int behind;

        func_03C478(player, player->gravity + player->extra_gravity);
        func_03C4A8(player);
        func_03CBD0(player);
        if (func_03CC30(player))
            break;
        if (func_03C6A8(player))
            break;
        if (func_03C518(player))
            break;
        func_03C608(player);
        if (func_03C980(player))
            break;
        if (player->flags & PLAYER_CAN_LAND) {
            if (func_03CCE8(player))
                break;
        }
        func_03CA40(player);
        func_039580(player, 1);
        if ((pad->held & 0x8000) && !(player->flags & (PLAYER_FLAG_43 | PLAYER_FLAG_57 | PLAYER_FLAG_60)))
            player->next_state = 0x10;
        free_turning = &player->free_turning;
        turning = &player->turning;
        behind = 0;
        if (GetFlag(player, PLAYER_LOCKED_BIT) && IsStrafing(player) && player->state != 64) {
            if (Dot(&free_turning->heading, &player->lock_direction) < 0.0f)
                behind = 1;
        }
        if (behind) {
            func_012AE8(&saved, turning, 0);
            func_012AE8(turning, free_turning, 0);
        } else {
            func_012AE8(free_turning, turning, 0);
        }
        if (player->state == 64) {
            float stiffness;

            SetStick(player, &player->pad);
            func_03A930(player);
            stiffness = player->speed.stiffness;
            StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, stiffness, player->speed.damping, player->speed.limit);
        } else {
            func_039FB0(player);
        }
        func_03AF30(player);
        if (behind) {
            func_012AE8(free_turning, turning, 0);
            func_012AE8(turning, &saved, 0);
            turning->stiffness = 0.05f;
            TurnTo(player, turning, &player->lock_direction);
        }
        func_03CCE8(player);
        if (200.00398f < player->air_height)
            player->next_state = 0x2D;
        break;
    }
    case 5:
        player->speed.target = 0.0f;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                   player->speed.limit);
        func_03AF30(player);
        player->land_delay -= 0.04f;
        if (player->land_delay <= 0.0f) {
            func_039FB0(player);
            func_0397C8(player, 1, 0);
            if (0.00999999978f < player->speed.target) {
                if (player->land_delay <= 0.0f)
                    player->next_state = 2;
            }
        }
        if (func_061888(player->body, 0))
            player->next_state = 0;
        func_033970(player, 1);
        break;
    case 58: {
        float time = func_061860(player->body);

        if (time <= 0.2f) {
            Vec4 sphere;
            Vec4 pushed;
            Hit hit;
            float part = time / 0.2f;
            float distance;
            float radius;

            EaseBetween(&player->position, &player->pull_start, &player->pull_end, part);
            Negate((Vec3 *)&player->turning.target, (Vec3 *)&player->wall_direction);
            player->speed.target = (0.13f * STEP);
            Copy((Vec3 *)&sphere, &player->position);
            sphere.y += 0.75f;
            sphere.w = 0.6f;
            distance = func_01B0D8(&pushed, &hit, &sphere, 0x68, 0, 0, 0.6f);
            radius = sphere.w;
            if (__builtin_fabsf(distance - radius) > 0.0001f) {
                Vec3 away;
                float x, y, z;

                Subtract(&away, (Vec3 *)&sphere, (Vec3 *)&pushed);
                SetLengthOr(&away, radius, &D_0016C5F8);
                x = pushed.x + away.x;
                y = pushed.y + away.y;
                z = pushed.z + away.z;
                player->pull_end.x += x - player->position.x;
                player->pull_end.z += z - player->position.z;
                sphere.x = x;
                sphere.z = z;
                sphere.y = y;
                if (hit.kind == 2)
                    player->pull_end.y += y - (player->position.y + 0.75f);
            }
        } else {
            func_03C478(player, player->gravity + player->extra_gravity);
            func_03C4A8(player);
            Copy(&player->turning.target, &player->wall_direction);
            player->speed.target = (0.13f * STEP);
            StepSpring(&player->speed.value, (0.13f * STEP), &player->speed.rate, player->speed.stiffness, player->speed.damping, player->speed.limit);
            func_03AED0(player, &player->wall_direction, player->speed.value);
            if (func_061888(player->body, 0)) {
                player->air_time = 0.0f;
                player->next_state = 4;
                player->extra_gravity = 0.0f;
            }
        }
        player->speed.stiffness = 0.05f;
        player->stick = 1.0f;
        func_03A930(player);
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness, player->speed.damping,
                   player->speed.limit);
        break;
    }
    case 6: {
        Turning saved;
        Turning *free_turning = &player->free_turning;
        Turning *turning = &player->turning;
        int behind = 0;

        func_03C478(player, player->gravity + player->extra_gravity);
        func_03C4A8(player);
        if (GetFlag(player, PLAYER_LOCKED_BIT) && IsStrafing(player)) {
            if (Dot(&free_turning->heading, &player->lock_direction) < 0.0f)
                behind = 1;
        }
        if (behind) {
            func_012AE8(&saved, turning, 0);
            func_012AE8(turning, free_turning, 0);
        } else {
            func_012AE8(free_turning, turning, 0);
        }
        func_03C608(player);
        func_039FB0(player);
        func_03AF30(player);
        if (behind) {
            func_012AE8(free_turning, turning, 0);
            func_012AE8(turning, &saved, 0);
            SetPoint(&turning->target, &player->lock_direction);
            turning->stiffness = 0.05f;
            TurnToTarget(player, turning);
        }
        func_03CCE8(player);
        func_03CA40(player);
        if (func_03C980(player)) {
            player->extra_gravity = 0.0f;
            break;
        }
        if (player->next_state != -1) {
            player->extra_gravity = 0.0f;
            break;
        }
        if (!func_061888(player->body, 0))
            break;
        player->air_time = 0.0f;
        player->next_state = 4;
        player->extra_gravity = 0.0f;
        break;
    }
    case 16:
        player->speed.target = 0.0f;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                   player->speed.limit);
        func_03C478(player, player->gravity);
        func_03C4A8(player);
        func_039FB0(player);
        func_03AF30(player);
        if (func_061860(player->body) > 0.23333333432674408f) {
            player->next_state = 0x11;
            player->body->playback->rate = 0.1f;
        }
        break;
    case 17: {
        int landing;

        player->speed.target = 0.0f;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                   player->speed.limit);
        func_03C478(player, player->gravity);
        func_03C4A8(player);
        func_039FB0(player);
        func_03AF30(player);
        landing = func_03D378(player);
        if (landing != 0) {
            if (landing == 2) {
                func_02FCB0(player);
            } else {
                player->next_state = 0x12;
                player->body->playback->rate = 1.0f;
            }
        }
        func_03CCE8(player);
        break;
    }
    case 18:
        player->speed.target = 0.0f;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                   player->speed.limit);
        func_03C478(player, player->gravity);
        func_03C4A8(player);
        func_039FB0(player);
        func_03AF30(player);
        func_03CCE8(player);
        if (player->air_height > 200.00398f)
            player->next_state = 0x2D;
        if (player->next_state == 5)
            player->next_state = 0x13;
        break;
    case 19:
        player->speed.target = 0.0f;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                   player->speed.limit);
        player->land_delay -= 0.04f;
        if (player->land_delay <= 0.0f) {
            player->flags |= PLAYER_LANDING;
            func_039FB0(player);
            func_0397C8(player, 1, 0);
            if (0.00999999978f < player->speed.target) {
                if (player->land_delay <= 0.0f)
                    player->next_state = 2;
            }
        }
        if (func_061888(player->body, 0))
            player->next_state = 0;
        func_033970(player, 1);
        break;
    case 14:
        func_061860(player->body);
        player->velocity.y += player->fall_gravity;
        player->extra_gravity = player->fall_gravity - player->gravity;
        if (player->velocity.y < -(0.3799999952f * STEP))
            player->velocity.y = -(0.3799999952f * STEP);
        if (player->velocity.y < 0.0f) {
            if (!IsFalling(player))
                player->air_time = 6.9445834f;
            player->air_state = 2;
        }
        func_03AF30(player);
        if (func_03CCE8(player))
            break;
        func_03C608(player);
        player->speed.target = D_0014926C.value;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness, player->speed.damping,
                   player->speed.limit);
        if (func_061888(player->body, 0))
            player->next_state = 4;
        break;
    case 7:
    case 8:
        if (player->state == 7)
            player->velocity.y += player->gravity;
        else
            player->velocity.y += player->fall_gravity;
        Raise(&player->velocity.y, -(0.3799999952f * STEP));
        if (player->velocity.y < 0.0f) {
            if (!IsFalling(player))
                player->air_time = (10.000200271606445f / STEP);
            player->air_state = 2;
        }
        if (player->air_state == 2)
            player->flags |= PLAYER_FAST_FALL;
        func_039FB0(player);
        func_03AF30(player);
        func_03CA40(player);
        if (func_03CCE8(player))
            break;
        func_03C608(player);
        if (player->state == 7) {
            if (func_061888(player->body, 0))
                player->next_state = 4;
            break;
        }
        player->speed.target = D_0014926C.value;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness, player->speed.damping,
                   player->speed.limit);
        break;
    case 36: {
        float time = func_061860(player->body);

        if (time >= 1.16666663f) {
            func_039FB0(player);
            func_0397C8(player, 1, 0);
            if (player->speed.target > 0.00999999978f)
                player->next_state = 2;
            if (time < 2.33333325f)
                player->body->playback->rate = 0.2f;
            else
                player->body->playback->rate = 1.0f;
        }
        if (func_061888(player->body, 0))
            player->next_state = 0;
        func_033970(player, 0);
        break;
    }
    case 9: {
        float time = func_061860(player->body);

        if (player->gadget) {
            if (IsWrenchReady(player)) {
                if (player->target_kind != 1)
                    func_0F0630(player->gadget);
                if (func_061B00(player->gadget) != 3) {
                    if (!func_06D288(player->gadget->playback)) {
                        func_061910(player->gadget, 0.0f, 3);
                        player->gadget->playback->rate = 1.6f;
                    }
                }
            }
        }
        if (time < 0.4f) {
            player->turning.stiffness = 0.15f;
            func_039FB0(player);
        }
        if (time >= 0.4f && time < 0.6666667f) {
            player->speed.target = (0.08f * STEP);
            StepSpring(&player->speed.value, (0.08f * STEP), &player->speed.rate, player->speed.stiffness, player->speed.damping, player->speed.limit);
        } else {
            player->speed.target = 0.0f;
            StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                       player->speed.limit);
        }
        func_03AF30(player);
        func_033970(player, 1);
        if (time >= 0.7f && time <= 1.0666667f) {
            if (pad->held & 0x8000)
                player->flags |= PLAYER_COMBO;
            if ((player->flags & PLAYER_COMBO) && time > 0.8f) {
                player->next_state = 10;
                break;
            }
        }
        if (func_061888(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 10: {
        float time = func_061860(player->body);

        if (!player->swung && time > 0.0666666701f) {
            player->swung = 1;
            if (player->gadget) {
                func_061910(player->gadget, 0.0f, 3);
                player->gadget->playback->rate = 1.6f;
            }
        }
        if (time < 0.26666668f) {
            player->turning.stiffness = 0.15f;
            func_039FB0(player);
        }
        if (time >= 0.26666668f && time < 0.53333336f) {
            player->speed.target = (0.08f * STEP);
            StepSpring(&player->speed.value, (0.08f * STEP), &player->speed.rate, player->speed.stiffness, player->speed.damping, player->speed.limit);
        } else {
            player->speed.target = 0.0f;
            StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                       player->speed.limit);
        }
        func_03AF30(player);
        func_033970(player, 1);
        if (time >= 0.33333334f && time <= 0.9f) {
            if (pad->held & 0x8000)
                player->flags |= PLAYER_COMBO;
            if ((player->flags & PLAYER_COMBO) && time > 0.6666667f) {
                player->next_state = 11;
                break;
            }
        }
        if (func_061888(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 11: {
        float time = func_061860(player->body);

        if (!player->swung && 0.2f < time) {
            player->swung = 1;
            if (player->gadget) {
                func_061910(player->gadget, 0.0f, 3);
                player->gadget->playback->rate = 1.6f;
            }
        }
        if (time < 0.16666667f) {
            player->turning.stiffness = 0.15f;
            func_039FB0(player);
        }
        if (0.16666667f <= time && time < 0.6f) {
            player->speed.target = (0.08f * STEP);
            StepSpring(&player->speed.value, (0.08f * STEP), &player->speed.rate, player->speed.stiffness, player->speed.damping, player->speed.limit);
        } else {
            player->speed.target = 0.0f;
            StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness * 1.5f, player->speed.damping,
                       player->speed.limit);
        }
        func_03AF30(player);
        func_033970(player, 1);
        if (func_061888(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 20: {
        Vec4 direction;
        float time;

        func_033970(player, 1);
        time = func_061860(player->body);
        if (!func_06D288(player->body->playback) && 0.8333333f < time) {
            func_039FB0(player);
            func_0397C8(player, 1, 0);
            if (0.01f < player->speed.target)
                player->next_state = 2;
        } else {
            player->stick = 1.0f;
            if (time < 0.4f)
                player->speed.target = 0.05f;
            else
                player->speed.target = 0.0f;
            StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness, player->speed.damping,
                       player->speed.limit);
            Copy((Vec3 *)&direction, &player->path_direction);
            direction.y = 0.0f;
            direction.w = 0.0f;
            Normalize(&direction);
            func_03AED0(player, &direction, player->speed.value);
        }
        if (func_061888(player->body, 0))
            player->next_state = 0;
        break;
    }
    case 21: {
        Vec4 direction;
        float time;

        func_03C478(player, player->gravity);
        func_03C4A8(player);
        player->stick = 1.0f;
        time = func_061860(player->body);
        if (time < 0.33333334f)
            player->speed.target = 0.05f;
        else
            player->speed.target = 0.0f;
        StepSpring(&player->speed.value, player->speed.target, &player->speed.rate, player->speed.stiffness, player->speed.damping,
                   player->speed.limit);
        SetPoint(&direction, &player->path_direction);
        func_03AED0(player, &direction, player->speed.value);
        func_03CCE8(player);
        if (!func_061888(player->body, 0))
            break;
        player->air_time = 0.0f;
        player->next_state = 4;
        break;
    }
    case 13:
        func_04EC88(player);
        return;
    case 22:
        if (IsWrenchReady(player)) {
            if (func_061B00(player->gadget) != 4 && !func_06D288(player->gadget->playback))
                func_0619E8(player->gadget, 4, 0.2f, 0, 1, 0.0f);
        }
        func_03FA38(player);
        func_03AF50(player);
        return;
    case 24:
        func_0410D0(player);
        func_03AF50(player);
        return;
    case 25:
        func_042190(player);
        func_03AF50(player);
        return;
    case 55:
        player->flag_67 = 0;
        func_0490B0(player);
        return;
    case 26:
        func_042B60(player);
        return;
    case 27:
        func_0448C0(player);
        break;
    case 31:
        player->flag_67 = 0;
        func_0456C0(player);
        return;
    case 34:
        func_056288(player);
        return;
    case 33:
        func_0548B8(player);
        return;
    case 37:
        func_0572E0(player);
        return;
    case 35: {
        float x;
        float y;

        if (player->next_state != -1) {
            func_05BB78(player, 0);
            return;
        }
        func_05BF10(player, &x, &y);
        func_03B4B0(player, x, y, 0.0f, 0x68, 0);
        if (player->gadget)
            func_05B8D0(player, player->gadget);
        else
            func_05B8D0(player, 0);
        if (D_00149294 && player->gadget && (player->pad.held & FIRE_BUTTONS)) {
            if (func_01F3F8(player->gadget_id, -1)) {
                if (!func_01E150(player)) {
                    Moby *gadget = player->gadget;

                    if (D_00149294)
                        func_065480(gadget, D_00149294, 0, 0, 0, 0, 0, 1, D_00149294->near_volume, D_00149294->far_volume,
                                    D_00149294->near_distance, D_00149294->far_distance);
                }
            }
        }
        if (player->gadget_id == 16) {
            if (player->pad.pressed & FIRE_BUTTONS) {
                if (player->gadget && func_0F4DE8(player->gadget)) {
                    func_05BB78(player, 0);
                    player->next_state = 0x25;
                    player->field_9CF = 1;
                    return;
                }
            }
        }
        if (player->gadget && player->gadget_id == 1 && (player->pad.pressed & 0x8000))
            func_0F4F00(player->gadget);
        func_033970(player, 0);
        if (player->next_state != -1) {
            func_05BB78(player, 0);
            return;
        }
        if (func_05BB40(player)) {
            player->next_state = 0;
            return;
        }
        player->flags = (player->flags & ~PLAYER_CAN_STAND) | ((unsigned long)(func_05BEF8(player) & 1) << 37);
        return;
    }
    case 41: {
        Vec3 direction;

        player->turning.rate.x = 0.0f;
        player->speed.value = player->speed.target = player->speed.rate = player->turning.rate.x;
        func_003240(100, 0, 10.0f, 0.06f);
        func_0033E0(100, 0, 0.75f, 0.01f);
        player->counter -= 1.0f;
        if (player->counter <= 25.000002f)
            func_0868C8(0, 0xFF000000, 0x26, 0x26, 2, 0);
        if (!(player->counter <= 0.0f))
            break;
        player->counter = 0.0f;
        if (D_001493A8.moby) {
            player->position.x = D_001493A8.moby->position.x;
            player->position.z = D_001493A8.moby->position.z;
        }
        Copy(&player->turning.heading, &player->start_heading);
        Copy(&player->turning.target, &player->start_heading);
        player->gain.rate = 0.0f;
        player->gain.target = 0.0f;
        player->gain.value = 0.0f;
        player->height.target = player->position.y;
        player->height.value = player->position.y;
        player->height.rate = 0.0f;
        player->air_state = 0;
        Copy(&direction, (Vec3 *)&player->turning.heading);
        direction.y = 0.0f;
        func_003410(&direction, 100, 1.0f, 3);
        func_0034C8(100, 1.0f, 3);
        func_03DFF0(player);
        break;
    }
    case 39:
        if (func_061888(player->body, 0))
            player->next_state = 0x26;
        break;
    case 42:
        if (func_061888(player->body, 0)) {
            player->state = 0x2F;
            player->counter = 6.9445834f;
        }
        break;
    case 47:
        func_0868C8(0, 0xFF000000, 0x26, 0x26, 2, 0);
        if (!func_086900(0))
            break;
        func_03DD00(player);
        player->health = 0.0f;
        player->next_state = 0;
        func_03EDD8(player, 0.0f, 0);
        func_03DFF0(player);
        break;
    case 44: {
        Moby *body;

        func_033EA8(player);
        body = player->body;
        if (func_012D30(&player->position, &player->velocity, 0x228, 0x200, 0.4f, 0.017279999f))
            func_03EDA8(player, 6, 0.125f, 0, 1, 0.0f);
        if (func_061B00(body) == 6) {
            if (func_061888(player->body, 0))
                func_03EDA8(player, 0x3E, 0.125f, 0, 1, 0.0f);
        }
    }
        /* Falls through: the wait goes on as in the next state. */
    case 45:
        player->body->time += 1.0f;
        if (!(player->body->time < 50.000004f)) {
            if (IsOnline()) {
                func_016A10(4, 0);
                func_0AA660(16);
            }
            func_0868C8(0, 0xFF000000, 0x26, 0x26, 2, 0);
            if (func_086900(0)) {
                player->health = 0.0f;
                player->next_state = 0;
                func_03EDD8(player, 0.0f, 0);
                func_000BE0(0, D_00002B60, 0);
                func_03DFF0(player);
            }
        }
        break;
    case 43:
        if (func_061B00(player->body) != 0x3D)
            func_03EDA8(player, 0x3D, 0.125f, 0, 1, 0.0f);
        if (func_061860(player->body) >= 0.8f) {
            func_0868C8(0, 0xFF000000, 0x26, 0x26, 2, 0);
            if (func_086900(0)) {
                func_03DD00(player);
                player->health = 0.0f;
                player->next_state = 0;
                player->animation = 0;
                func_061910(player->body, 0.0f, 0);
                func_03DFF0(player);
            }
        }
        break;
    case 46: {
        float time;

        func_033EA8(player);
        time = player->body->time + 0.02f;
        player->body->time = time;
        if ((2.0f / STEP) <= time) {
            func_0868C8(0, 0xFF000000, 0x26, 0x26, 2, 0);
            if (func_086900(0)) {
                func_000BE0(0, D_00002B60, 0);
                func_03DD00(player);
                player->health = 0.0f;
                player->next_state = 0;
                player->animation = 0;
                func_061910(player->body, 0.0f, 0);
                func_03DFF0(player);
            }
        }
        player->position.y -= 0.02f;
        break;
    }
    case 49:
        if (player->body->flags & 0x200000) {
            player->state = -1;
            player->next_state = 0x2A;
            player->body->flags &= ~0x200000;
            func_0312D0(player);
        }
        return;
    case 59: {
        Hit hit;
        Vec3 origin;
        float distance;
        int near = 1;

        player->height.target = RandomRange(D_001493C4.value, D_001493C8.value);
        Copy(&origin, &player->position);
        origin.y += 1.0f;
        if (func_01BBD0(100.0f, &distance, &hit, &origin, &D_0016C608, 0x200, 1, 0)) {
            if (player->near_ground == 0) {
                if (distance <= 3.3f) {
                    player->near_ground = near;
                    player->was_near_ground = near;
                    break;
                }
            } else if (player->near_ground == near) {
                if (3.5f <= distance) {
                    player->near_ground = 0;
                    player->was_near_ground = 0;
                    break;
                }
                player->height.target = -player->height.target;
            }
        }
        StepSpring(&player->height.value, player->height.target, &player->height.rate, 0.02f, 0.2f, 1000.0f);
        player->position.y += player->height.value;
        func_039FB0(player);
        func_03AF30(player);
        if (player->pad.amount != 0.0f) {
            float angle;

            NormalizeFast(&player->turning.target);
            angle = DotLevel(&player->turning.heading, &player->turning.target);
            angle = Clamp(angle, -1.0f, 1.0f);
            angle = acosf(angle);
            if (D_001493CC.value < angle)
                angle = D_001493CC.value;
            if (func_012DD8(&player->turning.heading, &player->turning.target))
                angle = -angle;
            func_0E9DF0(&player->tilt, &player->up, &player->forward, angle);
        } else {
            Copy(&player->tilt, &D_0016C608);
        }
        break;
    }
    case 60:
        Copy(&player->tilt, &D_0016C608);
        player->next_state = 4;
        break;
    case 61: {
        float height;
        float water;
        int status;

        func_039FB0(player);
        func_0397C8(player, 0, 0);
        if (player->speed.target != 0.0f)
            player->next_state = 2;
        if (player->gadget && player->gadget->kind != 10) {
            player->next_state = 0;
            func_03EDA8(player, 0, 0.2f, 0, 1, 0.0f);
        }
        height = 0.0f;
        water = 0.0f;
        if (func_03BC10(player, &height, &water, &status, &player->slope, 0.5f, 0.75f) == 1) {
            player->next_state = 2;
            break;
        }
        player->height.target = height;
        StepSpring(&player->height.value, player->height.target, &player->height.rate, player->height.stiffness, player->height.damping, player->height.limit);
        player->position.y = player->height.value;
        break;
    }
    case 63: {
        float amount;

        func_03C478(player, player->gravity + player->extra_gravity);
        func_03C4A8(player);
        Add(&player->position, &player->position, &player->velocity);
        if (player->velocity.y < 0.0f) {
            if (func_061B00(player->body) != 5)
                func_03EDA8(player, 5, 0.125f, 0, 1, 0.0f);
        }
        if (func_03CCE8(player))
            player->gravity = -0.017279999f;
        amount = player->pad.amount;
        player->stick = amount;
        if (amount < 0.3f) {
            SetLevel(&player->turning.target, &player->velocity);
            player->turning.target.y = 0.0f;
            NormalizeOr(&player->turning.target, &player->forward);
            player->stick = 1.0f;
        } else {
            SetLevel(&player->turning.target, (Vec3 *)&player->pad.stick);
            player->turning.target.y = 0.0f;
            Normalize(&player->turning.target);
        }
        func_03A930(player);
        break;
    }
    case 66:
        func_033970(player, 1);
        if (0.6666667f <= func_061860(player->body))
            player->next_state = 0;
        break;
    case 68:
        func_03EA10(player);
        break;
    case 70:
        func_03EB10(player);
        break;
    case 50: {
        float time = func_061860(player->vehicle);
        float length = func_061830(player->vehicle);
        float part = time / length;

        player->position.y = (player->height.target - player->height.value) * part + player->height.value;
        player->counter += 1.0f;
        if (50.000004f <= player->counter) {
            player->state = 0x2F;
            player->counter = 6.9445834f;
        }
        break;
    }
    case 73: {
        float ratio;
        float t;
        float root;

        if (D_0017D174 == 0) {
            D_0017D174 = 1;
            D_0017D170 = D_001493E4.value;
        }
        ratio = player->float_time / player->float_length;
        if (D_001493E8.value < ratio) {
            if (D_001493F4.value < ratio) {
                player->float_time += D_001493F8.value * 0.04f;
                D_0017D170 = D_001493FC.value;
            } else {
                player->float_time += D_001493EC.value * 0.04f;
                D_0017D170 = D_001493F0.value;
            }
        } else {
            player->float_time += D_001493E0.value * 0.04f;
            D_0017D170 = D_001493E4.value;
        }
        t = tanf(D_001493DC.value * (ratio + ratio - 1.0f));
        t = __builtin_fabsf(t);
        root = sqrtf(t);
        player->velocity.y = D_001493D8.value * ((t + t) * root + -1.0f) * D_0017D170;
        if (player->velocity.y < -(0.38f * STEP))
            player->velocity.y = -(0.38f * STEP);
        if (player->float_time >= player->float_length) {
            if (!IsFalling(player))
                player->air_time = (10.000200271606445f / STEP);
            player->air_state = 2;
        }
        if (player->air_state == 2)
            player->flags |= PLAYER_FAST_FALL;
        func_039FB0(player);
        func_03AF30(player);
        func_03CA40(player);
        if (func_03CCE8(player))
            break;
        func_03C608(player);
        if (func_061888(player->body, 0))
            player->next_state = 4;
        break;
    }
    case 75:
        func_06C4C8(0x4000);
        if (player->animation == 0x5E) {
            float time;

            if (func_061888(player->body, 0)) {
                player->next_state = 0x4C;
                break;
            }
            time = func_061860(player->body);
            if (0.73333335f < time && player->body && player->beam == 0) {
                Copy(&player->beam_origin, &player->position);
                AddScaled(&player->beam_start, &player->beam_origin, &player->up, 0.5f);
                AddScaled(&player->beam_end, &player->beam_origin, &player->forward, 1.0f);
                AddScaled(&player->beam_end, &player->beam_end, &player->up, 0.5f);
                Copy(&player->beam_scale, &D_00162B60);
                player->beam = func_0F4EC0(&player->beam_end, &player->beam_start, &player->beam_scale);
                func_05DE60(player->body, D_00163E48, 0);
                break;
            }
            if (!(0.8f < time))
                break;
            if (player->beam == 0)
                break;
            if (!(time < 1.0566667f))
                break;
            player->beam_size = (1.0666667f - time) / 0.2666667f;
            AddScaled(&player->beam_start, &player->beam_origin, &player->up, player->beam_size * 0.5f);
            AddScaled(&player->beam_end, &player->beam_origin, &player->forward, player->beam_size);
            AddScaled(&player->beam_end, &player->beam_end, &player->up, player->beam_size * 0.5f);
            player->beam_scale.x = D_00162B60.x * player->beam_size;
            player->beam_scale.y = D_00162B60.y * player->beam_size;
            player->beam_scale.z = D_00162B60.z * player->beam_size;
        } else {
            func_03EDD8(player, 0.0f, 0x5E);
        }
        break;
    case 76: {
        float t;

        func_06C4C8(0x4000);
        Blend(&player->beam_start, &player->beam_origin, &player->beam_from, 1.0f - player->beam_time, player->beam_time);
        t = player->beam_time;
        player->beam_start.y = player->beam_origin.y
                             + (player->beam_from.y - player->beam_origin.y) * (t * t * 0.0f * t + t * t * -1.0f + t * 2.0f + 0.0f);
        AddScaled(&player->beam_end, &player->beam_start, &player->forward, player->beam_size);
        AddScaled(&player->beam_end, &player->beam_end, &player->up, player->beam_size * 0.5f);
        player->beam_time += (0.08f * STEP);
        if (player->beam_time > 1.0f)
            player->beam_time = 1.0f;
        return;
    }
    case 77: {
        float rest;

        func_06C4C8(0x4000);
        if (player->body && player->beam == 0) {
            Copy(&player->beam_origin, &player->position);
            AddScaled(&player->beam_start, &player->beam_origin, &player->up, 0.5f);
            AddScaled(&player->beam_end, &player->beam_origin, &player->forward, 1.0f);
            AddScaled(&player->beam_end, &player->beam_end, &player->up, 0.5f);
            player->beam_size = 0.1f;
            player->beam_scale.x = D_00162B60.x * player->beam_size;
            player->beam_scale.y = D_00162B60.y * player->beam_size;
            player->beam_scale.z = D_00162B60.z * player->beam_size;
            player->beam = func_0F4EC0(&player->beam_end, &player->beam_start, &player->beam_scale);
            func_05DE60(player->body, D_00163E48, 0);
            return;
        }
        if (1.0f < player->beam_time) {
            player->next_state = 0x4E;
            return;
        }
        if (player->beam == 0)
            return;
        Blend(&player->beam_start, &player->beam_from, &player->beam_origin, 1.0f - player->beam_time, player->beam_time);
        rest = 1.0f - player->beam_time;
        player->beam_start.y = Ease(player->beam_origin.y, player->beam_from.y, rest);
        player->beam_time += (0.08f * STEP);
        return;
    }
    case 78: {
        float time;

        if (func_061888(player->body, 0)) {
            func_06C4C8(2);
            func_03EEF0(player);
            break;
        }
        time = func_061860(player->body);
        if (1.3666667f < time) {
            func_03EEA0(player);
        } else if (0.43333334f <= time && time <= 1.0f) {
            player->beam_size = (time - 0.43333334f) / 0.56666666f;
            AddScaled(&player->beam_start, &player->beam_origin, &player->up, player->beam_size * 0.5f);
            AddScaled(&player->beam_end, &player->beam_origin, &player->forward, player->beam_size);
            AddScaled(&player->beam_end, &player->beam_end, &player->up, player->beam_size * 0.5f);
            player->beam_scale.x = D_00162B60.x * player->beam_size;
            player->beam_scale.y = D_00162B60.y * player->beam_size;
            player->beam_scale.z = D_00162B60.z * player->beam_size;
        }
        func_06C4C8(0x4000);
        break;
    }
    case 67:
        return;
    }
    func_03BF30(player);
}
