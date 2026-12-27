/* RAC5 role
 * Symbol: func_055330
 * Name: UpdateModeState
 * Kind: inferred
 * Subsystem: Hero / Movement
 * Confidence: medium
 * Behavior: Runs the current state of one movement mode of the hero for a
 *   frame. It turns the stick and buttons into sideways speed, rise and fall,
 *   starts the motions with func_0619E8 and writes the next state into the
 *   request record at D_00181288, which is taken over after this call. The
 *   states cover standing, walking, a jump that can hover while the jump
 *   button is held, a landing delay, a punch that calls func_055D58 once, and
 *   two ways to leave the mode.
 * Evidence: LEVEL_01:0x063628 calls this function each frame and then
 *   LEVEL_01:0x063C18, which consumes the requested state. func_046370 and
 *   func_045C68 steer the sideways velocity, func_0551E0 tests for ground and
 *   func_055D58 pushes the objects hit by the punch. Which character or gadget
 *   the mode belongs to is unknown.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x055420
 */

/* LEVEL_15.REL:0x055420 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 direction;
    float magnitude;
    int buttons;
    int pressed;
    float x;
    float y;
} Input;

typedef struct {
    char pad00[0x48];
    void *playback;
} Model;

typedef struct {
    char pad000[0x30];
    Vec4 position;
    char pad040[0x80];
    Input input;
    char pad0E4[0x1E];
    unsigned short next_mode;
    char pad104[4];
    unsigned short state;
    char pad10A[0x3A];
    float landing;
    char pad148[0x70];
    float fall_speed;
    char pad1BC[0x44];
    Vec4 slide_force;
    Vec4 slide_velocity;
    char pad220[0x1C];
    float force_scale;
    float speed;
    char pad244[0x28];
    float blend;
    float rate;
    char pad274[0x80];
    Vec4 surface_normal;
    char pad304[0x68];
    int pose;
    char pad370[0x22C];
    Model *model;
    char pad5A0[0x3CC];
    float height;
    char pad970[0x488];
    Vec4 exit_point;
} Player;

typedef struct {
    unsigned int id;
    float low;
    float high;
    float start;
    float end;
    int pad14;
    int side;
} Range;

typedef struct {
    char pad00[0x20];
    int pending_state;
    float rate;
    float hover_time;
    char pad2C[0x18];
    unsigned char flags;
} State;

typedef struct {
    char pad00[0x24];
    int scheme;
} Options;

extern struct {
    Options *current;
} D_00148C2C;
extern struct {
    float value;
} D_00149614;
extern Range D_00149618[];
extern float D_00149634;
extern float D_00149650;
extern State D_00181288;

extern float fabsf(float x);
extern void func_02EC40(Player *player, Vec4 *point);
extern void func_03AED0(Player *player, Vec4 *force, float scale);
extern void func_03AF30(Player *player);
extern void func_03B4B0(Player *player, float step, float radius, float lift, int mask, int value);
extern int func_03C138(Player *player, Range *ranges, int index, float limit, float minimum);
extern void func_03DFF0(Player *player);
extern void func_045C68(Player *player, float threshold, float delay);
extern float func_046370(Player *player, Vec4 *up);
extern void func_055148(Player *player);
extern void func_0551E0(Player *player);
extern void func_055260(Player *player);
extern void func_055D58(Player *player);
extern void func_056180(Player *player);
extern void func_05B8D0(Player *player, int arg);
extern int func_05BB40(Player *player);
extern void func_05BF10(Player *player, float *step, float *radius);
extern float func_061860(Model *model);
extern int func_061888(Model *model, int mode);
extern void func_061910(Model *model, float time, unsigned int animation);
extern void func_0619E8(Model *model, unsigned int animation, float blend, int a, int b, float start);
extern int func_061B00(Model *model);
extern int func_06D288(void *playback);
extern void func_0868C8(int index, unsigned int value, int first, int second, int third, int extra);
extern int func_086900(int index);

#define IS_JUMP_HELD(buttons) (D_00148C2C.current->scheme == 2 ? (buttons) & 0x4100 : (buttons) & 0x4000)

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Scale(Vec3 *out, float scale, const Vec4 *v)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Play(Player *player, int animation, float blend)
{
    player->pose = animation;
    func_0619E8(player->model, animation, blend, 0, 1, 0.0f);
}

static __inline__ float GetStick(Vec4 *direction, const Input *input)
{
    *direction = input->direction;
    return input->magnitude;
}

static __inline__ int CanPunch(void)
{
    return (D_00181288.flags ^ 1) & 1;
}

static __inline__ void SetSlide(Player *player, const Input *input)
{
    Vec4 direction;

    player->blend = GetStick(&direction, input);
    Copy(&player->slide_velocity, &direction);
    func_046370(player, &player->surface_normal);
}

static __inline__ void Move(Player *player)
{
    Vec3 step;

    Scale(&step, player->force_scale, &player->slide_force);
    Add(&player->position, &player->position, &step);
}

static __inline__ float Abs(float x)
{
    return fabsf(x);
}

void func_055330(Player *player)
{
    Input *input = &player->input;
    float x, y;

    switch (player->state) {
    case 0:
    idle:
        x = input->x;
        y = input->y;
        if (Abs(x) > 0.1f || Abs(y) > 0.1f)
            D_00181288.pending_state = 1;
        func_055148(player);
        func_055260(player);
        break;
    case 1:
        func_055260(player);
        SetSlide(player, input);
        func_03AF30(player);
        func_055148(player);
        if (player->blend < 0.1f)
            player->speed = 0.0f;
        else
            player->speed = player->blend < 1.0f ? D_00149634 : D_00149650;
        if (player->speed == 0.0f && D_00181288.pending_state == -1) {
            D_00181288.pending_state = 0;
            Play(player, 0, 0.125f);
            break;
        }
        player->rate = D_00181288.rate;
        func_03C138(player, D_00149618, -1, D_00149618[2].low, D_00149618[0].low);
        break;
    case 11: {
        int buttons;

        SetSlide(player, input);
        func_03AED0(player, &player->slide_force, player->force_scale);
        player->fall_speed = 0.0f;
        player->speed = player->blend * (0.02f * STEP);
        player->position.y -= (0.01f * STEP);
        buttons = input->buttons;
        if (!IS_JUMP_HELD(buttons)) {
            D_00181288.pending_state = 4;
            D_00181288.hover_time = (5.0000996589660645f / STEP);
            func_056180(player);
        }
        func_0551E0(player);
        break;
    }
    case 2:
        if (func_061888(player->model, 0)) {
            D_00181288.pending_state = 3;
            D_00181288.hover_time = (5.0000996589660645f / STEP);
        }
        /* fall through */
    case 3:
    rising:
    {
        int buttons = input->buttons;

        if (!IS_JUMP_HELD(buttons))
            player->state = 4;
    }
        /* fall through */
    case 4:
        SetSlide(player, input);
        func_03AED0(player, &player->slide_force, player->force_scale);
        player->position.y += player->fall_speed;
        player->fall_speed -= 0.00288f;
        player->speed = player->blend * (0.02f * STEP);
        if (player->fall_speed < -0.28f)
            player->fall_speed = -0.28f;
        if (player->state == 4) {
            int buttons = input->buttons;

            if (IS_JUMP_HELD(buttons) && D_00181288.hover_time <= 0.0f)
                D_00181288.pending_state = 11;
        }
        D_00181288.hover_time -= 1.0f;
        if (player->fall_speed < 0.0f)
            func_0551E0(player);
        break;
    case 5:
        if (func_061888(player->model, 0)) {
            D_00181288.pending_state = 0;
            Play(player, 0, 0.15f);
        }
        player->landing -= (1.0f / 25.0f);
        if (player->landing <= 0.0f)
            goto idle;
        break;
    case 6: {
        float time = func_061860(player->model);

        func_055148(player);
        if (time >= 0.1f && time <= 0.26666668f)
            player->speed = 0.08399999f;
        else
            player->speed = 0.0f;
        Move(player);
        if (func_061888(player->model, 0)) {
            D_00181288.pending_state = 0;
            D_00181288.flags &= ~1;
            Play(player, 0, 0.15f);
        } else if (CanPunch()) {
            if (func_061860(player->model) >= 0.16666667f)
                func_055D58(player);
        }
        break;
    }
    case 9:
        if (func_061888(player->model, 0)) {
            D_00181288.pending_state = 0;
            Play(player, 0, 0.25f);
        }
        break;
    case 7: {
        float time;

        func_055148(player);
        time = func_061860(player->model);
        if (!func_06D288(player->model->playback) && time > 0.4f) {
            Vec4 direction;

            if (GetStick(&direction, input) >= 0.1f)
                goto idle;
        } else {
            func_045C68(player, 0.33333334f, (3.0f / 50.0f));
        }
        if (func_061888(player->model, 0)) {
            D_00181288.pending_state = 0;
            Play(player, 0, 0.15f);
        }
        break;
    }
    case 8:
        if (func_061860(player->model) > 0.33333334f) {
            D_00181288.pending_state = 4;
            Play(player, 5, 0.15f);
            D_00181288.hover_time = (5.0000996589660645f / STEP);
        }
        func_045C68(player, 0.33333334f, (3.0f / 50.0f));
        goto rising;
    case 10:
        if (func_061B00(player->model) != 9) {
            func_0619E8(player->model, 9, 0.15f, 0, 1, 0.0f);
        } else if (func_061888(player->model, 0)) {
            func_0868C8(0, 0xFF000000, 0x26, 0x26, 2, 0);
            if (func_086900(0)) {
                player->next_mode = 0x21;
                player->height = D_00149614.value;
                player->pose = 0;
                func_061910(player->model, 0.0f, 0);
                func_03DFF0(player);
            }
        }
        break;
    case 12: {
        float step;
        float radius;

        func_05BF10(player, &step, &radius);
        func_03B4B0(player, step, radius, 0.0f, 0x68, 0);
        func_05B8D0(player, 0);
        if (func_05BB40(player)) {
            func_02EC40(player, &player->exit_point);
            D_00181288.pending_state = 0;
        }
        break;
    }
    }
}
