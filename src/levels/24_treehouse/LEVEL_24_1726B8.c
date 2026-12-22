/* RAC5 role
 * Symbol: func_1726B8
 * Name: UpdateMiniTurretGlove
 * Kind: descriptive
 * Subsystem: Moby classes / MiniTurretGlove
 * Confidence: medium
 * Behavior: Per-frame update of the turret glove. It makes sure a turret
 *   record exists for the player. When the launch delay runs out, or early
 *   when the fire input is held, it launches the turret from the glove toward
 *   the marked spot, with the full speed when the spot is above and a speed
 *   computed from the fall otherwise. It counts the cooldown down, and when it
 *   is zero, ammunition is left and the fire input is held, it tests the spot;
 *   on a valid spot and a button press it takes one unit of ammunition, starts
 *   a cooldown of 180 and a launch delay of 26, and enters mode 5.
 * Evidence: The function is the update slot of the MiniTurretGlove class.
 *   func_172B08 finds or creates the turret record of the player, func_021A40
 *   reads the ammunition of the current gadget, func_034DC8 returns the input
 *   words, and D_00360C68 divides the fall height as a gravity value would.
 *   The exact tests of func_064898 on the spot are not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1726B8; one complete USA placement
 */

/* LEVEL_24.REL:0x1726B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    unsigned int low;
    int high;
} Pair;

typedef struct Rec Rec;

typedef struct {
    char pad00[0x40];
    int ammo;
} Slot;

typedef struct {
    char pad00[0x10];
    Vec3 up;
} Pool;

typedef struct {
    char pad00[0xF8];
    int index;
} Player;

typedef struct {
    Player *player;
    int mode;
    float cooldown;
    float delay;
    Vec3 spot;
    Rec *turret;
    char probe[0x29];
    unsigned char valid;
} State;

typedef struct {
    Mat4 matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0x12];
    State *state;
} Actor;

typedef struct {
    char pad00[0x24];
    int scheme;
} Settings;

typedef struct {
    char pad00[4];
    unsigned int held;
} Pad;

extern Pool *D_002015DC;
extern Vec3 D_001F1B18;
extern char D_00360C58[];
extern float D_00360C68;
extern float D_00360C6C;
extern Settings *D_001C4C2C;

extern Rec *func_172B08(Actor *actor, Player *player);
extern Slot *func_022400(int slot, int index);
extern Pair func_034DC8(void);
extern void func_033138(Player *player, int enable);
extern int func_034258(void);
extern void func_11BA10(Vec3 *out, Mat4 *matrix, Vec3 *v);
extern void *func_171E58(Pool *pool, Rec *turret, Vec3 *from, Vec3 *direction, float speed);
extern int func_0771B0(Actor *actor, int value);
extern int func_021A40(Player *player);
extern char *func_034508(Player *player);
extern int func_0641D0(Player *player);
extern unsigned char func_064898(Actor *actor, char *pose, int kind, Vec3 *spot, char *probe, char *config, int a, int b);
extern Pad *func_081118(int mask);
extern float sqrtf(float value);

static __inline__ float Sqrt(float value)
{
    return sqrtf(value);
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ float Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float length;
    float scale;

    if (square < 2.3841858e-07f) {
        return 0.0f;
    }
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

void func_1726B8(Actor *actor)
{
    State *state = actor->state;
    Player *player = state->player;
    Slot *slot;
    Pair input;
    Pool *pool;

    if (state->turret == 0) {
        state->turret = func_172B08(actor, player);
        if (state->turret == 0) {
            return;
        }
    }
    input = (slot = func_022400(14, player->index), func_034DC8());
    pool = D_002015DC;
    func_033138(player, 0);
    if (state->delay != 0.0f) {
        int weapon = func_034258();

        state->delay -= 1.0f;
        if (state->delay <= 0.0f || ((input.low & 0x20) && weapon != 0x1E && state->delay <= 8.0f)) {
            Vec3 from;
            Vec3 direction;
            float height;
            float length;

            state->delay = 0.0f;
            func_11BA10(&from, &actor->matrix, &D_001F1B18);
            Sub(&direction, &state->spot, &from);
            height = Dot(&direction, &pool->up);
            AddScaled(&direction, &pool->up, -height);
            length = Normalize(&direction);
            if (height >= 0.0f) {
                func_171E58(pool, state->turret, &from, &direction, D_00360C6C);
            } else {
                length /= sqrtf(height * -4.0f / D_00360C68);
                func_171E58(pool, state->turret, &from, &direction, length);
            }
        }
    }
    if (state->cooldown != 0.0f) {
        state->cooldown -= 1.0f;
        if (state->cooldown < 0.0f) {
            state->cooldown = 0.0f;
        }
    }
    if (state->mode == 4 && func_0771B0(actor, 0) != 0) {
        actor->mode = 0;
    }
    if (state->cooldown == 0.0f && func_021A40(player) != 0 && (input.low & 0x20)) {
        char *pose = func_034508(state->player);

        state->valid = func_064898(actor, pose, func_0641D0(player), &state->spot, state->probe, D_00360C58, 0, 0);
        if (state->valid && (actor->mode == 0 || actor->mode == 5)) {
            unsigned int held = func_081118(2)->held;

            if (D_001C4C2C->scheme == 2 ? held & 0x2200 : held & 0x2000) {
                slot->ammo--;
                state->cooldown = 180.0f;
                state->delay = 26.0f;
                actor->mode = 5;
                state->valid = 0;
            }
        }
    }
}
