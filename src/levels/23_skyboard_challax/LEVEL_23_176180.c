/* RAC5 role
 * Symbol: func_176180
 * Name: Mootator_Update
 * Kind: descriptive
 * Subsystem: Gadgets / Mootator
 * Confidence: high
 * Behavior: Runs one frame of the Mootator. It looks for a target in front
 *   of the player, keeps it locked, shows the target marker and turns the
 *   player heading toward it; when no target is found the lock is dropped
 *   after a short time. While the fire button is held and the player state
 *   allows it, the weapon plays its sound, adds the charge step of its level
 *   each frame, throws a spark from the target, and transforms the target when
 *   the charge passes the limit of that target. Otherwise it returns to its
 *   idle state. The muzzle position is stored every frame.
 * Evidence: The module names this callback Mootator::update; func_045FE0
 *   returns the target, func_175C98 and func_175D10 set and clear the lock,
 *   D_001F4260 holds the charge step per level, and func_175D58 receives the
 *   target when the charge is complete. The names of the state fields are
 *   descriptive, and the use of the bit set in the flags word is unknown.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x176180; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x176180 */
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
} WeaponSlot;

typedef struct {
    Player *player;
    int animation;
    Target *target;
    float charge;
    char pad10[0x1C];
    float limit;
    Vec3 muzzle;
    Target *last;
    char pad40[0x0C];
    unsigned char locked;
    char pad4D[0x5B];
    char marker[0xE0];
    void *sound;
    unsigned int flags;
} MootatorState;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    MootatorState *data;
    char pad5C[0x14];
    float timer;
} Mootator;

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

typedef struct {
    char data[0x24];
} AimSettings;

extern Game *D_001C73AC;
extern unsigned char D_001C7A30;
extern Sound *D_001DBC70;
extern int D_001ED970;
extern float D_001F4260[];
extern float D_001F4280[][8];
extern Vec4 D_001F42C0;
extern AimSettings D_001F42D0[];
extern Mixer D_001FE3B0;

extern float sqrtf(float x);
extern WeaponSlot *func_0226C8(int weapon, int slot);
extern Matrix *func_034940(Player *player);
extern StatusBits func_035178(Player *player);
extern void func_0352A0(Player *player);
extern Target *func_045FE0(Player *player, Vec4 *direction, Matrix *matrix, Vec4 *muzzle, int alive, AimSettings *settings, float range);
extern int func_064338(Player *player);
extern void func_064360(Player *player);
extern void func_06F608(char *marker, int enabled, Target *target, int mode);
extern void func_06F878(char *marker, Vec4 *position, int a, int b);
extern void func_074128(Mootator *moby, unsigned int animation, float blend, int a, int b, float rate);
extern void func_077BB0(Target *target, Vec4 *out, int follow, int drift);
extern void func_077DD0(Mootator *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_116DB0(Vec4 *out, Matrix *matrix, Vec4 *in);
extern void func_175C98(Mootator *moby, Target *target);
extern void func_175D10(Mootator *moby, float charge);
extern void func_175D58(Mootator *moby, Target *target);
extern void func_1766B8(Mootator *moby, int state, int aiming);
extern int func_176740(Mootator *moby);
extern void func_177268(Mootator *moby);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy3(Vec3 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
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

static __inline__ void SetAnimation(Mootator *moby, MootatorState *data, int animation)
{
    if (data->animation != animation) {
        data->animation = animation;
        func_074128(moby, animation, 0.1f, 0, 1, 0.0f);
    }
}

static __inline__ void PlaySound(Mootator *moby, Sound *sound, MootatorState *data)
{
    if (sound && data->sound == 0)
        func_077DD0(moby, sound, &data->sound, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

void func_176180(Mootator *moby, float seconds)
{
    MootatorState *data = moby->data;
    Player *player = data->player;
    WeaponSlot *slot;
    Target *target;
    Vec4 muzzle;
    Vec4 direction;
    int state;
    int aiming = 0;

    slot = func_0226C8(0xD, player->slot);
    func_064338(player);
    if (data->locked)
        aiming = data->target != 0;
    state = moby->state;
    func_116DB0(&muzzle, &moby->matrix, &D_001F42C0);
    direction = func_034940(player)->forward;
    target = func_045FE0(player, &direction, func_034940(player), &muzzle, 1, &D_001F42D0[data->locked], D_001F4280[data->locked][slot->level]);
    if (target) {
        if (target != data->target)
            func_175C98(moby, target);
        if (data->limit != -1.0f) {
            if ((D_001C7A30 ^ 1) != 0) {
                func_0352A0(player);
                {
                    Vec4 spot;

                    func_077BB0(target, &spot, 1, 0);
                    func_06F608(data->marker, 1, target, 1);
                    func_06F878(data->marker, &spot, 0, 0);
                }
            }
            func_064360(player);
            player->flags |= 0x2000000000000UL;
            Subtract(&player->heading, &data->target->position, &player->position);
            player->heading.y = 0.0f;
            Normalize(&player->heading);
            data->locked = 1;
            moby->timer = 0.7f;
        } else {
            func_175D10(moby, data->charge);
        }
    } else {
        moby->timer -= seconds;
        if (moby->timer <= 0.0f)
            func_175D10(moby, data->charge);
    }

    if (moby->state == 1)
        SetAnimation(moby, data, 3);

    if ((func_035178(player).low & 0x20) && func_176740(moby)) {
        Input *input = &player->input;

        if (D_001C73AC->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            moby->state = 1;
            if (data->target && data->last != data->target) {
                data->charge = 0.0f;
                moby->timer = 0.0f;
            }
            PlaySound(moby, D_001DBC70, data);
            if (D_001ED970 == 9) {
                if (D_001FE3B0.volume > 0 && D_001FE3B0.volume < 0x40)
                    D_001FE3B0.volume = 0x80;
            }
            if (data->target) {
                if (data->locked) {
                    data->last = data->target;
                    data->charge += D_001F4260[slot->level];
                    func_177268(moby);
                    data->flags |= 1;
                    if (data->charge > data->limit)
                        func_175D58(moby, data->target);
                } else {
                    data->charge = 0.0f;
                }
            } else {
                data->charge = 0.0f;
            }
        } else {
            func_1766B8(moby, state, aiming);
        }
    } else {
        func_1766B8(moby, state, aiming);
    }
    Copy3(&data->muzzle, &muzzle);
}
