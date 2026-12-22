/* RAC5 role
 * Symbol: func_165978
 * Name: ClankElectroTorsoUpdate
 * Kind: descriptive
 * Subsystem: Enemies / Electro torso
 * Confidence: medium
 * Behavior: Runs one frame of the electro torso that the player controls. It
 *   counts down the life timer and stops with a single refresh when the player
 *   health is zero. Otherwise it updates the aim and the start delay, runs its
 *   two effects and the movement, looks for a hit and starts a spark slightly
 *   above it, refreshes the held weapon effects depending on two pad buttons,
 *   draws the charge meter, regenerates or not depending on the health, and
 *   advances its path and trail.
 * Evidence: The class table names this slot ClankElectroTorso update.
 *   func_08B220 returns the pad buttons, func_0B6F68 draws a meter from a full
 *   and a current value, func_1D5C38 follows the path with func_166140 as
 *   arrival callback. The purpose of func_1E2248 and of the record passed to
 *   most callees is not proven.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x165978; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x165978 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Actor Actor;

typedef struct Path {
    char *record;
} Path;

typedef struct State {
    float time;
    char pad004[0x78];
    unsigned int locked;
    char pad080[0x4C];
    unsigned int charge;
    char pad0D0;
    unsigned char kind;
    char pad0D2[2];
    Actor *target;
    char pad0D8[0x10];
    float delay;
    char pad0EC[8];
    char spark[0x28];
    char trail[0x28];
    char pad144;
    unsigned char arrive_mode;
    char pad146[0x2A];
    char glow[0x28];
    char ring[0x28];
} State;

struct Actor {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[9];
    unsigned char mode;
    char pad46[0xE];
    Path *path;
    State *state;
    char pad5C[0x14];
    float life;
};

typedef struct Hit {
    Actor *actor;
} Hit;

typedef struct Player {
    char pad000[0x96C];
    float health;
    float max_health;
} Player;

typedef struct Settings {
    char pad00[0x18];
    unsigned int full_charge;
} Settings;

typedef struct Tuning Tuning;
typedef struct Aim Aim;

extern Player D_0024F950;
extern Settings D_00237D50;
extern Tuning D_002444B0;
extern Aim D_002444E0;

extern void func_031F90(Actor *o, int flag);
extern void func_1D5B78(char *record);
extern void func_1E2248(State *s, Actor *o, char *record, Settings *settings, int kind);
extern int func_1A4788(Actor *o, Actor *target, float *delay, Aim *aim);
extern void func_031D58(State *s, Actor *o, Tuning *tuning, float steer, float throttle);
extern void func_1F4D08(void *effect, int on);
extern void func_1F4930(void *effect);
extern void func_032680(State *s, Actor *o, Tuning *tuning);
extern Hit *func_1E2428(State *s, Actor *o, char *record, Settings *settings, int kind);
extern void func_07B2A8(void *effect, Vec3 *pos, int index, int time);
extern int func_08B220(int player);
extern int func_1E2020(State *s, Actor *o, char *record, Settings *settings, int on, Hit *hit);
extern void func_0B6F68(int mode, unsigned char bits, float full, float value);
extern int func_1D5BB8(char *record, Actor *o);
extern int func_1D5C38(char *record, Actor *o, void (*arrive)(Actor *o, int mode), int mode);
extern void func_1E72C8(void *trail, Actor *o, char *record, float time);
extern void func_166140(Actor *o, int mode);

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

void func_165978(Actor *o)
{
    Player *player = &D_0024F950;
    Path *path;
    State *s;
    Hit *hit;

    o->life -= 1.0f;
    if (player->health == 0.0f) {
        func_031F90(o, 0);
        return;
    }
    path = o->path;
    s = o->state;
    func_1D5B78(path->record);
    func_1E2248(s, o, path->record, &D_00237D50, 0);
    if (o->mode != 0) {
        if (func_1A4788(o, s->target, &s->delay, &D_002444E0) != 0) {
            o->mode = 0;
        } else {
            func_031D58(s, o, &D_002444B0, 0.0f, 0.0f);
            func_031F90(o, 0);
            return;
        }
    } else {
        s->delay -= 1.0f;
    }
    func_1F4D08(s->ring, 1);
    func_1F4930(s->glow);
    func_032680(s, o, &D_002444B0);
    hit = 0;
    if (s->kind != 3 && s->locked == 0) {
        hit = func_1E2428(s, o, path->record, &D_00237D50, 0);
        if (hit != 0) {
            Vec3 pos;

            Copy(&pos, &hit->actor->pos);
            pos.y += 0.1f;
            func_07B2A8(s->spark, &pos, 2, 1000);
        }
    }
    if (func_08B220(0x10) & 0xC000)
        func_1E2020(s, o, path->record, &D_00237D50, 1, hit);
    else
        func_1E2020(s, o, path->record, &D_00237D50, 0, 0);
    if (s->locked != 0)
        func_0B6F68(1, 0x5A, (float)D_00237D50.full_charge, 0.0f);
    else
        func_0B6F68(0, 0x5A, (float)D_00237D50.full_charge, (float)*Min(&D_00237D50.full_charge, &s->charge));
    func_031F90(o, 0);
    if (player->health < player->max_health)
        func_1D5BB8(path->record, o);
    func_1D5C38(path->record, o, func_166140, s->arrive_mode);
    func_1E72C8(s->trail, o, path->record, s->time);
}
