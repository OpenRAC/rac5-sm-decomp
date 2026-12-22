/* RAC5 role
 * Symbol: func_0513B8
 * Name: UpdateHoverMovement
 * Kind: inferred
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Per-frame update of a player movement mode. It moves the
 *   player's height toward a target height with a damped spring whose step
 *   count depends on the frame time. It then keeps a three-state machine:
 *   idle, moving when the input strength is not zero, and leaving when a jump
 *   button was held and the timer is zero, with an animation for each change.
 *   While moving it emits particles, probes the ground, takes the height of a
 *   kind 2 ground as the new target and clears the current action when the
 *   ground is near. When the leaving animation is over it sets the values of
 *   the following action.
 * Evidence: func_1DA670 converts the scaled frame time, func_04B6A0 starts
 *   an animation, func_107FE8 emits particles, and func_047828 reports the
 *   ground height and kind. func_086500 and func_07A118 read the state of the
 *   animation object. That kind 2 is a water surface and that the mode is
 *   swimming or hovering is inferred only.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0513B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0513B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x48];
    int status;
} Pose;

typedef struct {
    char pad00[0x18];
    unsigned int held;
} Input;

typedef struct {
    char pad000[0x30];
    Vec3 position;
    char pad03C[0xC0 - 0x3C];
    Input input;
    char pad0DC[0x102 - 0xDC];
    unsigned short action;
    char pad104[4];
    unsigned short state;
    unsigned short last_state;
    char pad10C[0x128 - 0x10C];
    int w128;
    int w12C;
    char pad130[0x140 - 0x130];
    float f140;
    char pad144[0x168 - 0x144];
    int w168;
    char pad16C[0x1B8 - 0x16C];
    float f1B8;
    char pad1BC[0x240 - 0x1BC];
    float speed;
    char pad244[0x2DC - 0x244];
    float height;
    float target;
    float velocity;
    char pad2E8[4];
    float damping;
    float limit;
    char pad2F4[0x59C - 0x2F4];
    Pose *pose;
    char pad5A0[0x960 - 0x5A0];
    unsigned long flags;
    char pad968[0xA98 - 0x968];
    float timer;
} Player;

typedef struct {
    char pad00[0x24];
    int mode;
} Settings;

extern float D_001DE61C;
extern Settings *D_001E332C[1];
extern int D_001E3338;
extern void *D_001E3B4C;
extern void *D_001E3B50;
extern char D_00224B30[];
extern char D_00224B80[];
extern float D_001FCD58;

extern void func_051270(Player *player);
extern void func_0512F0(Player *player);
extern unsigned int func_1DA670(float value);
extern int func_04B6A0(Player *player, unsigned int index, float blend, int first, int second, float rate);
extern void func_046B48(Player *player);
extern void func_107FE8(void *pool, Vec3 *origin, void *config, float low, float high);
extern int func_047828(Player *player, float *height, float *water, int *kind, Vec3 *normal, float reach, float scale);
extern int func_086500(int object);
extern float func_07A118(Pose *pose);

static __inline__ const unsigned int *MinRef(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int Min(unsigned int a, unsigned int b)
{
    return *MinRef(&a, &b);
}

static __inline__ void Spring(float *value, float target, float *speed, float stiffness, float damping, float limit)
{
    unsigned int steps = Min(func_1DA670(D_001DE61C * 59.998802f), 2);
    unsigned int i;

    for (i = 0; i < steps; i++) {
        float next = *speed + ((target - *value) * stiffness - *speed * damping);

        *speed = next;
        if (next > limit) {
            *speed = limit;
        } else if (next < -limit) {
            *speed = -limit;
        }
        *value += *speed;
    }
}

static __inline__ void SetState(Player *player, int state)
{
    player->state = state;
    player->last_state = state;
}

void func_0513B8(Player *player)
{
    Input *input = &player->input;
    unsigned int held;

    player->flags |= 1UL << 40;
    func_051270(player);
    held = input->held;
    func_0512F0(player);
    Spring(&player->height, player->target, &player->velocity, 0.01f, player->damping, player->limit);
    player->position.y = player->height;
    if (D_001E332C[0]->mode == 2 ? held & 0x4100 : held & 0x4000) {
        if (player->timer == 0.0f && player->state < 2) {
            SetState(player, 2);
            func_04B6A0(player, 0x25, 0.2f, 0, 1, 0.0f);
        }
    }
    if (player->state == 0 && player->speed != 0.0f) {
        SetState(player, 1);
        func_04B6A0(player, 0x26, 0.3f, 0, 1, 0.0f);
    }
    if (player->state == 1) {
        func_046B48(player);
        func_107FE8(D_001E3B4C, &player->position, D_00224B30, 0.52359879f, 1.0471976f);
        if ((D_001E3338 & 3) == 0) {
            func_107FE8(D_001E3B50, &player->position, D_00224B80, 1.0471976f, 1.4835298f);
        }
        if (player->speed == 0.0f) {
            SetState(player, 0);
            func_04B6A0(player, 0x24, 0.4f, 0, 1, 0.0f);
        } else {
            float height = 0.0f;
            float water = 0.0f;
            int kind;
            int found = func_047828(player, &height, &water, &kind, 0, 1000.0f, 2.0f);

            if (kind == 2) {
                player->target = water;
                if (found == 0 && water - height < D_001FCD58) {
                    player->action = 0;
                }
            } else if (found == 0) {
                player->action = 0;
            }
        }
    }
    if (player->state == 2 && func_086500(player->pose->status) == 0 && func_07A118(player->pose) > 0.2f) {
        player->timer = 4.0000796f;
        player->action = 0x1D;
        player->f140 = 1000.0f;
        player->w168 = 1;
        player->w128 = 0;
        player->w12C = 0;
        player->f1B8 = 0.17f;
    }
}
