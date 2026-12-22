/* RAC5 role
 * Symbol: func_1C0FF8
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
 *   func_023F90 is asked for slot 0x0C, func_080DE0, func_0789D0 and
 *   func_078C40 place and draw a target marker, func_081000 and func_081168
 *   start and stop a sound, func_1DD568 fills a trail and func_1C15A0 uses up
 *   one unit of the slot. The button masks 0x2200 and 0x2000 depend on a mode
 *   in the record D_001FCFAC whose meaning is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1C0FF8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x1C0FF8 */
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

extern Game *D_001FCFAC;
extern unsigned char D_001FD630;
extern Vec3 D_00211C48;
extern Sound *D_00211C60;
extern int D_00223780;
extern char D_00231B20[];
extern char D_00231B48[];
extern float D_00231B70[];
extern Mixer D_0023A330;

extern float sqrtf(float x);
extern WeaponSlot *func_023F90(int weapon, int slot);
extern Matrix *func_039B48(Player *player);
extern StatusBits func_03A3C0(Player *player);
extern void func_03A4E8(Player *player);
extern Target *func_04B308(Player *player, Vec4 *direction, Matrix *matrix, Vec3 *muzzle, int alive, char *config, float range);
extern int func_0699B0(Player *player);
extern void func_0699D8(Player *player);
extern void func_0789D0(char *marker, int enabled, Target *target, int mode);
extern void func_078C40(char *marker, Vec4 *position, int a, int b);
extern void func_07D188(Moby *moby, float blend, unsigned int animation);
extern void func_080DE0(Target *target, Vec4 *out, int follow, int drift);
extern void func_081000(Moby *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_081168(void *sound);
extern void func_123D68(Vec3 *out, Matrix *matrix, Vec3 *in);
extern void func_1C15A0(Moby *moby, Target *target);
extern void func_1DD568(Moby *moby, char *trail);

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
        func_07D188(moby, 0.0f, animation);
    }
}

static __inline__ void PlaySound(Moby *moby, Sound *sound, WeaponData *data)
{
    if (sound)
        func_081000(moby, sound, &data->sound, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

void func_1C0FF8(Moby *moby)
{
    WeaponData *data = moby->data;
    Player *player = data->player;
    WeaponSlot *slot;
    Vec3 muzzle;
    Vec4 direction;
    int alive;

    func_123D68(&muzzle, &moby->matrix, &D_00211C48);
    slot = func_023F90(0xC, player->slot);
    alive = func_0699B0(player);
    direction = func_039B48(player)->forward;
    if (data->firing) {
        if (data->target) {
            Subtract((Vec3 *)&direction, &data->target->position, &muzzle);
            Normalize((Vec3 *)&direction);
        }
    } else if (data->loaded == 1) {
        if (D_00223780 == 0x13)
            data->target = func_04B308(player, &direction, func_039B48(player), &muzzle, alive, D_00231B48, D_00231B70[slot->level]);
        else
            data->target = func_04B308(player, &direction, func_039B48(player), &muzzle, alive, D_00231B20, D_00231B70[slot->level]);
    } else {
        data->target = 0;
    }

    if (data->target) {
        if ((D_001FD630 ^ 1) != 0) {
            func_03A4E8(player);
            {
                Vec4 spot;

                func_080DE0(data->target, &spot, 1, 0);
                func_0789D0(data->marker, 1, data->target, 1);
                func_078C40(data->marker, &spot, 0, 0);
            }
        }
        func_0699D8(player);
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

    if ((func_03A3C0(player).low & 0x20) && data->delay == 0.0f) {
        Input *input = &player->input;

        if (D_001FCFAC->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            if (D_00223780 == 9) {
                if (D_0023A330.volume > 0 && D_0023A330.volume < 0x40)
                    D_0023A330.volume = 0x80;
            }
            if (data->loaded == 0) {
                if (moby->state != 1) {
                    func_1DD568(moby, data->trail);
                    moby->state = 1;
                    PlaySound(moby, D_00211C60, data);
                }
            } else if (data->loaded == 1) {
                if (slot->ammo)
                    func_1C15A0(moby, data->target);
            }
        } else {
            if (data->sound)
                func_081168(data->sound);
            moby->state = 0;
            if (slot->ammo)
                data->loaded = 1;
        }
    } else {
        moby->state = 0;
        if (data->sound)
            func_081168(data->sound);
    }
}
