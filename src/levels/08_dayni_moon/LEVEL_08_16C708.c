/* RAC5 role
 * Symbol: func_16C708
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
 *   func_08FFD8 returns the pad buttons, func_0BC650 draws a meter from a full
 *   and a current value, func_1FABB8 follows the path with func_16CED0 as
 *   arrival callback. The purpose of func_209820 and of the record passed to
 *   most callees is not proven.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16C708; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16C708 */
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

extern Player D_002843D0;
extern Settings D_002687E0;
extern Tuning D_00278B40;
extern Aim D_00278B70;

extern void func_035208(Actor *o, int flag);
extern void func_1FAAF8(char *record);
extern void func_209820(State *s, Actor *o, char *record, Settings *settings, int kind);
extern int func_1CB070(Actor *o, Actor *target, float *delay, Aim *aim);
extern void func_034FD0(State *s, Actor *o, Tuning *tuning, float steer, float throttle);
extern void func_220310(void *effect, int on);
extern void func_21FF38(void *effect);
extern void func_0358F8(State *s, Actor *o, Tuning *tuning);
extern Hit *func_209A00(State *s, Actor *o, char *record, Settings *settings, int kind);
extern void func_07FE28(void *effect, Vec3 *pos, int index, int time);
extern int func_08FFD8(int player);
extern int func_2095F8(State *s, Actor *o, char *record, Settings *settings, int on, Hit *hit);
extern void func_0BC650(int mode, unsigned char bits, float full, float value);
extern int func_1FAB38(char *record, Actor *o);
extern int func_1FABB8(char *record, Actor *o, void (*arrive)(Actor *o, int mode), int mode);
extern void func_20EE98(void *trail, Actor *o, char *record, float time);
extern void func_16CED0(Actor *o, int mode);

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

void func_16C708(Actor *o)
{
    Player *player = &D_002843D0;
    Path *path;
    State *s;
    Hit *hit;

    o->life -= 1.0f;
    if (player->health == 0.0f) {
        func_035208(o, 0);
        return;
    }
    path = o->path;
    s = o->state;
    func_1FAAF8(path->record);
    func_209820(s, o, path->record, &D_002687E0, 0);
    if (o->mode != 0) {
        if (func_1CB070(o, s->target, &s->delay, &D_00278B70) != 0) {
            o->mode = 0;
        } else {
            func_034FD0(s, o, &D_00278B40, 0.0f, 0.0f);
            func_035208(o, 0);
            return;
        }
    } else {
        s->delay -= 1.0f;
    }
    func_220310(s->ring, 1);
    func_21FF38(s->glow);
    func_0358F8(s, o, &D_00278B40);
    hit = 0;
    if (s->kind != 3 && s->locked == 0) {
        hit = func_209A00(s, o, path->record, &D_002687E0, 0);
        if (hit != 0) {
            Vec3 pos;

            Copy(&pos, &hit->actor->pos);
            pos.y += 0.1f;
            func_07FE28(s->spark, &pos, 2, 1000);
        }
    }
    if (func_08FFD8(0x10) & 0xC000)
        func_2095F8(s, o, path->record, &D_002687E0, 1, hit);
    else
        func_2095F8(s, o, path->record, &D_002687E0, 0, 0);
    if (s->locked != 0)
        func_0BC650(1, 0x5A, (float)D_002687E0.full_charge, 0.0f);
    else
        func_0BC650(0, 0x5A, (float)D_002687E0.full_charge, (float)*Min(&D_002687E0.full_charge, &s->charge));
    func_035208(o, 0);
    if (player->health < player->max_health)
        func_1FAB38(path->record, o);
    func_1FABB8(path->record, o, func_16CED0, s->arrive_mode);
    func_20EE98(s->trail, o, path->record, s->time);
}
