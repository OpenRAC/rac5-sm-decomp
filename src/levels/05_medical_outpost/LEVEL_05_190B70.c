/* RAC5 role
 * Symbol: func_190B70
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
 * Evidence: The module names this callback Mootator::update; func_04A890
 *   returns the target, func_190688 and func_190700 set and clear the lock,
 *   D_00212120 holds the charge step per level, and func_190748 receives the
 *   target when the charge is complete. The names of the state fields are
 *   descriptive, and the use of the bit set in the flags word is unknown.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x190B70; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x190B70 */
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

extern Game *D_001E332C;
extern unsigned char D_001E39B0;
extern Sound *D_001F7948;
extern int D_002096F0;
extern float D_00212120[];
extern float D_00212140[][8];
extern Vec4 D_00212180;
extern AimSettings D_00212190[];
extern Mixer D_0021CC30;

extern float sqrtf(float x);
extern WeaponSlot *func_0235C0(int weapon, int slot);
extern Matrix *func_0390A0(Player *player);
extern StatusBits func_0398D8(Player *player);
extern void func_039A00(Player *player);
extern Target *func_04A890(Player *player, Vec4 *direction, Matrix *matrix, Vec4 *muzzle, int alive, AimSettings *settings, float range);
extern int func_0687E8(Player *player);
extern void func_068810(Player *player);
extern void func_074948(char *marker, int enabled, Target *target, int mode);
extern void func_074BB8(char *marker, Vec4 *position, int a, int b);
extern void func_07A398(Mootator *moby, unsigned int animation, float blend, int a, int b, float rate);
extern void func_07DE50(Target *target, Vec4 *out, int follow, int drift);
extern void func_07E070(Mootator *moby, Sound *sound, void **handle, int loop, int a, int b, int priority, int c,
                        float f0, float f1, float f2, float f3);
extern void func_121BA8(Vec4 *out, Matrix *matrix, Vec4 *in);
extern void func_190688(Mootator *moby, Target *target);
extern void func_190700(Mootator *moby, float charge);
extern void func_190748(Mootator *moby, Target *target);
extern void func_1910A8(Mootator *moby, int state, int aiming);
extern int func_191130(Mootator *moby);
extern void func_191C58(Mootator *moby);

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
        func_07A398(moby, animation, 0.1f, 0, 1, 0.0f);
    }
}

static __inline__ void PlaySound(Mootator *moby, Sound *sound, MootatorState *data)
{
    if (sound && data->sound == 0)
        func_07E070(moby, sound, &data->sound, 0, 0, 0, 0, 1, sound->values[0], sound->values[1], sound->values[2], sound->values[3]);
}

void func_190B70(Mootator *moby, float seconds)
{
    MootatorState *data = moby->data;
    Player *player = data->player;
    WeaponSlot *slot;
    Target *target;
    Vec4 muzzle;
    Vec4 direction;
    int state;
    int aiming = 0;

    slot = func_0235C0(0xD, player->slot);
    func_0687E8(player);
    if (data->locked)
        aiming = data->target != 0;
    state = moby->state;
    func_121BA8(&muzzle, &moby->matrix, &D_00212180);
    direction = func_0390A0(player)->forward;
    target = func_04A890(player, &direction, func_0390A0(player), &muzzle, 1, &D_00212190[data->locked], D_00212140[data->locked][slot->level]);
    if (target) {
        if (target != data->target)
            func_190688(moby, target);
        if (data->limit != -1.0f) {
            if ((D_001E39B0 ^ 1) != 0) {
                func_039A00(player);
                {
                    Vec4 spot;

                    func_07DE50(target, &spot, 1, 0);
                    func_074948(data->marker, 1, target, 1);
                    func_074BB8(data->marker, &spot, 0, 0);
                }
            }
            func_068810(player);
            player->flags |= 0x2000000000000UL;
            Subtract(&player->heading, &data->target->position, &player->position);
            player->heading.y = 0.0f;
            Normalize(&player->heading);
            data->locked = 1;
            moby->timer = 0.7f;
        } else {
            func_190700(moby, data->charge);
        }
    } else {
        moby->timer -= seconds;
        if (moby->timer <= 0.0f)
            func_190700(moby, data->charge);
    }

    if (moby->state == 1)
        SetAnimation(moby, data, 3);

    if ((func_0398D8(player).low & 0x20) && func_191130(moby)) {
        Input *input = &player->input;

        if (D_001E332C->mode == 2 ? input->buttons & 0x2200 : input->buttons & 0x2000) {
            moby->state = 1;
            if (data->target && data->last != data->target) {
                data->charge = 0.0f;
                moby->timer = 0.0f;
            }
            PlaySound(moby, D_001F7948, data);
            if (D_002096F0 == 9) {
                if (D_0021CC30.volume > 0 && D_0021CC30.volume < 0x40)
                    D_0021CC30.volume = 0x80;
            }
            if (data->target) {
                if (data->locked) {
                    data->last = data->target;
                    data->charge += D_00212120[slot->level];
                    func_191C58(moby);
                    data->flags |= 1;
                    if (data->charge > data->limit)
                        func_190748(moby, data->target);
                } else {
                    data->charge = 0.0f;
                }
            } else {
                data->charge = 0.0f;
            }
        } else {
            func_1910A8(moby, state, aiming);
        }
    } else {
        func_1910A8(moby, state, aiming);
    }
    Copy3(&data->muzzle, &muzzle);
}
