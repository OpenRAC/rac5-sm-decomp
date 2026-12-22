/* RAC5 role
 * Symbol: func_196C68
 * Name: UpdateSuckCannon
 * Kind: descriptive
 * Subsystem: Moby classes / SuckCannon
 * Confidence: high
 * Behavior: Per-frame update of the suction weapon. It computes the muzzle
 *   point and an aim direction. While the weapon is loaded it looks for a
 *   target in range, marks it on screen and turns the player's flat heading to
 *   it. It counts three timers down to zero and plays animation 2 while the
 *   suction runs and 0 otherwise. When the weapon is selected and the fire
 *   button is held, an empty weapon starts the suction with its trail and
 *   sound, and a loaded one shoots at the target. Releasing the button or
 *   losing the selection stops the sound and the suction, and a weapon that
 *   holds something becomes loaded.
 * Evidence: The function is the update slot of the SuckCannon class.
 *   func_0226C8 is asked for slot 0x0C, func_077BB0, func_06F608 and
 *   func_06F878 place and draw a target marker, func_077DD0 and func_077F38
 *   start and stop a sound, func_1A92F0 fills a trail and func_197210 uses up
 *   one unit of the slot. The button masks 0x2200 and 0x2000 depend on a mode
 *   in the record D_001C73AC whose meaning is not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x196C68; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x196C68 */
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
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x84];
    Input input;
    char padD8[0x20];
    int slot;
    char padFC[0x1B8];
    Vec3 heading;
    char pad2C0[0x6A0];
    unsigned long flags;
} Player;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Target;

typedef struct {
    char pad00[0x3C];
    int level;
    int ammo;
} WeaponSlot;

typedef struct {
    Player *player;
    int animation;
    char pad08[4];
    Target *target;
    float delay;
    float delay14;
    float delay18;
    int loaded;
    char marker[0x28];
    char trail[0x2E8];
    void *sound;
    unsigned char firing;
} WeaponData;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    WeaponData *data;
} Moby;

typedef struct {
    char pad00[0x14];
    float values[4];
} Sound;

typedef struct {
    char pad00[0x24];
    int mode;
} Game;

typedef struct {
    char pad00[0x0D];
    unsigned char volume;
} Mixer;

extern Game *D_001C73AC;
extern unsigned char D_001C7A30;
extern Vec3 D_001DC200;
extern Sound *D_001DC218;
extern int D_001ED970;
extern char D_001F69A0[];
extern char D_001F69C8[];
extern float D_001F69F0[];
extern Mixer D_001FE3B0;

extern float sqrtf(float x);
extern WeaponSlot *func_0226C8(int weapon, int slot);
extern Matrix *func_034940(Player *player);
extern StatusBits func_035178(Player *player);
extern void func_0352A0(Player *player);
extern Target *func_045FE0(Player *player, Vec4 *direction, Matrix *matrix, Vec3 *muzzle, int alive, char *config, float range);
extern int func_064338(Player *player);
extern void func_064360(Player *player);
extern void func_06F608(char *marker, int enabled, Target *target, int mode);
extern void func_06F878(char *marker, Vec4 *position, int a, int b);
extern void func_073F58(Moby *moby, float blend, unsigned int animation);
extern void func_077BB0(Target *target, Vec4 *out, int follow, int drift);
extern void func_077DD0(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_077F38(void *sound);
extern void func_116B28(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_197210(Moby *moby, Target *target);
extern void func_1A92F0(Moby *moby, char *trail);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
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

static __inline__ void SetAnimation(Moby *moby, WeaponData *data, int animation)
{
    if (data->animation != animation) {
        data->animation = animation;
        func_073F58(moby, 0.0f, animation);
    }
}

static __inline__ void PlaySound(Moby *moby, Sound *sound, WeaponData *data)
{
    if (sound)
        func_077DD0(moby, sound, &data->sound, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

void func_196C68(Moby *moby)
{
    WeaponData *data = moby->data;
    Player *player = data->player;
    WeaponSlot *slot;
    Vec3 muzzle;
    Vec4 direction;
    int alive;

    func_116B28(&muzzle, &moby->matrix, &D_001DC200);
    slot = func_0226C8(0xC, player->slot);
    alive = func_064338(player);
    direction = func_034940(player)->forward;
    if (data->firing) {
        if (data->target) {
            Subtract((Vec3 *)&direction, &data->target->position, &muzzle);
            Normalize((Vec3 *)&direction);
        }
    } else if (data->loaded == 1) {
        if (D_001ED970 == 0x13)
            data->target = func_045FE0(player, &direction, func_034940(player), &muzzle, alive, D_001F69C8, D_001F69F0[slot->level]);
        else
            data->target = func_045FE0(player, &direction, func_034940(player), &muzzle, alive, D_001F69A0, D_001F69F0[slot->level]);
    } else {
        data->target = 0;
    }

    if (data->target) {
        if ((D_001C7A30 ^ 1) != 0) {
            func_0352A0(player);
            {
                Vec4 spot;

                func_077BB0(data->target, &spot, 1, 0);
                func_06F608(data->marker, 1, data->target, 1);
                func_06F878(data->marker, &spot, 0, 0);
            }
        }
        func_064360(player);
        player->flags |= 0x2000000000000UL;
        Subtract(&player->heading, &data->target->position, &player->position);
        player->heading.y = 0.0f;
        Normalize(&player->heading);
    }

    CountDown(&data->delay);
    CountDown(&data->delay18);
    CountDown(&data->delay14);
    if (moby->state != 1)
        SetAnimation(moby, data, 0);
    else
        SetAnimation(moby, data, 2);

    if ((func_035178(player).low & 0x20) && data->delay == 0.0f) {
        Input *input = &player->input;

        if (D_001C73AC->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            if (D_001ED970 == 9) {
                if (D_001FE3B0.volume > 0 && D_001FE3B0.volume < 0x40)
                    D_001FE3B0.volume = 0x80;
            }
            if (data->loaded == 0) {
                if (moby->state != 1) {
                    func_1A92F0(moby, data->trail);
                    moby->state = 1;
                    PlaySound(moby, D_001DC218, data);
                }
            } else if (data->loaded == 1) {
                if (slot->ammo)
                    func_197210(moby, data->target);
            }
        } else {
            if (data->sound)
                func_077F38(data->sound);
            moby->state = 0;
            if (slot->ammo)
                data->loaded = 1;
        }
    } else {
        moby->state = 0;
        if (data->sound)
            func_077F38(data->sound);
    }
}
