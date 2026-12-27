/* RAC5 role
 * Symbol: func_1B62B0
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
 * Evidence: The class callback table names it Ryno::update. func_04A540
 *   fills the target list with the limit from D_00241910, func_078120 and
 *   func_078390 set the markers, func_1B6A30 launches a shot from the barrel
 *   position in D_00241848 and func_1B6EB0 spends the ammunition. The meaning
 *   of the status bit tested before firing is only known as the permission to
 *   fire.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1B7810
 */

/* LEVEL_03.REL:0x1B7810 */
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

extern Game *D_0020C62C;
extern unsigned char D_0020CCB0;
extern Sound *D_00221BAC;
extern Vec4 D_00230D78;
extern int D_002336F0;
extern Vec3 D_00241848[][7];
extern unsigned int D_002418F0[];
extern Vec3 D_00241900;
extern const unsigned int D_00241910[];
extern char D_00241930[];
extern Mixer D_0024BDB0;

extern float sqrtf(float x);
extern int func_023A30(Player *player);
extern int func_0244F8(int weapon, int slot);
extern int func_024D70(int weapon, int slot);
extern Matrix *func_039650(Player *player);
extern StatusBits func_039EC8(Player *player);
extern unsigned int func_04A540(Player *player, unsigned int limit, Target **targets, Vec4 *direction, Matrix *matrix, Vec3 *muzzle, int alive, char *config, float range);
extern int func_069508(Player *player);
extern void func_069530(Player *player);
extern void func_078120(Marker *marker, int enabled, Target *target, int mode);
extern void func_078390(Marker *marker, Vec4 *position, int a, int b);
extern int func_07C8B0(Moby *moby, int a);
extern void func_07CB08(Moby *moby, int a, int b, int c, float d, float e);
extern void func_080590(Target *target, Vec4 *out, int follow, int drift);
extern void func_0807B0(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_0E4A30(int blend, Vec4 *position, Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);
extern void func_0EE1C8(unsigned int index, Vec3 *position);
extern void func_124060(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_1B6A30(Moby *moby, Vec3 *position, Vec3 *direction, Target *target);
extern void func_1B6CF0(Moby *moby);
extern void func_1B6EB0(Moby *moby);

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
    func_0E4A30(0, position, &D_00230D78, size, 0.0f, 4.0f, 1.0f, roll, 0.0f, color, 1.0f, 1, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_1B62B0(Moby *moby)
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

    func_0244F8(0xF, player->slot);
    status = (alive = func_069508(player), func_039EC8(player));
    matrix = func_039650(player);
    level = func_024D70(0xF, player->slot);
    pattern = level;
    func_124060(&muzzle, &moby->matrix, &D_00241900);
    CountDown(&moby->timer);
    if (D_00221BAC && moby->timer <= 16.667f && data->reloading) {
        func_0807B0(moby, D_00221BAC, 0, 0, 0, 0, 0, 1, D_00221BAC->values[0], D_00221BAC->values[1],
                    D_00221BAC->values[2], D_00221BAC->values[3]);
        data->reloading = 0;
    }
    if (data->animation == 3 && func_07C8B0(moby, 0)) {
        moby->mode = 0;
        data->animation = 0;
        func_07CB08(moby, 0, 0, 1, 0.1f, 0.0f);
    }
    direction = matrix->forward;
    found = func_04A540(player, D_00241910[level], targets, &direction, matrix, &muzzle, alive, D_00241930, 20.0f);
    for (i = 0; i < found; i++) {
        Vec4 spot;

        if ((D_0020CCB0 ^ 1) != 0) {
            func_080590(targets[i], &spot, 1, 0);
            func_078120(&data->markers[i], 1, targets[i], 1);
            func_078390(&data->markers[i], &spot, 2, 0);
        }
        if (i == 0) {
            func_069530(player);
            player->flags |= 0x2000000000000UL;
            func_080590(targets[0], &spot, 0, 0);
            Subtract(&player->heading, (Vec3 *)&spot, &player->position);
            player->heading.y = 0.0f;
            Normalize(&player->heading);
        }
    }
    if (moby->timer == 0.0f && func_023A30(player) && status.can_fire == 1) {
        Input *input = &player->input;

        if (D_0020C62C->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            Vec3 heading;
            Vec4 position;
            unsigned int shot;

            if (D_002336F0 == 9) {
                if (D_0024BDB0.volume > 0 && D_0024BDB0.volume < 0x40)
                    D_0024BDB0.volume = 0x80;
            }
            for (shot = 0; shot < D_00241910[level]; shot++) {
                func_124060((Vec3 *)&position, &moby->matrix, &D_00241848[pattern][shot]);
                if (shot < found) {
                    Vec4 spot;

                    func_080590(targets[shot], &spot, 0, 0);
                    Subtract((Vec3 *)&spot, (Vec3 *)&spot, (Vec3 *)&position);
                    NormalizeOr(&heading, (Vec3 *)&spot, (Vec3 *)&direction);
                    func_1B6A30(moby, (Vec3 *)&position, &heading, targets[shot]);
                } else {
                    Copy(&heading, (Vec3 *)&direction);
                    func_1B6A30(moby, (Vec3 *)&position, &heading, 0);
                }
            }
            func_0EE1C8(0x1F, &muzzle);
            CopyPoint(&position, &muzzle);
            Flash(&position, 7.5f, (0.5f * STEP), D_002418F0[0], 0x34);
            Flash(&position, 6.0f, -(0.5f * STEP), D_002418F0[1], 0x25);
            Flash(&position, 5.0f, (0.20000002f * STEP), D_002418F0[2], 0x34);
            if (level)
                func_1B6CF0(moby);
            func_1B6EB0(moby);
        }
    }
}
