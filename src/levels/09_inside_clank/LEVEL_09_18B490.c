/* RAC5 role
 * Symbol: func_18B490
 * Name: SetAppearingEnemyState
 * Kind: inferred
 * Subsystem: Moby / Enemy
 * Confidence: medium
 * Behavior: Changes the state of an enemy: leaves its group, shows an appear
 *   or vanish effect with its sound, joins a group and starts the animation of
 *   the new state.
 * Evidence: Its case table has 9 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x18B490; one complete USA placement
 */

/* LEVEL_09.REL:0x18B490 */
struct Vec {
    float x;
    float y;
    float z;
};

struct Entry {
    char pad00[0x18];
    unsigned char flags;
    char pad19[3];
};

struct Owner {
    char pad00[0x58];
    struct Entry *entries;
};

struct Vars {
    float x;
    float z;
    float speed;
    float lift;
    char pad10[0xC];
    float turn;
    float tilt;
    float lean;
    char pad28[4];
    struct Owner *owner;
    char pad30[0x28];
    struct Vec home;
    unsigned char index;
};

struct Moby {
    char pad00[0x10];
    struct Vec direction;
    char pad1C[0x14];
    struct Vec position;
    char pad3C[9];
    unsigned char state;
    unsigned char phase;
    char pad47[0xD];
    struct Vars *vars;
    char pad58[0xC];
    int flags;
    char pad68[8];
    float timer;
};

struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
};

struct Settings {
    char pad00[4];
    float appear;
    float vanish;
};

extern struct Settings D_001F2710;
extern struct {
    struct Sound *sound;
} D_001F272C;
extern struct Vec D_00201A88;
extern int rand(void);
extern void func_160648(struct Owner *owner, int index);
extern void func_0797A8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_18B840(struct Moby *moby);
extern void func_072418(void *settings, struct Moby *moby, int mode, struct Vec *color, struct Vec *position);
extern void func_07D450(struct Moby *moby, struct Sound *sound, void **handle, int loop, int c, int d, unsigned char priority, int f, float volume, float pitch, float near, float far);
extern int func_1607E0(struct Owner *owner, struct Moby *moby, struct Vars *vars, float low, float high);
extern void func_1604D0(struct Owner *owner, int index);

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline void PlaySound(struct Moby *moby, struct Sound *sound, void **handle)
{
    if (sound != 0) {
        func_07D450(moby, sound, handle, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
    }
}

static inline void Copy(struct Vec *to, struct Vec *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static inline void AddScaled(struct Vec *out, struct Vec *a, struct Vec *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static inline void ShowEffect(struct Moby *moby, struct Settings *settings, int mode)
{
    struct Vec position;

    AddScaled(&position, &moby->position, &moby->direction, 3.0f);
    func_072418(settings, moby, mode, &D_00201A88, &position);
    PlaySound(moby, D_001F272C.sound, 0);
}

void func_18B490(struct Moby *moby, unsigned char state)
{
    struct Vars *vars = moby->vars;

    if (moby->state == state) {
        return;
    }
    if (moby->state == 9 && GetEntry(vars->owner, vars->index)->flags & 1) {
        func_160648(vars->owner, vars->index);
    }
    switch (state) {
    case 5:
        func_0797A8(moby, 4, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        func_18B840(moby);
        break;
    case 6:
        moby->flags |= 0xC20;
        moby->timer = RandomRange(1.5f, 3.0f);
        break;
    case 7:
        Copy(&moby->position, &vars->home);
        ShowEffect(moby, &D_001F2710, 1);
        moby->timer = D_001F2710.appear + D_001F2710.vanish - 0.1f;
        break;
    case 8:
        ShowEffect(moby, &D_001F2710, 0);
        moby->timer = D_001F2710.vanish;
        break;
    case 9:
        if (vars->index == 255) {
            vars->index = func_1607E0(vars->owner, moby, vars, 0.7f, 1.2f);
        }
        func_0797A8(moby, 3, 0.125f, 0, 1, 0.0f);
        moby->phase = 0;
        func_1604D0(vars->owner, vars->index);
        break;
    case 11:
        func_0797A8(moby, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 10:
        func_0797A8(moby, 1, 0.125f, 0, 1, 0.0f);
        break;
    case 12:
        vars->turn = 0.0f;
        vars->lean = 0.0f;
        vars->tilt = 0.0f;
        vars->speed = 0.0f;
        vars->lift = 0.0f;
        func_0797A8(moby, 6, 0.125f, 0, 1, vars->turn);
        break;
    case 4:
        break;
    }
    moby->state = state;
}
