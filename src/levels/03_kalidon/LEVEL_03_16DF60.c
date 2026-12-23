/* RAC5 role
 * Symbol: func_16DF60
 * Name: FactoryWorker_Update
 * Kind: descriptive
 * Subsystem: Actors / Factory worker
 * Confidence: high
 * Behavior: Per-frame update of the factory worker. It sets flag 0x20 and
 *   stops when the object has no volume or a reference point is outside it,
 *   otherwise it clears the flag and runs seven states: start, wait for the
 *   animation, idle with a countdown, attack start, recovery, attack with a
 *   timed hit that carries an amount from the per-level table, and a launched
 *   state that moves the body until it lands, plays a sound and marks the
 *   state record done.
 * Evidence: The class callback table names it FactoryWorker::update.
 *   func_084588 is the accepted point-in-volume test, func_07CB08 starts an
 *   animation by index, func_01A218 forwards a hit to the global manager and
 *   func_1DEA48 moves the launched body. The purpose of the model name
 *   0x2E0D4DB0 that selects other animations is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16DF60; one complete USA placement
 */

/* LEVEL_03.REL:0x16DF60 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Volume Volume;
typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

typedef struct {
    char pad_00[0x20];
    int name;
    char pad_24[0x10];
} Row;

typedef struct {
    char pad_00[4];
    Row *rows;
} Table;

typedef struct {
    char pad_00[8];
    float speed;
} Anim;

typedef struct {
    float f00;
    float f04;
    float f08;
    char pad_0C[4];
    float f10;
    float f14;
    float f18;
} Launch;

typedef struct {
    Volume *volume;
    char pad_04[8];
    unsigned char done;
    char pad_0D[3];
    Launch launch;
} State;

typedef struct {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct {
    char pad_00[0x20];
    Vec4 forward;
    Vec4 position;
    Table *table;
    unsigned char row;
    unsigned char state_id;
    unsigned char attacked;
    char pad_47;
    Anim *anim;
    char pad_4C[8];
    State *state;
    char pad_58[0xC];
    int flags;
    char pad_68[8];
    float timer;
} Actor;

typedef struct {
    char pad_00[0x20];
    float values[4][4][4];
} Tuning;

extern Tuning D_00232D00;
extern int D_002336F0;
extern const float D_0023A198[];
extern const float D_0023A1A8[];
extern Sound *D_0021FF34;

extern int rand(void);
extern void func_01A0B0(Vec4 *out);
extern int func_084588(const Volume *volume, const Vec4 *point);
extern int func_07C8B0(Actor *actor, int a1);
extern void func_07CB08(Actor *actor, unsigned int index, float x, int a, int b, float y);
extern int func_16E478(Actor *actor);
extern float func_07C888(Actor *actor);
extern int func_014378(Actor *actor, float height, float limit, float threshold);
extern int func_028170(void);
extern int func_01A218(int a, int b, Vec4 *pos, Vec4 *direction, Actor *actor, float amount, float dy);
extern int func_1DEA48(Launch *launch, Actor *actor, float dy);
extern void func_0807B0(Actor *actor, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char prio, int b0, float f0, float f1, float f2, float f3);
extern void func_0EE1C8(unsigned int index, Vec4 *pos);

static inline float GetTuning(int column)
{
    return D_00232D00.values[D_002336F0 - 1][func_028170()][column];
}

static inline int Random(int count)
{
    return rand() % count;
}

static inline int GetName(Actor *actor)
{
    return actor->table->rows[actor->row].name;
}

static inline void Play(Actor *actor, int index)
{
    func_07CB08(actor, index, 0.125f, 0, 1, 0.0f);
}

void func_16DF60(Actor *actor, float dt)
{
    State *state = actor->state;
    Vec4 point;
    float time;

    func_01A0B0(&point);
    if (state->volume != 0 && func_084588(state->volume, &point)) {
        actor->flags &= ~0x20;
    } else {
        actor->flags |= 0x20;
        return;
    }
    switch (actor->state_id) {
    case 0:
        actor->state_id = 1;
        break;
    case 1:
        if (func_07C8B0(actor, 0)) {
            actor->timer = 1.0f;
            Play(actor, 1);
            actor->state_id = 2;
        }
        break;
    case 2:
        if (func_16E478(actor)) {
            if (GetName(actor) == 0x2E0D4DB0) {
                Play(actor, 3);
                actor->state_id = 5;
                actor->attacked = 0;
            } else {
                Play(actor, 5);
                actor->state_id = 4;
            }
        } else {
            actor->timer -= dt;
            if (actor->timer <= 0.0f) {
                if (Random(2) < 2 && GetName(actor) != 0x2E0D4DB0) {
                    actor->state_id = 3;
                    Play(actor, 2);
                } else {
                    actor->timer = 1.0f;
                }
            }
        }
        break;
    case 3:
        if (func_16E478(actor)) {
            if (GetName(actor) == 0x2E0D4DB0) {
                Play(actor, 3);
                actor->state_id = 5;
            } else {
                Play(actor, 5);
                actor->state_id = 4;
                actor->attacked = 0;
            }
        } else if (func_07C8B0(actor, 0)) {
            actor->timer = 1.0f;
            Play(actor, 1);
            actor->anim->speed = 2.0f;
            actor->state_id = 2;
        }
        break;
    case 4:
        if (func_07C8B0(actor, 0)) {
            Play(actor, 3);
            actor->anim->speed = 1.0f;
            actor->state_id = 5;
            actor->attacked = 0;
        }
        break;
    case 5:
        time = func_07C888(actor);
        if (D_0023A198[actor->row] <= time && time <= D_0023A1A8[actor->row]) {
            if (func_014378(actor, 0.75f, 5.0f, 0.8f)) {
                float damage = GetTuning(0);

                func_01A218(2, 1, &actor->position, &actor->forward, actor, damage, 0.0f);
            }
        }
        if (!func_16E478(actor)) {
            if (GetName(actor) == 0x2E0D4DB0) {
                actor->state_id = 2;
                Play(actor, 1);
            } else {
                actor->state_id = 1;
                Play(actor, 4);
            }
        }
        break;
    case 6:
        if (func_07C8B0(actor, 0) || func_1DEA48(&state->launch, actor, 1.0f)) {
            if (D_0021FF34 != 0)
                func_0807B0(actor, D_0021FF34, 0, 0, 0, 0, 0, 1, D_0021FF34->f14, D_0021FF34->f18, D_0021FF34->f1C, D_0021FF34->f20);
            func_0EE1C8(0x17, &actor->position);
            state->done = 1;
        }
        break;
    }
}
