/* RAC5 role
 * Symbol: func_1C29E8
 * Name: Ryno::update
 * Kind: descriptive
 * Subsystem: Weapons / RYNO
 * Confidence: high
 * Behavior: Per-frame update of the RYNO. It counts the reload timer down
 *   and plays the reload sound, picks up to one target per barrel in front of
 *   the player, puts a marker on each and turns the player to the first. When
 *   the fire button is held and the timer is zero it fires one shot per
 *   barrel, at its target or straight ahead, shows the muzzle flash and spends
 *   ammunition.
 * Evidence: The class callback table names it Ryno::update. func_051208
 *   fills the target list with the limit from D_0023EB38, func_07EC18 and
 *   func_07EE88 set the markers, func_1C3168 launches a shot from the barrel
 *   position in D_0023EA70 and func_1C35E8 spends the ammunition. The meaning
 *   of the status bit tested before firing is only known as the permission to
 *   fire.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x1C3ED8
 */

/* LEVEL_02.REL:0x1C3ED8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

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
    unsigned int pad_00 : 5;
    unsigned int can_fire : 1;
    unsigned int pad_01 : 26;
    int high;
} StatusBits;

typedef struct {
    char pad_00[0x14];
    unsigned int buttons;
} Input;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x84];
    Input input;
    char pad_D8[0x20];
    int slot;
    char pad_FC[0x1B8];
    Vec3 heading;
    char pad_2C0[0x6A0];
    unsigned long flags;
} Player;

typedef struct Target Target;

typedef struct {
    char pad_00[0x28];
} Marker;

typedef struct {
    Player *player;
    int animation;
    Marker markers[7];
    unsigned char reloading;
} RynoData;

typedef struct {
    Matrix matrix;
    char pad_40[5];
    unsigned char mode;
    char pad_46[0x12];
    RynoData *data;
    char pad_5C[0x14];
    float timer;
} Moby;

typedef struct {
    char pad_00[0x14];
    float values[4];
} Sound;

typedef struct {
    char pad_00[0x24];
    int mode;
} Game;

typedef struct {
    char pad_00[0xD];
    unsigned char volume;
} Mixer;

extern Game *D_00208C2C;
extern unsigned char D_002095F0;
extern Sound *D_0021DC64;
extern Vec4 D_0022CDF8;
extern int D_0022F770;
extern Vec3 D_0023EA70[][7];
extern unsigned int D_0023EB18[];
extern Vec3 D_0023EB28;
extern const unsigned int D_0023EB38[];
extern char D_0023EB58[];
extern Mixer D_00248430;

extern float sqrtf(float x);
extern int func_024628(Player *player);
extern int func_024F88(int weapon, int slot);
extern int func_025800(int weapon, int slot);
extern Matrix *func_040308(Player *player);
extern StatusBits func_040B40(Player *player);
extern unsigned int func_051208(Player *player, unsigned int limit, Target **targets, Vec4 *direction, Matrix *matrix, Vec3 *muzzle, int alive, char *config, float range);
extern int func_06FC18(Player *player);
extern void func_06FC40(Player *player);
extern void func_07EC18(Marker *marker, int enabled, Target *target, int mode);
extern void func_07EE88(Marker *marker, Vec4 *position, int a, int b);
extern int func_0833A0(Moby *moby, int a);
extern void func_0835F8(Moby *moby, int a, int b, int c, float d, float e);
extern void func_087080(Target *target, Vec4 *out, int follow, int drift);
extern void func_0872A0(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_0EB5D8(int blend, Vec4 *position, Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);
extern void func_0F5AE0(unsigned int index, Vec3 *position);
extern void func_12C1D8(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_1C3168(Moby *moby, Vec3 *position, Vec3 *direction, Target *target);
extern void func_1C3428(Moby *moby);
extern void func_1C35E8(Moby *moby);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void CopyPoint(Vec4 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = 1.0f;
}

static inline void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static inline float LengthSquared(Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = LengthSquared(v);
    float scale;

    if (square < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline void NormalizeOr(Vec3 *out, Vec3 *v, Vec3 *other)
{
    float square = LengthSquared(v);

    if (square < 2.384185791015625e-07f)
        Copy(out, other);
    else
        Scale(out, v, 1.0f / Sqrt(square));
}

static inline void CountDown(float *timer)
{
    *timer -= 1.0f;
    if (*timer < 0.0f)
        *timer = 0.0f;
}

static inline void Flash(Vec4 *position, float size, float roll, unsigned int color, int kind)
{
    func_0EB5D8(0, position, &D_0022CDF8, size, 0.0f, 4.0f, 1.0f, roll, 0.0f, color, 1.0f, 1, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_1C29E8(Moby *moby)
{
    RynoData *data = moby->data;
    Player *player = data->player;
    StatusBits status;
    Vec3 muzzle;
    Vec4 direction;
    Target *targets[8];
    Matrix *matrix;
    unsigned int pattern;
    int level;
    int alive;
    unsigned int found;
    unsigned int i;

    func_024F88(0xF, player->slot);
    status = (alive = func_06FC18(player), func_040B40(player));
    matrix = func_040308(player);
    level = func_025800(0xF, player->slot);
    pattern = level;
    func_12C1D8(&muzzle, &moby->matrix, &D_0023EB28);
    CountDown(&moby->timer);
    if (D_0021DC64 && moby->timer <= 16.667f && data->reloading) {
        func_0872A0(moby, D_0021DC64, 0, 0, 0, 0, 0, 1, D_0021DC64->values[0], D_0021DC64->values[1],
                    D_0021DC64->values[2], D_0021DC64->values[3]);
        data->reloading = 0;
    }
    if (data->animation == 3 && func_0833A0(moby, 0)) {
        moby->mode = 0;
        data->animation = 0;
        func_0835F8(moby, 0, 0, 1, 0.1f, 0.0f);
    }
    direction = matrix->forward;
    found = func_051208(player, D_0023EB38[level], targets, &direction, matrix, &muzzle, alive, D_0023EB58, 20.0f);
    for (i = 0; i < found; i++) {
        Vec4 spot;

        if ((D_002095F0 ^ 1) != 0) {
            func_087080(targets[i], &spot, 1, 0);
            func_07EC18(&data->markers[i], 1, targets[i], 1);
            func_07EE88(&data->markers[i], &spot, 2, 0);
        }
        if (i == 0) {
            func_06FC40(player);
            player->flags |= 0x2000000000000UL;
            func_087080(targets[0], &spot, 0, 0);
            Subtract(&player->heading, (Vec3 *)&spot, &player->position);
            player->heading.y = 0.0f;
            Normalize(&player->heading);
        }
    }
    if (moby->timer == 0.0f && func_024628(player) && status.can_fire == 1) {
        Input *input = &player->input;

        if (D_00208C2C->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            Vec3 heading;
            Vec4 position;
            unsigned int shot;

            if (D_0022F770 == 9) {
                if (D_00248430.volume > 0 && D_00248430.volume < 0x40)
                    D_00248430.volume = 0x80;
            }
            for (shot = 0; shot < D_0023EB38[level]; shot++) {
                func_12C1D8((Vec3 *)&position, &moby->matrix, &D_0023EA70[pattern][shot]);
                if (shot < found) {
                    Vec4 spot;

                    func_087080(targets[shot], &spot, 0, 0);
                    Subtract((Vec3 *)&spot, (Vec3 *)&spot, (Vec3 *)&position);
                    NormalizeOr(&heading, (Vec3 *)&spot, (Vec3 *)&direction);
                    func_1C3168(moby, (Vec3 *)&position, &heading, targets[shot]);
                } else {
                    Copy(&heading, (Vec3 *)&direction);
                    func_1C3168(moby, (Vec3 *)&position, &heading, 0);
                }
            }
            func_0F5AE0(0x1F, &muzzle);
            CopyPoint(&position, &muzzle);
            Flash(&position, 7.5f, (0.5f * STEP), D_0023EB18[0], 0x34);
            Flash(&position, 6.0f, -(0.5f * STEP), D_0023EB18[1], 0x25);
            Flash(&position, 5.0f, (0.20000002f * STEP), D_0023EB18[2], 0x34);
            if (level)
                func_1C3428(moby);
            func_1C35E8(moby);
        }
    }
}
