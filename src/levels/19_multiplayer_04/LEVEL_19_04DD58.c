/* RAC5 role
 * Symbol: func_04DD58
 * Name: UpdateGroundMovementState
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Runs one frame of the movement state in the halfword at 0x108.
 *   State 0 stands and turns toward the stick, state 1 moves with a wanted
 *   speed taken from a table by stick amount, other states cover starts,
 *   stops, slides, weapon use and a timed recovery. Each state sets flags in
 *   the word at 0x960, copies or normalizes the stick direction into the
 *   target heading, advances the speed spring where needed, moves the player
 *   and writes the next state at 0xC6C.
 * Evidence: func_04CFB8 turns the heading on the surface, func_04CD70 moves
 *   the player along it, func_0451F0 paces the movement animation from
 *   D_001A3488 and func_048680 starts the idle animation. The spring uses the
 *   frame time D_0019BEA4 with at most two steps. func_04CC20 receives the
 *   held and pressed button words; the names of the individual states are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x04DD58; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x04DD58 */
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
    char pad00[8];
    float rate;
} Playback;

typedef struct {
    Matrix matrix;
    char pad40[4];
    unsigned char slot;
    unsigned char mode;
    char pad46[2];
    Playback *playback;
} Model;

typedef struct {
    Vec4 direction;
    float amount;
    int pressed;
    int held;
} Stick;

typedef struct {
    float low;
    float high;
    int id;
    float start_frame;
    float end_frame;
    char pad14[4];
    int side;
} Range;

typedef struct {
    char pad00[0x24];
    int scheme;
} Settings;

typedef struct {
    char pad000[0xC0];
    Stick stick;
    char pad0DC[0x102 - 0xDC];
    short request;
    char pad104[4];
    unsigned short state;
    char pad10A[0x144 - 0x10A];
    float timer;
    char pad148[0x200 - 0x148];
    Vec4 heading;
    Vec4 target;
    char pad220[0x10];
    float turn_stiffness;
    char pad234[8];
    float speed;
    float wanted_speed;
    float speed_rate;
    float speed_stiffness;
    float speed_damping;
    float speed_limit;
    char pad254[0x26C - 0x254];
    float amount;
    float animation_speed;
    char pad274[0x2F4 - 0x274];
    Vec4 surface_up;
    char pad304[0x59C - 0x304];
    Model *model;
    char pad5A0[4];
    Model *weapon;
    char pad5A8[0x960 - 0x5A8];
    unsigned long flags_00 : 32;
    unsigned long flag_32 : 1;
    unsigned long flag_33 : 1;
    unsigned long flags_34 : 3;
    unsigned long flag_37 : 1;
    unsigned long flags_38 : 10;
    unsigned long flag_48 : 1;
    unsigned long flags_49 : 15;
    char pad968[0x98C - 0x968];
    float slide_delay;
    char pad990[0x9A0 - 0x990];
    int weapon_state;
    char pad9A4[0x9CD - 0x9A4];
    unsigned char weapon_out;
    char pad9CE;
    unsigned char request_set;
    char pad9D0[0xC6C - 0x9D0];
    int next_state;
    float moved_speed;
} Player;

extern struct {
    float value;
} D_0019BEA4;
extern Range D_001A3488[];
extern Settings *D_001A2C34;
extern const float D_001C4034;
extern float D_001E07AC;

extern float sqrtf(float x);
extern void func_03C760(char *record);
extern int func_0451F0(Player *player, Range *ranges, int index, float limit, float minimum);
extern int func_048680(Player *player, unsigned int index, float blend, int first, int second, float rate);
extern void func_04C8E0(Player *player, float threshold, float delay);
extern void func_04CC20(char *player, unsigned int held, unsigned int pressed);
extern void func_04CD70(Player *player, Vec4 *force, float scale);
extern float func_04CFB8(Player *player, Vec4 *up);
extern void func_04D890(Player *player);
extern void func_04D988(Player *player);
extern void func_04DB10(char *player, float scale);
extern void func_04DB70(void *player);
extern int func_04DBD0(Player *player);
extern void func_05C6B0(char *player, int weapon);
extern int func_05C920(char *player);
extern void func_05C958(char *player, int flag);
extern int func_05CE08(char *player);
extern float func_06FB90(void *model);
extern int func_06FBB8(void *model, int flag);
extern void func_06FC38(Model *model, float time, unsigned int index);
extern int func_06FF20(char *model);
extern int func_07A668(void *playback);
extern int func_152C00(char *model);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Negate(Vec4 *out, const Vec4 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static inline void NormalizeSafe(Vec4 *v)
{
    float square = LengthSquared(v);
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void SetDirection(Vec4 *out, const Vec4 *v)
{
    float square = LengthSquared(v);
    float length;
    float k;

    if (square < 2.384185791015625e-07f)
        return;
    length = Sqrt(square);
    k = 1.0f / length;
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline void Copy(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_0019BEA4.value * 59.998802185058594f);
    int most = 2;
    int count = *Min(&steps, &most);
    int i;
    float next;

    for (i = 0; i < count; i++) {
        next = (target - *value) * stiffness - *rate * damping;
        *rate = next;
        if (next > limit)
            *rate = limit;
        else if (next < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline long IsWeaponIdle(Player *player)
{
    long idle = 0;

    if (player->weapon_out) {
        int same = player->weapon_state == 1;
        idle = same;
    }
    return idle;
}

static inline void TryAction(Player *player, int pressed)
{
    if (D_001A2C34->scheme == 2 ? pressed & 0x2200 : pressed & 0x2000) {
        if (player->weapon && func_152C00((char *)player->weapon)) {
            func_05C958((char *)player, 0);
            player->request = 0x25;
            player->request_set = 1;
        }
    }
}

void func_04DD58(Player *player)
{
    Vec4 back;
    Vec4 side;
    Vec4 direction;
    Stick *stick = &player->stick;
    int held = stick->held;
    int pressed = stick->pressed;
    float amount;
    float time;

    Add(&side, &player->model->matrix.forward, &player->model->matrix.right);
    NormalizeSafe(&side);
    Add(&back, &side, &player->model->matrix.position);
    Negate(&side, &side);
    switch (player->state) {
    case 0:
    idle:
        player->flag_33 = 1;
        player->flag_37 = 1;
        player->flag_48 = 1;
        func_03C760((char *)player);
        amount = stick->amount;
        direction = stick->direction;
        player->amount = amount;
        SetDirection(&player->target, &direction);
        func_04CFB8(player, &player->surface_up);
        func_04CC20((char *)player, held, pressed);
        func_04D988(player);
        func_04D890(player);
        if (amount >= 0.10000000149011612f)
            player->next_state = 1;
        break;
    case 1:
        player->flag_33 = 1;
        player->flag_37 = 1;
        func_03C760((char *)player);
        direction = stick->direction;
        player->amount = stick->amount;
        SetDirection(&player->target, &direction);
        func_04CC20((char *)player, held, pressed);
        func_04D988(player);
        func_04CFB8(player, &player->surface_up);
        func_04CD70(player, &player->heading, player->speed);
        func_04D890(player);
        if (player->amount < 0.10000000149011612f)
            player->wanted_speed = 0.0f;
        else if (player->amount < 1.0f)
            player->wanted_speed = D_001A3488[1].low * 0.5f;
        else
            player->wanted_speed = D_001A3488[1].low * 1.5f;
        if (player->wanted_speed == 0.0f) {
            player->next_state = 0;
            func_048680(player, 0, 0.125f, 0, 1, 0.0f);
        } else {
            player->animation_speed = player->moved_speed;
            func_0451F0(player, D_001A3488, 1, D_001A3488[1].high, D_001A3488[0].high);
        }
        break;
    case 5:
        player->flag_33 = 1;
        time = func_06FB90(player->model);
        if (player->weapon && (IsWeaponIdle(player) & 0xFF)) {
            if (func_06FF20((char *)player->weapon) != 3 && !func_07A668(player->weapon->playback))
                func_06FC38(player->weapon, 0.0f, 3);
            player->weapon->playback->rate = 1.600000023841858f;
        }
        if (time < 0.4000000059604645f) {
            player->turn_stiffness = 0.15000000596046448f;
            direction = stick->direction;
            player->amount = stick->amount;
            Copy(&player->target, &direction);
            func_04CFB8(player, &player->surface_up);
        }
        if (time >= 0.4000000059604645f && time < 0.6666666865348816f) {
            player->wanted_speed = D_001C4034;
            Spring(&player->speed, &player->speed_rate, player->wanted_speed, player->speed_stiffness, player->speed_damping, player->speed_limit);
        } else {
            player->wanted_speed = 0.0f;
            Spring(&player->speed, &player->speed_rate, player->wanted_speed, player->speed_stiffness * 1.5f, player->speed_damping, player->speed_limit);
        }
        func_04CD70(player, &player->heading, player->speed);
        func_04D890(player);
        if (func_06FBB8(player->model, 0))
            player->next_state = 0;
        break;
    case 6:
        player->flag_33 = 1;
        if (player->wanted_speed != 0.0f)
            player->next_state = 1;
        if (func_06FBB8(player->model, 1)) {
            player->next_state = 0;
            func_048680(player, 0, 0.20000000298023224f, 0, 1, 0.0f);
        }
        break;
    case 2:
    slide:
        func_04DB10((char *)player, -0.012000001966953278f);
        func_04DB70(player);
        func_04CFB8(player, &player->surface_up);
        func_04CD70(player, &player->heading, player->speed);
        if (func_06FBB8(player->model, 0))
            player->next_state = 3;
        break;
    case 3:
        func_04DB10((char *)player, -0.012000001966953278f);
        func_04DB70(player);
        func_04CFB8(player, &player->surface_up);
        func_04CD70(player, &player->heading, player->speed);
        func_04DBD0(player);
        break;
    case 4:
        player->flag_33 = 1;
        player->wanted_speed = 0.0f;
        Spring(&player->speed, &player->speed_rate, player->wanted_speed, player->speed_stiffness * 1.5f, player->speed_damping, player->speed_limit);
        func_04CD70(player, &player->heading, player->speed);
        player->timer -= D_001E07AC;
        if (player->timer <= 0.0f)
            goto idle;
        if (func_06FBB8(player->model, 0))
            player->next_state = 0;
        break;
    case 7:
        player->flag_33 = 1;
        player->flag_32 = 1;
        func_04D890(player);
        time = func_06FB90(player->model);
        if (!func_07A668(player->model->playback) && time > 0.8333333134651184f) {
            direction = stick->direction;
            player->amount = stick->amount;
            if (player->amount >= 0.10000000149011612f)
                player->next_state = 1;
        } else {
            func_04C8E0(player, 0.4000000059604645f, player->slide_delay);
        }
        if (func_06FBB8(player->model, 0))
            player->next_state = 0;
        break;
    case 8:
        func_04C8E0(player, 0.3333333432674408f, player->slide_delay);
        goto slide;
    case 9:
        if (player->weapon)
            func_05C6B0((char *)player, (int)player->weapon);
        else
            func_05C6B0((char *)player, 0);
        if (func_05C920((char *)player))
            player->next_state = 0;
        else
            player->flag_37 = func_05CE08((char *)player);
        if (player->weapon_state == 16)
            TryAction(player, player->stick.pressed);
        break;
    case 10:
        if (player->weapon->mode != 11)
            player->next_state = 0;
        func_04CFB8(player, &player->surface_up);
        func_04D890(player);
        break;
    }
}
