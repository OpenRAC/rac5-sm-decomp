/* RAC5 role
 * Symbol: func_058B18
 * Name: UpdateGrapple
 * Kind: descriptive
 * Subsystem: Player / Grapple
 * Confidence: high
 * Behavior: Moves the player while a grapple line is in use. It aims at the
 *   target and fires the line, then either pulls the player along the line
 *   from the start point or lets the player swing below the target with a line
 *   of springy length. Releasing the button, or reaching the end of the pull,
 *   lets the player go with an upward speed.
 * Evidence: State 1 sets func_057FA8, which draws the line, as the update of
 *   the grapple object and calls func_0F4DE0 for the target once the line has
 *   arrived. State 3 interpolates the position between a saved start and the
 *   end of the line; state 4 keeps the player at the line length from the
 *   target, adds the stick input and uses func_058A40 to stay above the
 *   ground.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x058B18, LEVEL_21.REL + 0x058B18; 15
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x058B18 */
typedef struct Player Player;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Callbacks {
    char pad_00[0xDC];
    void (*update_DC)(void *context);
    char pad_E0[4];
    Player *player_E4;
} Callbacks;

typedef struct TargetSettings {
    char pad_00[0x14];
    float line_length_14;
    char pad_18[5];
    unsigned char swings_1D;
} TargetSettings;

typedef struct Object {
    Matrix transform_00;
    char pad_40[8];
    Callbacks *callbacks_48;
    char pad_4C[8];
    TargetSettings *settings_54;
} Object;

typedef struct Input {
    Vec4 stick_00;
    char pad_10[4];
    unsigned int buttons_14;
} Input;

struct Player {
    Matrix transform_000;
    char pad_040[0x80];
    Input input_0C0;
    char pad_0D8[0x2A];
    short motion_flags_102;
    char pad_104[4];
    unsigned short motion_state_108;
    char pad_10A[0x1E];
    float field_128;
    char pad_12C[0xC];
    float field_138;
    char pad_13C[4];
    float field_140;
    char pad_144[0x24];
    int airborne_168;
    char pad_16C[0x4C];
    float rise_speed_1B8;
    char pad_1BC[0x54];
    Vec4 facing_210;
    char pad_220[0x1C];
    float speed_23C;
    float wanted_speed_240;
    float field_244;
    char pad_248[0x28];
    float field_270;
    char pad_274[0x28];
    float field_29C;
    char pad_2A0[0x64];
    Vec4 body_up_304;
    char pad_314[0x288];
    void *actor_59C;
    char pad_5A0[4];
    Object *grapple_5A4;
    char pad_5A8[0x3F8];
    int gadget_9A0;
    char pad_9A4[0x1D4];
    int next_state_B78;
    float progress_B7C;
    float progress_step_B80;
    float line_length_B84;
    float line_speed_B88;
    Object *target_B8C;
    float line_phase_B90;
    char pad_B94[4];
    Vec4 start_B98;
    Vec4 swing_BA8;
    Vec4 push_BB8;
    unsigned char fired_BC8;
    unsigned char released_BC9;
    unsigned char pushing_BCA;
};

typedef struct Game {
    char pad_00[0x24];
    int control_mode_24;
} Game;

extern float D_00143F04;
extern Game *D_00148C2C;
extern Matrix D_0016C540;
extern Vec4 D_0016C608;
extern struct {
    float value;
} D_00179AB0;

extern float sqrtf(float x);
extern Matrix *func_000CC0(void);
extern void func_02F6D8(Player *player);
extern void func_057FA8(void *context);
extern int func_058A40(Player *player, float *height, Vec4 *normal);
extern float func_061860(void *actor);
extern int func_061888(void *actor, int scaled);
extern void func_0F4DE0(void);
extern void func_0F4DF0(void);
extern void func_0F4DF8(void);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float LengthSquared(const Vec4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline float Length(const Vec4 *v)
{
    return Sqrt(LengthSquared(v));
}

static inline float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Subtract(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void SetScaled(Vec4 *d, const Vec4 *s, float length)
{
    float scale = length / Length(s);

    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static inline void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void SetLength(Vec4 *v, float length)
{
    float square = LengthSquared(v);

    if (!(square < 2.3841858e-07f)) {
        float scale = length / Sqrt(square);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void Normalize(Vec4 *v)
{
    float square = LengthSquared(v);

    if (!(square < 2.3841858e-07f)) {
        float length = Sqrt(square);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline float Distance(const Vec4 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return Sqrt(x * x + y * y + z * z);
}

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void CopyAll(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline const float *MinRef(const float *a, const float *b)
{
    return (*a < *b) ? a : b;
}

static inline float Min(float a, float b)
{
    return *MinRef(&a, &b);
}

static inline const int *MinInt(const int *a, const int *b)
{
    return (*a < *b) ? a : b;
}

static inline void StepSpring(float *position, float *velocity, float target, float stiffness, float damping, float limit)
{
    int most = 2;
    int wanted = (int)(D_00143F04 * 59.998802f);
    int steps = *MinInt(&wanted, &most);

    if (steps > 0) {
        do {
            *velocity = (target - *position) * stiffness - *velocity * damping;
            if (*velocity > limit) {
                *velocity = limit;
            } else if (*velocity < -limit) {
                *velocity = -limit;
            }
            *position += *velocity;
        } while (--steps != 0);
    }
}

static inline void FaceTarget(Player *player)
{
    Subtract(&player->facing_210, &player->target_B8C->transform_00.position, &player->transform_000.position);
    player->facing_210.y = 0.0f;
    Normalize(&player->facing_210);
}

static inline void StopGrapple(Player *player)
{
    CopyAll(&player->body_up_304, &D_0016C608);
    player->grapple_5A4->callbacks_48->update_DC = 0;
    ((void (*)(Object *grapple))func_0F4DF0)(player->grapple_5A4);
}

static inline void MoveAlong(Vec4 *position, const Player *player, const Vec4 *end, float t)
{
    position->x = Lerp(player->start_B98.x, end->x, t);
    position->y = Lerp(player->start_B98.y, end->y, t);
    position->z = Lerp(player->start_B98.z, end->z, t);
}

static inline void LetGo(Player *player, float speed)
{
    player->motion_flags_102 = 0x40;
    player->speed_23C = player->wanted_speed_240 = speed;
    player->field_140 = 10.0001993f;
    player->field_244 = 0.0f;
    player->field_128 = 0.0f;
    player->field_138 = 0.0f;
    StopGrapple(player);
}

static inline const Matrix *GetCamera(void)
{
    if (func_000CC0())
        return func_000CC0();
    return &D_0016C540;
}

void func_058B18(Player *player)
{
    Input *input = &player->input_0C0;
    Vec4 delta;
    Vec4 before;
    Vec4 push;
    Vec4 normal;
    float height;

    func_02F6D8(player);
    switch (player->motion_state_108) {
    case 1:
        if (func_061860(player->actor_59C) >= 0.2f) {
            if (!player->fired_BC8) {
                ((void (*)(Object *grapple))func_0F4DF8)(player->grapple_5A4);
                player->fired_BC8 = 1;
            }
            player->grapple_5A4->callbacks_48->update_DC = func_057FA8;
            player->grapple_5A4->callbacks_48->player_E4 = player;
        }
        FaceTarget(player);
        if (!((D_00148C2C->control_mode_24 == 2 ? input->buttons_14 & 0x2200 : input->buttons_14 & 0x2000) && player->gadget_9A0 == 16))
            player->released_BC9 = 1;
        if (func_061888(player->actor_59C, 0) || player->line_phase_B90 == 1.0f) {
            ((void (*)(Object *target))func_0F4DE0)(player->target_B8C);
            if (player->released_BC9) {
                player->motion_flags_102 = 0;
                player->airborne_168 = 0;
                StopGrapple(player);
            } else {
                player->line_length_B84 = Distance(&player->target_B8C->transform_00.position, &player->transform_000.position);
                if (player->target_B8C->settings_54->swings_1D) {
                    player->next_state_B78 = 4;
                    Subtract(&player->swing_BA8, &player->target_B8C->transform_00.position, &player->transform_000.position);
                    player->swing_BA8.y = 0.0f;
                    SetLength(&player->swing_BA8, 0.10000001f);
                    player->pushing_BCA = 1;
                    SetScaled(&player->push_BB8, &player->swing_BA8, 0.0040000002f);
                } else {
                    player->next_state_B78 = 2;
                    player->line_length_B84 -= 1.0f;
                    CopyAll(&player->start_B98, &player->transform_000.position);
                }
                player->line_speed_B88 = 0.0f;
                player->progress_B7C = 0.0f;
                player->progress_step_B80 = player->line_length_B84 > 3.0f ? 0.40000004f / (player->line_length_B84 - 3.0f) : 1.0f;
            }
        }
        break;
    case 2:
        FaceTarget(player);
        if (func_061888(player->actor_59C, 0))
            player->next_state_B78 = 3;
        if (func_061860(player->actor_59C) < 0.06666667f)
            break;
    case 3: {
        float length;
        float speed;

        if (!((D_00148C2C->control_mode_24 == 2 ? input->buttons_14 & 0x2200 : input->buttons_14 & 0x2000) && player->gadget_9A0 == 16))
            player->released_BC9 = 1;
        FaceTarget(player);
        player->facing_210.w = 0.0f;
        Subtract(&player->body_up_304, &player->target_B8C->transform_00.position, &player->transform_000.position);
        Normalize(&player->body_up_304);
        Subtract(&delta, &player->target_B8C->transform_00.position, &player->start_B98);
        length = player->line_length_B84;
        if (length > 3.0f)
            SetLength(&delta, length - 3.0f);
        else
            SetLength(&delta, length);
        Add(&delta, &delta, &player->start_B98);
        player->progress_B7C = Min(1.0f, player->progress_step_B80 + player->progress_B7C);
        MoveAlong(&player->transform_000.position, player, &delta, player->progress_B7C);
        if (player->progress_B7C >= 1.0f || player->released_BC9) {
            player->airborne_168 = 1;
            player->rise_speed_1B8 = player->field_29C;
            speed = Min(0.40000004f, player->field_270 / D_00179AB0.value) * 0.2f;
            LetGo(player, speed);
        }
        break;
    }
    case 4: {
        TargetSettings *settings = player->target_B8C->settings_54;

        if (!((D_00148C2C->control_mode_24 == 2 ? input->buttons_14 & 0x2200 : input->buttons_14 & 0x2000) && player->gadget_9A0 == 16)) {
            player->airborne_168 = 1;
            player->rise_speed_1B8 = Min(0.20000002f, player->swing_BA8.y + 0.10000001f);
            LetGo(player, 0.21000001f);
        } else {
            Subtract(&player->body_up_304, &player->target_B8C->transform_00.position, &player->transform_000.position);
            Normalize(&player->body_up_304);
            StepSpring(&player->line_length_B84, &player->line_speed_B88, settings->line_length_14, 0.1f, 0.2f, 0.5f);
            Subtract(&delta, &player->transform_000.position, &player->target_B8C->transform_00.position);
            SetLength(&delta, player->line_length_B84);
            Add(&player->transform_000.position, &player->target_B8C->transform_00.position, &delta);
            CopyAll(&before, &player->transform_000.position);
            Add(&player->transform_000.position, &player->transform_000.position, &player->swing_BA8);
            player->transform_000.position.y -= 0.01f;
            Subtract(&delta, &player->transform_000.position, &player->target_B8C->transform_00.position);
            SetLength(&delta, player->line_length_B84);
            Add(&player->transform_000.position, &player->target_B8C->transform_00.position, &delta);
            Subtract(&player->swing_BA8, &player->transform_000.position, &before);
            Scale(&player->swing_BA8, 0.99f);
            push = input->stick_00;
            if (player->pushing_BCA) {
                Copy(&push, &player->push_BB8);
                if (Dot(&player->push_BB8, &player->swing_BA8) < 0.0f || -delta.y < 2.0f)
                    player->pushing_BCA = 0;
            } else {
                Scale(&push, 0.0060000001f);
            }
            Add(&player->swing_BA8, &player->swing_BA8, &push);
            Copy(&delta, &GetCamera()->forward);
            delta.y = 0.0f;
            Normalize(&delta);
            if (!func_058A40(player, &height, &normal)) {
                float lowest = height + 0.4f;

                if (player->transform_000.position.y < lowest)
                    player->transform_000.position.y = lowest;
            }
        }
        break;
    }
    }
}
