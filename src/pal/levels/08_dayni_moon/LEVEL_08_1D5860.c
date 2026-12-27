/* RAC5 role
 * Symbol: func_1D5860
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
 * Evidence: The class callback table names it Ryno::update. func_0513E8
 *   fills the target list with the limit from D_00273C00, func_07FBB8 and
 *   func_07FE28 set the markers, func_1D5FE0 launches a shot from the barrel
 *   position in D_00273B38 and func_1D6460 spends the ammunition. The meaning
 *   of the status bit tested before firing is only known as the permission to
 *   fire.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1D6D68
 */

/* LEVEL_08.REL:0x1D6D68 */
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

extern Game *D_0023CB2C;
extern unsigned char D_0023D4F0;
extern Sound *D_00252374;
extern Vec4 D_00261AF8;
extern int D_00264470;
extern Vec3 D_00273B38[][7];
extern unsigned int D_00273BE0[];
extern Vec3 D_00273BF0;
extern const unsigned int D_00273C00[];
extern char D_00273C20[];
extern Mixer D_002801B0;

extern float sqrtf(float x);
extern int func_0243E0(Player *player);
extern int func_024EA8(int weapon, int slot);
extern int func_025720(int weapon, int slot);
extern Matrix *func_040568(Player *player);
extern StatusBits func_040DE0(Player *player);
extern unsigned int func_0513E8(Player *player, unsigned int limit, Target **targets, Vec4 *direction, Matrix *matrix, Vec3 *muzzle, int alive, char *config, float range);
extern int func_0703C8(Player *player);
extern void func_0703F0(Player *player);
extern void func_07FBB8(Marker *marker, int enabled, Target *target, int mode);
extern void func_07FE28(Marker *marker, Vec4 *position, int a, int b);
extern int func_084A40(Moby *moby, int a);
extern void func_084C98(Moby *moby, int a, int b, int c, float d, float e);
extern void func_088720(Target *target, Vec4 *out, int follow, int drift);
extern void func_088940(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_0EFC18(int blend, Vec4 *position, Vec4 *velocity, float size, float growth, float life, float fade,
                        float roll, float spin, unsigned int color, float alpha, int layer, int kind, float drag,
                        int a, int b, int c, unsigned int tint);
extern void func_0FB378(unsigned int index, Vec3 *position);
extern void func_137108(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_1D5FE0(Moby *moby, Vec3 *position, Vec3 *direction, Target *target);
extern void func_1D62A0(Moby *moby);
extern void func_1D6460(Moby *moby);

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
    func_0EFC18(0, position, &D_00261AF8, size, 0.0f, 4.0f, 1.0f, roll, 0.0f, color, 1.0f, 1, kind, 0.0f, 1, 0, 0, 0xFFFFFFFF);
}

void func_1D5860(Moby *moby)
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

    func_024EA8(0xF, player->slot);
    status = (alive = func_0703C8(player), func_040DE0(player));
    matrix = func_040568(player);
    level = func_025720(0xF, player->slot);
    pattern = level;
    func_137108(&muzzle, &moby->matrix, &D_00273BF0);
    CountDown(&moby->timer);
    if (D_00252374 && moby->timer <= 16.667f && data->reloading) {
        func_088940(moby, D_00252374, 0, 0, 0, 0, 0, 1, D_00252374->values[0], D_00252374->values[1],
                    D_00252374->values[2], D_00252374->values[3]);
        data->reloading = 0;
    }
    if (data->animation == 3 && func_084A40(moby, 0)) {
        moby->mode = 0;
        data->animation = 0;
        func_084C98(moby, 0, 0, 1, 0.1f, 0.0f);
    }
    direction = matrix->forward;
    found = func_0513E8(player, D_00273C00[level], targets, &direction, matrix, &muzzle, alive, D_00273C20, 20.0f);
    for (i = 0; i < found; i++) {
        Vec4 spot;

        if ((D_0023D4F0 ^ 1) != 0) {
            func_088720(targets[i], &spot, 1, 0);
            func_07FBB8(&data->markers[i], 1, targets[i], 1);
            func_07FE28(&data->markers[i], &spot, 2, 0);
        }
        if (i == 0) {
            func_0703F0(player);
            player->flags |= 0x2000000000000UL;
            func_088720(targets[0], &spot, 0, 0);
            Subtract(&player->heading, (Vec3 *)&spot, &player->position);
            player->heading.y = 0.0f;
            Normalize(&player->heading);
        }
    }
    if (moby->timer == 0.0f && func_0243E0(player) && status.can_fire == 1) {
        Input *input = &player->input;

        if (D_0023CB2C->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            Vec3 heading;
            Vec4 position;
            unsigned int shot;

            if (D_00264470 == 9) {
                if (D_002801B0.volume > 0 && D_002801B0.volume < 0x40)
                    D_002801B0.volume = 0x80;
            }
            for (shot = 0; shot < D_00273C00[level]; shot++) {
                func_137108((Vec3 *)&position, &moby->matrix, &D_00273B38[pattern][shot]);
                if (shot < found) {
                    Vec4 spot;

                    func_088720(targets[shot], &spot, 0, 0);
                    Subtract((Vec3 *)&spot, (Vec3 *)&spot, (Vec3 *)&position);
                    NormalizeOr(&heading, (Vec3 *)&spot, (Vec3 *)&direction);
                    func_1D5FE0(moby, (Vec3 *)&position, &heading, targets[shot]);
                } else {
                    Copy(&heading, (Vec3 *)&direction);
                    func_1D5FE0(moby, (Vec3 *)&position, &heading, 0);
                }
            }
            func_0FB378(0x1F, &muzzle);
            CopyPoint(&position, &muzzle);
            Flash(&position, 7.5f, (0.5f * STEP), D_00273BE0[0], 0x34);
            Flash(&position, 6.0f, -(0.5f * STEP), D_00273BE0[1], 0x25);
            Flash(&position, 5.0f, (0.20000002f * STEP), D_00273BE0[2], 0x34);
            if (level)
                func_1D62A0(moby);
            func_1D6460(moby);
        }
    }
}
