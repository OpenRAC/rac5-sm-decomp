/* RAC5 role
 * Symbol: func_1B8240
 * Name: ShockRocket::update
 * Kind: recovered
 * Subsystem: Moby / Shock Rocket
 * Confidence: high
 * Behavior: Updates the shock rocket launcher in the player's hand. It loads
 *   the reticle settings, moves the muzzle with the hand, counts the delay
 *   down and ends the recoil animation. It finds up to one to four targets,
 *   more with the charge upgrade, shows a marker on each and turns the player
 *   to the first. With the lock upgrade and the lock button held it keeps one
 *   marked target in the camera. When the delay is over it charges while fire
 *   is held, or fires on release, and shoots one rocket per target along the
 *   aim direction or a fixed spread.
 * Evidence: config/levels/class_callbacks.tsv gives ShockRocket update at
 *   LEVEL_01 0x1AAE98; func_1B8A88 is the sibling that spawns one shot per
 *   direction, and func_024600, func_04A988, func_0789D0 and func_078C40 are
 *   used in the same way by the weapon updates LEVEL_01_1B3770 and
 *   LEVEL_01_193E80. The names of the charge, delay and lock fields are
 *   inferred from their use.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1B8240; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1B8240 */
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
    char pad0D8[0x20];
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

extern Settings *D_001FCFAC;
extern Player *D_001FD5E4;
extern u8 D_001FD630;
extern Vec3 D_00230CE8;
extern Vec3 D_00230CF8[];
extern u8 D_00230D28[][4];
extern char D_00230D38[];
extern char D_00230D60[];

extern float sqrtf(float x);
extern float func_001168(void);
extern void func_003498(int a, float x, float y, int b);
extern void func_0034C8(int a, float x, float y, int b);
extern void func_0037D8(Vec3 *position, int a, float x, float y);
extern int func_0234C8(Player *player);
extern void *func_023F90(int weapon, int slot);
extern int func_024600(int weapon, int upgrade, int slot);
extern Matrix *func_039B48(Player *player);
extern StatusBits func_03A3C0(Player *player);
extern void func_03A4E8(Player *player);
extern unsigned int func_04A988(Player *player, unsigned int limit, Target **targets, Vec4 *direction, Matrix *matrix,
                                Vec3 *muzzle, int alive, char *config, float range);
extern int func_0699B0(Player *player);
extern void func_0699D8(Player *player);
extern void func_069BE8(Player *player, char *first, Vec3 *second, int mode, float x, float y, float z);
extern void func_0789D0(Marker *marker, int enabled, Target *target, int mode);
extern void func_078C40(Marker *marker, Vec4 *position, int a, int b);
extern int func_07D0E8(Moby *moby, int track);
extern void func_07D358(Moby *moby, unsigned int animation, int a, int b, float blend, float rate);
extern void func_080DE0(Target *target, Vec4 *out, int follow, int drift);
extern int func_0B71F8(int index);
extern void func_123C30(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_123D68(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_1B8A88(Moby *moby, Vec3 *muzzle, Vec3 *directions, Target **targets, unsigned int count);
extern unsigned int func_1F42D0(float value);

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
    return D_001FCFAC->mode == scheme;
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
#define FIRE_HELD(input) (D_001FCFAC->mode == 2 ? (input)->buttons & 0x2200 : (input)->buttons & 0x2000)

void func_1B8240(Moby *moby)
{
    RocketState *state;
    Player *player;
    int charged;
    unsigned int count;

    func_069BE8(D_001FD5E4, D_00230D60, &D_00230CE8, 1, 0.6f, 0.4f, 20.0f);
    state = moby->state;
    player = state->player;
    func_023F90(8, player->slot);
    {
        {
            if (player->held) {
                Vec3 offset;

                Copy(&state->muzzle, &player->hand);
                Scale(&offset, &player->velocity, 0.02f);
                Add(&state->muzzle, &offset);
            } else {
                func_123D68(&state->muzzle, &moby->matrix, &D_00230CE8);
            }
        }
    }
    CountDown(&state->delay);
    if (state->animation == 3 && func_07D0E8(moby, 0)) {
        moby->mode = 0;
        state->animation = 0;
        func_07D358(moby, 0, 0, 1, 0.1f, 0.0f);
    }
    count = 1;
    charged = func_024600(8, 0x14, player->slot);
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

            status = (i = 0, func_03A3C0(player));
            matrix = func_039B48(player);
            direction = matrix->forward;
            alive = func_0699B0(player);
            found = func_04A988(player, count, targets, &direction, func_039B48(player), &state->muzzle, alive,
                                D_00230D38, 25.0f);

            for (; i < found; i++) {
                if ((D_001FD630 ^ 1) != 0) {
                    {
                        Vec4 spot;

                        func_03A4E8(player);
                        func_080DE0(targets[i], &spot, 1, 0);
                        func_0789D0(&state->markers[i], 1, targets[i], 1);
                        func_078C40(&state->markers[i], &spot, 0, 0);
                    }
                }
                if (i == 0) {
                    {
                        Vec4 spot;

                        func_0699D8(player);
                        player->flags |= 0x2000000000000;
                        func_080DE0(targets[0], &spot, 0, 0);
                        Subtract(&player->heading, (Vec3 *)&spot, &player->position);
                        player->heading.y = 0.0f;
                        Normalize(&player->heading);
                    }
                }
            }

            input = &player->input;
            lock = LockHeld(input);
            if (func_024600(8, 0x15, player->slot) && lock && player->action != 0x1F) {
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
                func_03A4E8(player);
                func_003498(100, 5.0f, 1.0f, 2);
                func_0034C8(100, 1.14f, 1.0f, 2);
                func_0037D8(&state->marked->position, 0, 1.0f, -func_001168());
            }

            if (state->delay == 0.0f && func_0234C8(player) && (status.low & 0x20) && (moby->mode == 0 || moby->mode == 8)) {
                int fire = 0;

                if (charged) {
                    if (FIRE_HELD(input)) {
                        float charge = state->charge;
                        unsigned int step = func_1F42D0(charge);
                        float highest;
                        float limit = 4.0f;
                        state->charge = charge + 0.033333335f;
                        KeepBelow(&state->charge, &highest, limit);
                        if (step < func_1F42D0(state->charge))
                            func_0B71F8(6);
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
                            func_123C30(&directions[shot], matrix, &D_00230CF8[D_00230D28[count - 1][shot]]);
                        target++;
                        if (target >= 4 || targets[target] == 0)
                            target = 0;
                    }
                    func_1B8A88(moby, &state->muzzle, directions, targets, count);
                }
            }
        }
    }
}
