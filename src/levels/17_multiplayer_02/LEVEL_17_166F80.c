/* RAC5 role
 * Symbol: func_166F80
 * Name: ShockRocket_Update
 * Kind: descriptive
 * Subsystem: Weapons / Shock rocket
 * Confidence: high
 * Behavior: Updates the shock rocket launcher of the current player for one
 *   frame. It places the muzzle, counts the reload delay down, looks for up to
 *   four targets within 48 units ahead, marks each on the screen and turns the
 *   player's heading to the first. A target can be locked while the lock
 *   buttons are held. While fire is held the upgraded launcher charges up to
 *   four shots, and on release, or at once without the upgrade, the rockets
 *   are launched along the chosen directions.
 * Evidence: The class callback table names this function
 *   ShockRocket::update, and the level 1 body at 0x1AAE98 is the same code
 *   with other constants. func_021FE0 reads the weapon upgrade, func_047478
 *   fills the target list, func_069A70 and func_069CE0 set and place the
 *   target markers, and func_1677B8 receives the directions and targets. The
 *   purpose of the value func_0A4590 receives (6) is taken to be a sound.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x166F80; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x166F80 */
typedef unsigned char u8;

typedef struct {
    float x, y, z;
} Vec3;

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
    int low;
    int high;
} StatusBits;

typedef struct {
    char pad00[0x14];
    unsigned int buttons;
} Input;

typedef struct {
    char pad000[0x30];
    Vec3 position;
    char pad03C[0x84];
    Input input;
    char pad0D8[0x1C];
    int index;
    int slot;
    char pad0FC[4];
    short action;
    char pad102[0x1B2];
    Vec3 heading;
    char pad2C0[0x6A0];
    unsigned long flags;
    char pad968[0x80];
    u8 held;
    char pad9E9[3];
    Vec3 hand;
    Vec3 velocity;
} Player;

typedef struct {
    char pad00[0x3F];
    u8 group;
} Model;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    Model *model;
    char pad44[0x20];
    unsigned int flags;
} Target;

typedef struct {
    char data[0x28];
} Marker;

typedef struct {
    Player *player;
    Vec3 muzzle;
    float delay;
    int animation;
    float charge;
    Target *marked;
    Marker markers[4];
    u8 locked;
} RocketState;

typedef struct {
    Matrix matrix;
    char pad40[5];
    u8 mode;
    char pad46[0x12];
    RocketState *state;
} Moby;

typedef struct {
    char pad00[0x24];
    int mode;
} Settings;

extern Settings *D_001950B4;
extern Player *D_00195714;

extern Vec3 D_001C9330;
extern Vec3 D_001C9340[];
extern u8 D_001C9370[][4];
extern char D_001C9380[];
extern char D_001C93A8[];

extern float sqrtf(float x);
extern float func_000FD0(void);
extern void func_0032E0(int a, float x, float y, int b);
extern void func_003310(int a, float x, float y, int b);
extern void func_003610(Vec3 *position, int a, float x, float y);
extern int func_020FC0(Player *player);
extern void *func_021A48(int weapon, int slot);
extern int func_021FE0(int weapon, int upgrade, int slot);
extern Matrix *func_036DA0(Player *player);
extern StatusBits func_037550(Player *player);
extern void func_037618(Player *player);
extern unsigned int func_047478(Player *player, unsigned int limit, Target **targets, Vec4 *direction, Matrix *matrix,
                                Vec3 *muzzle, int alive, char *config, float range);
extern int func_05D070(Player *player);
extern void func_05D0B8(Player *player);
extern void func_05D340(Player *player, char *first, Vec3 *second, int mode, float x, float y, float z);
extern void func_069A70(Marker *marker, int enabled, Target *target, int mode);
extern void func_069CE0(Marker *marker, Vec4 *position, int a, int b);
extern int func_070188(Moby *moby, int track);
extern void func_0703D8(Moby *moby, unsigned int animation, int a, int b, float blend, float rate);
extern void func_073A28(Target *target, Vec4 *out, int follow, int drift);
extern int func_0A4590(int index);
extern void func_1039C8(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_103B00(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_1677B8(Moby *moby, Vec3 *muzzle, Vec3 *directions, Target **targets, unsigned int count);
extern unsigned int func_18A360(float value);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}


static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Add(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void CountDown(float *timer)
{
    *timer -= 1.0f;
    if (*timer < 0.0f)
        *timer = 0.0f;
}

static __inline__ const int *Clamp(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ const float *Smaller(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void KeepBelow(float *value, float *high, float limit)
{
    *high = limit;
    *value = *Smaller(value, high);
}

static __inline__ int UsesScheme(int scheme)
{
    return D_001950B4->mode == scheme;
}

static __inline__ int LockHeld(const Input *input)
{
    if (UsesScheme(2)) {
        if (input->buttons & 0x40000)
            return 1;
        return 0;
    }
    if (input->buttons & 0xC00)
        return 1;
    return 0;
}

/* Buttons that count as fire: control scheme 2 adds a second one. */
#define FIRE_HELD(input) (D_001950B4->mode == 2 ? (input)->buttons & 0x2200 : (input)->buttons & 0x2000)

void func_166F80(Moby *moby)
{
    RocketState *state;
    Player *player;
    int charged;
    unsigned int count;

    func_05D340(D_00195714, D_001C93A8, &D_001C9330, 1, 0.6f, 0.4f, 20.0f);
    state = moby->state;
    player = state->player;
    func_021A48(8, player->slot);
    {
        {
            if (player->held) {
                Vec3 offset;

                Copy(&state->muzzle, &player->hand);
                Scale(&offset, &player->velocity, 0.02f);
                Add(&state->muzzle, &offset);
            } else {
                func_103B00(&state->muzzle, &moby->matrix, &D_001C9330);
            }
        }
    }
    CountDown(&state->delay);
    if (state->animation == 3 && func_070188(moby, 0)) {
        moby->mode = 0;
        state->animation = 0;
        func_0703D8(moby, 0, 0, 1, 0.1f, 0.0f);
    }
    count = 1;
    charged = func_021FE0(8, 0x14, player->slot);
    if (charged) {
        int value;
        int low;
        int high;

        low = 1;
        high = 4;
        value = (int)state->charge + 1;
        count = *Clamp(&value, &low, &high);
    }
    {
        {
            Input *input;
            Matrix *matrix;
            StatusBits status;
            Vec4 direction;
            int alive;
            Target *targets[4];
            unsigned int found;
            unsigned int i;
            int lock;

            status = (i = 0, func_037550(player));
            matrix = func_036DA0(player);
            direction = matrix->forward;
            alive = func_05D070(player);
            found = func_047478(player, count, targets, &direction, func_036DA0(player), &state->muzzle, alive,
                                D_001C9380, 48.0f);

            for (; i < found; i++) {
                {
                    {
                        Vec4 spot;

                        func_037618(player);
                        func_073A28(targets[i], &spot, 1, 0);
                        func_069A70(&state->markers[i], 1, targets[i], 1);
                        func_069CE0(&state->markers[i], &spot, player->index - 1, 0);
                    }
                }
                if (i == 0) {
                    {
                        Vec4 spot;

                        func_05D0B8(player);
                        player->flags |= 0x2000000000000;
                        func_073A28(targets[0], &spot, 0, 0);
                        Subtract(&player->heading, (Vec3 *)&spot, &player->position);
                        player->heading.y = 0.0f;
                        Normalize(&player->heading);
                    }
                }
            }

            input = &player->input;
            lock = LockHeld(input);
            if (func_021FE0(8, 0x15, player->slot) && lock && player->action != 0x1F) {
                if (state->locked) {
                    if ((state->marked->flags & 0x40F) != 1) {
                        if (targets[0] != 0 && targets[0]->model->group == 1) {
                            state->marked = targets[0];
                            state->locked = 1;
                        } else {
                            state->marked = 0;
                            state->locked = 0;
                        }
                    }
                } else if (targets[0] != 0 && targets[0]->model->group == 1) {
                    state->marked = targets[0];
                    state->locked = 1;
                }
            } else {
                state->marked = 0;
                state->locked = 0;
            }
            if (state->locked && state->marked) {
                func_037618(player);
                func_0032E0(100, 5.0f, 1.0f, 2);
                func_003310(100, 1.14f, 1.0f, 2);
                func_003610(&state->marked->position, 0, 1.0f, -func_000FD0());
            }

            if (state->delay == 0.0f && func_020FC0(player) && (status.low & 0x20) && (moby->mode == 0 || moby->mode == 8)) {
                int fire = 0;

                if (charged) {
                    if (FIRE_HELD(input)) {
                        float charge = state->charge;
                        unsigned int step = func_18A360(charge);
                        float highest;
                        float limit = 4.0f;
                        state->charge = charge + 0.033333335f;
                        KeepBelow(&state->charge, &highest, limit);
                        if (step < func_18A360(state->charge))
                            func_0A4590(6);
                    } else if (state->charge != 0.0f) {
                        fire = 1;
                    }
                } else if (FIRE_HELD(input)) {
                    fire = 1;
                }
                if (fire) {
                    Vec3 directions[4];
                    unsigned int target = 0;
                    unsigned int shot;

                    for (shot = 0; shot < count; shot++) {
                        if (alive && count == 1)
                            Copy(&directions[shot], (Vec3 *)&direction);
                        else if (shot == 0 && targets[target] != 0)
                            Copy(&directions[shot], (Vec3 *)&direction);
                        else
                            func_1039C8(&directions[shot], matrix, &D_001C9340[D_001C9370[count - 1][shot]]);
                        target++;
                        if (target >= 4 || targets[target] == 0)
                            target = 0;
                    }
                    func_1677B8(moby, &state->muzzle, directions, targets, count);
                }
            }
        }
    }
}
