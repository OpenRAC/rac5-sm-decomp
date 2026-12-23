/* RAC5 role
 * Symbol: func_0575B8
 * Name: UpdateGrindRail
 * Kind: descriptive
 * Subsystem: Player / Grind rails
 * Confidence: high
 * Behavior: Moves the player for one frame while a grind rail is set, by the
 *   rail state. The normal, hop and landing states advance along the path,
 *   blend into a new rail over 60 frames after a change, pull the player to
 *   the path point and the heading to the path direction with springs, and run
 *   the hop height until the player lands again. When the path ends the
 *   function asks for the fall state, which applies gravity, looks for ground
 *   and turns the player toward the stick direction. Two other states move the
 *   player along the rail at a speed of their own while an animation plays,
 *   and the last one pulls the player to an exit point and then returns to the
 *   ground or death state. At the end the position is written, objects along
 *   the way are touched and the model takes the matrix of the player.
 * Evidence: LEVEL_01:0x058218 chooses the next grind rail from the same path
 *   set and field 0xCC8, func_056FB0 turns the pad into the requests of field
 *   0xCC4, func_057180 advances the path timer and func_057370 tests the end
 *   of the path. func_048900 is the landing test of a fall and func_056AD0
 *   sweeps the touches of the movement. State 0x2C is also chosen when the
 *   health field 0x96C is not positive.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0575B8; 6 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0575B8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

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

typedef struct Path {
    char pad_00[4];
    Vec4 *points_04;
    char pad_08[0xC];
    unsigned short count_14;
} Path;

typedef struct RailSet {
    char pad_00[0x10];
    Path *main_10;
    float speed_14;
    Path *paths_18[20];
} RailSet;

typedef struct RailActor {
    char pad_00[0x54];
    RailSet *rails_54;
} RailActor;

typedef struct Spring {
    float value_00;
    float target_04;
    float rate_08;
    float stiffness_0C;
    float damping_10;
    float limit_14;
} Spring;

typedef struct Player {
    Matrix matrix_000;
    char pad_040[0x102 - 0x40];
    unsigned short next_state_102;
    char pad_104[4];
    unsigned short state_108;
    unsigned short last_state_10A;
    char pad_10C[0x200 - 0x10C];
    Vec4 heading_200;
    Vec4 target_210;
    Vec4 heading_rate_220;
    char pad_230[0x23C - 0x230];
    Spring speed_23C;
    char pad_254[0x26C - 0x254];
    float stick_26C;
    char pad_270[0x2DC - 0x270];
    float ground_2DC;
    float height_2E0;
    float height_2E4;
    char pad_2E8[0x36C - 0x2E8];
    int animation_36C;
    char pad_370[0x59C - 0x370];
    struct Model *model_59C;
    char pad_5A0[0x5C8 - 0x5A0];
    int hidden_5C8;
    char pad_5CC[0x96C - 0x5CC];
    float health_96C;
    char pad_970[0xC74 - 0x970];
    unsigned int flags_C74;
    Vec3 exit_C78;
    char pad_C84[4];
    int segment_C88;
    char pad_C8C[0xC98 - 0xC8C];
    Vec3 rate_C98;
    RailActor *rail_actor_CA4;
    Vec3 base_CA8;
    float hop_CB4;
    float hop_speed_CB8;
    float gravity_CBC;
    float height_CC0;
    int request_CC4;
    int rail_CC8;
    float blend_CCC;
    float delay_CD0;
    float speed_CD4;
    char pad_CD8[0xCEC - 0xCD8];
    int effect_CEC;
    int sound_CF0;
} Player;

typedef struct Model {
    Matrix matrix_00;
} Model;

extern "C" {
extern float D_001DE61C;
extern bool D_001DE78C;
extern bool D_001E3BB4;
extern bool D_00224C30;

extern float sqrtf(float value);
extern float fabsf(float value);
extern void func_0381F8(Player *player, int index, unsigned int value);
extern float func_046548(Player *player);
extern void func_046AE8(Player *player, Vec4 *direction, float scale);
extern void func_048090(Player *player, float step);
extern void func_0480C0(Player *player);
extern int func_048900(Player *player);
extern int func_04B6A0(Player *player, unsigned int animation, float blend, int first, int second, float rate);
extern int func_04B700(Player *player);
extern void func_0546C0(Player *player, Vec3 *from, Vec3 *to, Vec4 *heading);
extern int func_0549C0(Vec4 *out, Path *path, int index, float threshold);
extern void func_0561E8(Player *player);
extern void func_056AD0(Player *player, Vec3 *movement, Path *path);
extern void func_056FB0(Player *player);
extern int func_057180(float step, Vec3 *out, Player *player, Path *path);
extern int func_057370(Player *player, Path *path, int mode);
extern void func_057538(Player *player, Vec3 *source, int enabled);
extern float func_07A118(Model *model);
extern int func_07A140(Model *model, int mode);
extern void func_07A398(Model *model, unsigned int animation, float blend, int first, int second, float rate);
extern void func_122F80(Matrix *right, Vec4 *up, Vec4 *forward);
extern void func_131830(Model *model, int mode);
extern void func_131838(int *sound, Model *model, int mode);
extern void func_131860(int effect, Vec3 *position);
extern void func_131868(int effect);
extern void func_19BD18(Player *player, int flag, int mode);
extern unsigned int func_1DA670(float value);
}

static inline void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Sub3(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Lerp3(Vec3 *d, const Vec3 *a, const Vec3 *b, float t)
{
    float s = 1.0f - t;

    d->x = a->x * s + b->x * t;
    d->y = a->y * s + b->y * t;
    d->z = a->z * s + b->z * t;
}

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline void Scale3(Vec3 *v, float k)
{
    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
}

static inline void Normalize3(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    length = Sqrt(square);
    scale = 1.0f / length;
    Scale3(v, scale);
}

static inline int *Min(int *a, int *b)
{
    return *a < *b ? a : b;
}

static inline unsigned int *MinUnsigned(unsigned int *a, unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline void StepSpring(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    int steps = (int)(D_001DE61C * 59.998802f);
    int most = 2;
    int count = *Min(&steps, &most);
    int i;

    for (i = 0; i < count; i++) {
        *rate = (target - *value) * stiffness - *rate * damping;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline unsigned int ToUnsigned(float value)
{
    return func_1DA670(value);
}

static inline void StepDamped(float *value, float *rate, float target, float stiffness, float damping, float limit)
{
    unsigned int steps = ToUnsigned(D_001DE61C * 59.998802f);
    unsigned int most = 2;
    unsigned int count = *MinUnsigned(&steps, &most);
    unsigned int i;

    for (i = 0; i < count; i++) {
        *rate += (target - *value) * stiffness - *rate * damping;
        if (*rate > limit)
            *rate = limit;
        else if (*rate < -limit)
            *rate = -limit;
        *value += *rate;
    }
}

static inline void StepSpring3(Vec3 *value, const Vec3 *target, Vec3 *rate, float stiffness, float damping, float limit)
{
    StepSpring(&value->x, &rate->x, target->x, stiffness, damping, limit);
    StepSpring(&value->y, &rate->y, target->y, stiffness, damping, limit);
    StepSpring(&value->z, &rate->z, target->z, stiffness, damping, limit);
}

static inline void StepDamped3(Vec3 *value, Vec3 *rate, const Vec3 *target, float stiffness, float damping, float limit)
{
    StepDamped(&value->x, &rate->x, target->x, stiffness, damping, limit);
    StepDamped(&value->y, &rate->y, target->y, stiffness, damping, limit);
    StepDamped(&value->z, &rate->z, target->z, stiffness, damping, limit);
}

static inline void TurnHeading(Player *player)
{
    StepDamped3((Vec3 *)&player->heading_200, (Vec3 *)&player->heading_rate_220, (Vec3 *)&player->target_210, 0.1f, 0.2f, 0.4f);
    Normalize3((Vec3 *)&player->heading_200);
    func_122F80(&player->matrix_000, &player->matrix_000.up, &player->heading_200);
    Copy3((Vec3 *)&player->matrix_000.forward, (Vec3 *)&player->heading_200);
}

static inline void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->position.x = s->position.x;
    d->position.y = s->position.y;
    d->position.z = s->position.z;
    d->position.w = s->position.w;
}

static inline Path *GetRail(Player *player, RailSet *rails)
{
    if (player->rail_CC8 >= 0)
        return rails->paths_18[player->rail_CC8];
    return rails->main_10;
}

static inline void SetFlag(unsigned int *flags, unsigned int flag)
{
    *flags |= flag;
}

static inline bool IsOnRail(const Player *player)
{
    return player->rail_actor_CA4 != 0;
}

static inline bool IsHopAnimation(int animation)
{
    return animation == 0x45 || animation == 0x46;
}

static inline bool IsHopping(Player *player)
{
    return (unsigned int)(player->state_108 - 2) < 3;
}

static inline void StepHop(Player *player)
{
    float hop = player->hop_CB4 + player->hop_speed_CB8;

    player->hop_speed_CB8 -= player->gravity_CBC;
    player->hop_CB4 = (hop + fabsf(hop)) * 0.5f;
}

extern "C" void func_0575B8(Player *player)
{
    RailSet *rails;
    Path *path;
    Vec3 source;
    Vec3 point;
    Vec3 from;
    Vec3 position;
    int moving;

    if (!IsOnRail(player))
        return;
    rails = player->rail_actor_CA4->rails_54;
    path = GetRail(player, rails);
    player->flags_C74 &= ~1;
    moving = 0;
    switch (player->state_108) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 6: {
        int result;

        SetFlag(&player->flags_C74, 1);
        result = func_057180(rails->speed_14, &point, player, path);
        source = point;
        if (player->state_108 == 2) {
            Lerp3(&point, &point, &player->base_CA8, player->blend_CCC / 60.001194f);
            player->blend_CCC -= 1.0f;
            if (player->blend_CCC <= 0.0f) {
                player->blend_CCC = 0.0f;
                player->last_state_10A = player->state_108 = 3;
            }
        }
        if (func_057370(player, path, result)) {
            if (!IsHopping(player))
                player->hop_speed_CB8 = 0.0f;
            player->request_CC4 = 5;
            player->height_CC0 = point.y;
        } else {
            func_056FB0(player);
            from = player->base_CA8;
            moving = 1;
            func_0549C0(&player->target_210, path, player->segment_C88, 0.015625f);
            StepSpring3(&player->base_CA8, &point, &player->rate_C98, 0.2f, 0.4f, 0.8f);
            TurnHeading(player);
            if (func_07A140(player->model_59C, 0)) {
                if (player->animation_36C == 0x46)
                    player->request_CC4 = 1;
                if (IsHopAnimation(player->animation_36C))
                    func_04B6A0(player, 0x42, 0.25f, 0, 1, 0.0f);
            }
            if (player->state_108 == 6)
                func_0561E8(player);
            if (player->state_108 == 1 || player->state_108 == 6) {
                if (func_04B700(player) != 0x5E) {
                    func_0546C0(player, &from, &player->base_CA8, &player->heading_200);
                    if (player->sound_CF0 == 0 && !D_00224C30) {
                        func_131830(player->model_59C, 2);
                        func_131838(&player->sound_CF0, player->model_59C, 0);
                    }
                }
            }
        }
        if (IsHopping(player)) {
            float hop = player->hop_CB4 + player->hop_speed_CB8;

            player->hop_CB4 = hop;
            player->hop_speed_CB8 -= player->gravity_CBC;
            if (hop < 0.0f) {
                if (!D_00224C30)
                    func_131830(player->model_59C, 2);
                player->hop_CB4 = 0.0f;
                player->request_CC4 = 1;
                player->animation_36C = 0x42;
                func_07A398(player->model_59C, 0x42, 0.25f, 0, 1, 0.0f);
            }
        }
        break;
    }
    case 9:
        StepSpring3(&player->base_CA8, &player->exit_C78, &player->rate_C98, 0.05f, 0.4f, 0.8f);
        TurnHeading(player);
        if (fabsf(player->rate_C98.x) < 0.01f && fabsf(player->rate_C98.y) < 0.01f && fabsf(player->rate_C98.z) < 0.01f) {
            if (player->health_96C <= 0.0f || D_001E3BB4) {
                player->next_state_102 = 0x2C;
            } else {
                player->next_state_102 = 0;
                func_04B6A0(player, 0, 0.4f, 0, 1, 0.0f);
            }
            player->height_2E4 = 0.0f;
            player->height_2E0 = player->ground_2DC = player->base_CA8.y + player->hop_CB4;
        }
        break;
    case 5:
        SetFlag(&player->flags_C74, 1);
        TurnHeading(player);
        func_048090(player, -player->gravity_CBC);
        func_0480C0(player);
        func_048900(player);
        StepSpring(&player->speed_23C.value_00, &player->speed_23C.rate_08, player->speed_23C.target_04,
                   player->speed_23C.stiffness_0C, player->speed_23C.damping_10, player->speed_23C.limit_14);
        func_046AE8(player, &player->target_210, player->speed_23C.value_00);
        player->stick_26C = 1.0f;
        func_046548(player);
        CopyMatrix(&player->model_59C->matrix_00, &player->matrix_000);
        func_19BD18(player, 0, 1);
        if (D_001E3BB4 && player->height_CC0 - player->matrix_000.position.y > 1.0f)
            player->next_state_102 = 0x2C;
        return;
    case 7:
        player->delay_CD0 = 15.0f;
        moving = 1;
        func_057180(-player->speed_CD4, &point, player, path);
        source = point;
        func_0549C0(&player->target_210, path, player->segment_C88, 0.015625f);
        StepSpring3(&player->base_CA8, &point, &player->rate_C98, 0.2f, 0.4f, 0.8f);
        TurnHeading(player);
        StepHop(player);
        if (func_07A140(player->model_59C, 0) && player->animation_36C == 0x13) {
            if (player->health_96C <= 0.0f) {
                player->next_state_102 = 0x2C;
            } else if (player->hop_CB4 <= 0.0f) {
                player->request_CC4 = 1;
                player->hop_CB4 = 0.0f;
                func_04B6A0(player, 0x42, 0.25f, 0, 1, 0.0f);
            }
        }
        break;
    case 8:
        player->delay_CD0 = 15.0f;
        moving = 1;
        func_057180(-player->speed_CD4, &point, player, path);
        source = point;
        func_0549C0(&player->target_210, path, player->segment_C88, 0.015625f);
        StepSpring3(&player->base_CA8, &point, &player->rate_C98, 0.2f, 0.4f, 0.8f);
        TurnHeading(player);
        if ((func_07A118(player->model_59C) > 0.8f || func_07A140(player->model_59C, 0)) && player->animation_36C == 0x3D) {
            if (player->health_96C <= 0.0f) {
                player->next_state_102 = 0x2C;
            } else {
                if (player->hop_CB4 > 0.0f) {
                    player->request_CC4 = 4;
                    player->animation_36C = 5;
                } else {
                    player->request_CC4 = 1;
                    player->animation_36C = 0x42;
                }
                func_07A398(player->model_59C, player->animation_36C, 0.25f, 0, 1, 0.0f);
            }
            func_131868(player->effect_CEC);
        } else {
            position.x = player->matrix_000.position.x;
            position.y = player->matrix_000.position.y + 0.75f;
            position.z = player->matrix_000.position.z;
            func_131860(player->effect_CEC, &position);
        }
        break;
    }
    if (player->hidden_5C8 == 0) {
        func_0381F8(player, 4, 0x2DF5E520);
        func_0381F8(player, 5, 0x2DF5E520);
    }
    Copy3(&point, (Vec3 *)&player->matrix_000.position);
    Copy3((Vec3 *)&player->matrix_000.position, &player->base_CA8);
    player->matrix_000.position.y += player->hop_CB4;
    func_057538(player, &source, moving);
    player->delay_CD0 -= 1.0f;
    if (player->delay_CD0 < 0.0f) {
        Sub3(&from, (Vec3 *)&player->matrix_000.position, &point);
        func_056AD0(player, &from, path);
    }
    CopyMatrix(&player->model_59C->matrix_00, &player->matrix_000);
    if (D_001E3BB4)
        D_001DE78C = 0;
}
