/* RAC5 role
 * Symbol: func_1844A0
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
 * Evidence: The class callback table names it Ryno::update. func_045660
 *   fills the target list with the limit from D_001F56C0, func_06F608 and
 *   func_06F878 set the markers, func_184C20 launches a shot from the barrel
 *   position in D_001F55F8 and func_1850A0 spends the ammunition. The meaning
 *   of the status bit tested before firing is only known as the permission to
 *   fire.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x1858A8
 */

/* LEVEL_23.REL:0x1858A8 */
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

extern Game *D_001C73AC;
extern unsigned char D_001C7A30;
extern Sound *D_001DC024;
extern Vec4 D_001EAFF8;
extern int D_001ED970;
extern Vec3 D_001F55F8[][7];
extern unsigned int D_001F56A0[];
extern Vec3 D_001F56B0;
extern const unsigned int D_001F56C0[];
extern char D_001F56E0[];
extern Mixer D_001FE3B0;

extern float sqrtf(float x);
extern int func_021E70(Player *player);
extern int func_0226C8(int weapon, int slot);
extern int func_022F40(int weapon, int slot);
extern Matrix *func_034940(Player *player);
extern StatusBits func_035178(Player *player);
extern unsigned int func_045660(Player *player, unsigned int limit, Target **targets, Vec4 *direction, Matrix *matrix, Vec3 *muzzle, int alive, char *config, float range);
extern int func_064338(Player *player);
extern void func_064360(Player *player);
extern void func_06F608(Marker *marker, int enabled, Target *target, int mode);
extern void func_06F878(Marker *marker, Vec4 *position, int a, int b);
extern int func_073ED0(Moby *moby, int a);
extern void func_074128(Moby *moby, int a, int b, int c, float d, float e);
extern void func_077BB0(Target *target, Vec4 *out, int follow, int drift);
extern void func_077DD0(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_0D9460(int blend, Vec4 *position, Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);
extern void func_0E2818(unsigned int index, Vec3 *position);
extern void func_116B28(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_184C20(Moby *moby, Vec3 *position, Vec3 *direction, Target *target);
extern void func_184EE0(Moby *moby);
extern void func_1850A0(Moby *moby);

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
    func_0D9460(0, position, &D_001EAFF8, size, 0.0f, 4.0f, 1.0f, roll, 0.0f, color, 1.0f, 1, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_1844A0(Moby *moby)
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

    func_0226C8(0xF, player->slot);
    status = (alive = func_064338(player), func_035178(player));
    matrix = func_034940(player);
    level = func_022F40(0xF, player->slot);
    pattern = level;
    func_116B28(&muzzle, &moby->matrix, &D_001F56B0);
    CountDown(&moby->timer);
    if (D_001DC024 && moby->timer <= 16.667f && data->reloading) {
        func_077DD0(moby, D_001DC024, 0, 0, 0, 0, 0, 1, D_001DC024->values[0], D_001DC024->values[1],
                    D_001DC024->values[2], D_001DC024->values[3]);
        data->reloading = 0;
    }
    if (data->animation == 3 && func_073ED0(moby, 0)) {
        moby->mode = 0;
        data->animation = 0;
        func_074128(moby, 0, 0, 1, 0.1f, 0.0f);
    }
    direction = matrix->forward;
    found = func_045660(player, D_001F56C0[level], targets, &direction, matrix, &muzzle, alive, D_001F56E0, 20.0f);
    for (i = 0; i < found; i++) {
        Vec4 spot;

        if ((D_001C7A30 ^ 1) != 0) {
            func_077BB0(targets[i], &spot, 1, 0);
            func_06F608(&data->markers[i], 1, targets[i], 1);
            func_06F878(&data->markers[i], &spot, 2, 0);
        }
        if (i == 0) {
            func_064360(player);
            player->flags |= 0x2000000000000UL;
            func_077BB0(targets[0], &spot, 0, 0);
            Subtract(&player->heading, (Vec3 *)&spot, &player->position);
            player->heading.y = 0.0f;
            Normalize(&player->heading);
        }
    }
    if (moby->timer == 0.0f && func_021E70(player) && status.can_fire == 1) {
        Input *input = &player->input;

        if (D_001C73AC->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            Vec3 heading;
            Vec4 position;
            unsigned int shot;

            if (D_001ED970 == 9) {
                if (D_001FE3B0.volume > 0 && D_001FE3B0.volume < 0x40)
                    D_001FE3B0.volume = 0x80;
            }
            for (shot = 0; shot < D_001F56C0[level]; shot++) {
                func_116B28((Vec3 *)&position, &moby->matrix, &D_001F55F8[pattern][shot]);
                if (shot < found) {
                    Vec4 spot;

                    func_077BB0(targets[shot], &spot, 0, 0);
                    Subtract((Vec3 *)&spot, (Vec3 *)&spot, (Vec3 *)&position);
                    NormalizeOr(&heading, (Vec3 *)&spot, (Vec3 *)&direction);
                    func_184C20(moby, (Vec3 *)&position, &heading, targets[shot]);
                } else {
                    Copy(&heading, (Vec3 *)&direction);
                    func_184C20(moby, (Vec3 *)&position, &heading, 0);
                }
            }
            func_0E2818(0x1F, &muzzle);
            CopyPoint(&position, &muzzle);
            Flash(&position, 7.5f, (0.5f * STEP), D_001F56A0[0], 0x34);
            Flash(&position, 6.0f, -(0.5f * STEP), D_001F56A0[1], 0x25);
            Flash(&position, 5.0f, (0.20000002f * STEP), D_001F56A0[2], 0x34);
            if (level)
                func_184EE0(moby);
            func_1850A0(moby);
        }
    }
}
