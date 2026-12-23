/* RAC5 role
 * Symbol: func_057840
 * Name: UpdateGroundMovement
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Runs one frame of the movement state of the player on the
 *   ground, chosen by the state number at 0x108. Standing and walking turn the
 *   stick direction into the target heading, turn and move the player and
 *   probe the ground; the attack states move with a speed spring of at most
 *   two steps; the sliding states add a small downward pull and leave when the
 *   slope or the animation ends. The next state is written to 0xC6C when the
 *   stick, the animation or the weapon asks for a change.
 * Evidence: func_056AA0 turns the heading, func_056858 moves the player
 *   along it, func_057378 and func_0576B8 probe the ground and func_056708
 *   reads the pad buttons. func_07FF08 and func_07FF30 give the time and the
 *   end of the animation, and the spring is the one of func_056AA0 with the
 *   frame time D_0020841C. The exact meaning of each state number is inferred
 *   from these calls.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x057840; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x057840 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 direction;
    float length;
    unsigned int held;
    unsigned int pressed;
} Stick;

typedef struct {
    Vec4 toe;
    Vec4 pad_10;
    Vec4 heel;
    Vec4 position;
    char pad_40[8];
    struct Channel *channel;
} Model;

typedef struct Channel {
    char pad_00[8];
    float rate;
} Channel;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[2];
    Channel *channel;
} Weapon;

typedef struct {
    char pad_00[0x24];
    int layout;
} PadConfig;

typedef struct {
    float unused;
    float minimum;
    char pad_08[0x14];
    float speed;
    float limit;
} RunTuning;

typedef struct {
    Vec4 heading;
    Vec4 target;
    char pad_20[0x10];
    float turn_stiffness;
    char pad_34[8];
    float speed;
    float speed_target;
    float speed_rate;
    float speed_stiffness;
    float speed_damping;
    float speed_limit;
    char pad_54[0x6C - 0x54];
    float stick_length;
    float cycle;
} Motion;

typedef struct {
    char pad_000[0xC0];
    Stick stick;
    char pad_0DC[0x102 - 0xDC];
    short next_action;
    char pad_104[4];
    unsigned short state;
    char pad_10A[0x144 - 0x10A];
    float slide_time;
    char pad_148[0x200 - 0x148];
    Motion motion;
    char pad_274[0x2F4 - 0x274];
    Vec4 up;
    char pad_304[0x59C - 0x304];
    Model *model;
    char pad_5A0[4];
    Weapon *weapon;
    char pad_5A8[0x960 - 0x5A8];
    unsigned long low_flags : 32;
    unsigned long flag_32 : 1;
    unsigned long moving : 1;
    unsigned long pad_flags_34 : 3;
    unsigned long on_target : 1;
    unsigned long pad_flags_38 : 10;
    unsigned long idle : 1;
    unsigned long high_flags : 15;
    char pad_968[0x98C - 0x968];
    float speed_cap;
    char pad_990[0x9A0 - 0x990];
    int weapon_state;
    char pad_9A4[0x9CD - 0x9A4];
    unsigned char weapon_shown;
    char pad_9CE;
    unsigned char action_pending;
    char pad_9D0[0xC6C - 0x9D0];
    int next_state;
    float run_cycle;
} Player;

extern struct {
    float value;
} D_0020841C;
extern PadConfig *D_0020D12C;
extern RunTuning D_0020DCA8;
extern float D_002277D4;

extern "C" {
extern float sqrtf(float x);
extern void func_042E08(Player *player);
extern int func_04BB70(Player *player, RunTuning *ranges, int index, float limit, float minimum);
extern int func_04F430(Player *player, unsigned int index, float blend, int first, int second, float rate);
extern void func_056398(Player *player, float threshold, float delay);
extern void func_056708(Player *player, unsigned int pressed, unsigned int held);
extern void func_056858(Player *player, Vec4 *heading, float speed);
extern float func_056AA0(Player *player, Vec4 *up);
extern void func_057378(Player *player);
extern void func_057470(Player *player);
extern void func_0575F8(Player *player, float scale);
extern void func_057658(Player *player);
extern int func_0576B8(Player *player);
extern void func_06C200(Player *player, Weapon *weapon);
extern int func_06C470(Player *player);
extern void func_06C4A8(Player *player, int flag);
extern int func_06C8C8(Player *player);
extern float func_07FF08(Model *model);
extern int func_07FF30(Model *model, int channel);
extern void func_07FFB8(Weapon *weapon, float time, unsigned int index);
extern int func_0802A0(Weapon *weapon);
extern int func_08BEB0(Channel *channel);
extern int func_188388(Weapon *weapon);
}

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

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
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

static inline float GetStick(const Stick *stick, Vec4 *direction)
{
    *direction = stick->direction;
    return stick->length;
}

static inline const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static inline void Spring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_0020841C.value * 59.998802185058594f);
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

static inline bool IsWeaponReady(Player *player)
{
    return player->weapon_shown && player->weapon_state == 1;
}

extern "C" void func_057840(Player *player)
{
    Vec4 position;
    Vec4 direction;
    Vec4 input;
    Stick *stick = &player->stick;
    unsigned int pressed = stick->pressed;
    unsigned int held = stick->held;
    float length;
    float time;

    Add(&direction, &player->model->heel, &player->model->toe);
    NormalizeSafe(&direction);
    Add(&position, &direction, &player->model->position);
    Negate(&direction, &direction);

    switch (player->state) {
    case 0:
    idle:
        player->moving = 1;
        player->on_target = 1;
        player->idle = 1;
        func_042E08(player);
        length = GetStick(stick, &input);
        player->motion.stick_length = length;
        SetDirection(&player->motion.target, &input);
        func_056AA0(player, &player->up);
        func_056708(player, pressed, held);
        func_057470(player);
        func_057378(player);
        if (length >= 0.10000000149011612f)
            player->next_state = 1;
        break;
    case 1:
        player->moving = 1;
        player->on_target = 1;
        func_042E08(player);
        player->motion.stick_length = GetStick(stick, &input);
        SetDirection(&player->motion.target, &input);
        func_056708(player, pressed, held);
        func_057470(player);
        func_056AA0(player, &player->up);
        func_056858(player, &player->motion.heading, player->motion.speed);
        func_057378(player);
        if (player->motion.stick_length < 0.10000000149011612f)
            player->motion.speed_target = 0.0f;
        else if (player->motion.stick_length < 1.0f)
            player->motion.speed_target = D_0020DCA8.speed * 0.5f;
        else
            player->motion.speed_target = D_0020DCA8.speed * 1.5f;
        if (player->motion.speed_target == 0.0f) {
            player->next_state = 0;
            func_04F430(player, 0, 0.125f, 0, 1, 0.0f);
        } else {
            player->motion.cycle = player->run_cycle;
            func_04BB70(player, &D_0020DCA8, 1, D_0020DCA8.limit, D_0020DCA8.minimum);
        }
        break;
    case 5:
        player->moving = 1;
        time = func_07FF08(player->model);
        if (player->weapon && IsWeaponReady(player)) {
            if (func_0802A0(player->weapon) != 3 && !func_08BEB0(player->weapon->channel))
                func_07FFB8(player->weapon, 0.0f, 3);
            player->weapon->channel->rate = 1.600000023841858f;
        }
        if (time < 0.4000000059604645f) {
            player->motion.turn_stiffness = 0.15000000596046448f;
            player->motion.stick_length = GetStick(stick, &input);
            Copy(&player->motion.target, &input);
            func_056AA0(player, &player->up);
        }
        if (time >= 0.4000000059604645f && time < 0.6666666865348816f) {
            player->motion.speed_target = D_002277D4;
            Spring(&player->motion.speed, &player->motion.speed_rate, player->motion.speed_target, player->motion.speed_stiffness, player->motion.speed_damping, player->motion.speed_limit);
        } else {
            player->motion.speed_target = 0.0f;
            Spring(&player->motion.speed, &player->motion.speed_rate, player->motion.speed_target, player->motion.speed_stiffness * 1.5f, player->motion.speed_damping, player->motion.speed_limit);
        }
        func_056858(player, &player->motion.heading, player->motion.speed);
        func_057378(player);
        if (func_07FF30(player->model, 0))
            player->next_state = 0;
        break;
    case 6:
        player->moving = 1;
        if (player->motion.speed_target != 0.0f)
            player->next_state = 1;
        if (func_07FF30(player->model, 1)) {
            player->next_state = 0;
            func_04F430(player, 0, 0.20000000298023224f, 0, 1, 0.0f);
        }
        break;
    case 2:
    slide:
        func_0575F8(player, -0.0030000004917383194f);
        func_057658(player);
        func_056AA0(player, &player->up);
        func_056858(player, &player->motion.heading, player->motion.speed);
        if (func_07FF30(player->model, 0))
            player->next_state = 3;
        break;
    case 3:
        func_0575F8(player, -0.0030000004917383194f);
        func_057658(player);
        func_056AA0(player, &player->up);
        func_056858(player, &player->motion.heading, player->motion.speed);
        func_0576B8(player);
        break;
    case 4:
        player->moving = 1;
        player->motion.speed_target = 0.0f;
        Spring(&player->motion.speed, &player->motion.speed_rate, player->motion.speed_target, player->motion.speed_stiffness * 1.5f, player->motion.speed_damping, player->motion.speed_limit);
        func_056858(player, &player->motion.heading, player->motion.speed);
        player->slide_time -= 0.03333333507180214f;
        if (player->slide_time <= 0.0f)
            goto idle;
        if (func_07FF30(player->model, 0))
            player->next_state = 0;
        break;
    case 7:
        player->moving = 1;
        player->flag_32 = 1;
        func_057378(player);
        time = func_07FF08(player->model);
        if (!func_08BEB0(player->model->channel) && time > 0.8333333134651184f) {
            player->motion.stick_length = GetStick(stick, &input);
            if (player->motion.stick_length >= 0.10000000149011612f)
                player->next_state = 1;
        } else {
            func_056398(player, 0.4000000059604645f, player->speed_cap);
        }
        if (func_07FF30(player->model, 0))
            player->next_state = 0;
        break;
    case 8:
        func_056398(player, 0.3333333432674408f, player->speed_cap);
        goto slide;
    case 9:
        if (player->weapon)
            func_06C200(player, player->weapon);
        else
            func_06C200(player, 0);
        if (func_06C470(player))
            player->next_state = 0;
        else
            player->on_target = func_06C8C8(player);
        if (player->weapon_state == 16) {
            if (player->stick.held & (D_0020D12C->layout == 2 ? 0x2200 : 0x2000)) {
                if (player->weapon && func_188388(player->weapon)) {
                    func_06C4A8(player, 0);
                    player->next_action = 0x25;
                    player->action_pending = 1;
                }
            }
        }
        break;
    case 10:
        if (player->weapon->state != 11)
            player->next_state = 0;
        func_056AA0(player, &player->up);
        func_057378(player);
        break;
    }
}
