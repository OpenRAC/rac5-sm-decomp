/* RAC5 role
 * Symbol: func_18AFA0
 * Name: UpdateLevel01HelpManager
 * Kind: descriptive
 * Subsystem: Moby classes / Level01HelpManager
 * Confidence: high
 * Behavior: Per-frame update of the tutorial messages of the first level. A
 *   general hint is repeated every 600 seconds while the game pause word is
 *   held at zero, and another is shown once after 0x2EE0 frames unless the
 *   hero reaches a given state first. Entering a zone shows its hint on the
 *   first visit and again from the third or fourth visit on; staying in the
 *   zone of a living target repeats a hint every 500 frames. Other hints
 *   depend on a door, on a change of the hero's weapon, and on two zones that
 *   apply only in one game mode or only outside it.
 * Evidence: The function is the update slot of the Level01HelpManager class.
 *   func_084708 is the point-in-volume test, LEVEL_01:0x0B39F8 behind
 *   func_0B3C38 shows a text by its id with a voice name, and func_0B3C68 and
 *   func_0B3CA0 clear and set the byte that remembers a shown text. The visit
 *   counters and one flag word sit in the state record. What the texts say and
 *   what mode 2 is are not established.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x18C3E8
 */

/* LEVEL_01.REL:0x18C3E8 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x24];
    unsigned int signature;
} Model;

typedef struct {
    char pad00[0x40];
    Model *model;
    char pad44;
    unsigned char state;
    char pad46[0x1E];
    unsigned int flags;
} Moby;

typedef struct Zone Zone;

typedef struct {
    Zone *zone0;
    Moby *door;
    Zone *zone1;
    Zone *zone2;
    Zone *zone3;
    Zone *zone4;
    Zone *zone5;
    Moby *target;
    Zone *zone6;
    Zone *zone7;
} HelpParams;

#define Show(voice, text) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 16 bytes shorter */ \
        func_0B3C38(voice, text, 0xFFFFFFFF); \
    } while (0)

enum {
    WeaponSeen,
    InZone0,
    AtDoor,
    InZone1,
    InZone2,
    InZone4,
    InZone5,
    SkipZone4,
    IdleDone
};

typedef struct {
    unsigned int count0;
    unsigned int doorCount;
    unsigned int count1;
    unsigned int time2;
    unsigned int count4;
    unsigned int count5;
    unsigned int idleTime;
    float elapsed;
    Moby *weapon;
    unsigned int flags;
} HelpState;

typedef struct {
    char pad00[0x54];
    HelpParams *params;
    HelpState *state;
} HelpManager;

typedef struct {
    char pad00[0x14];
    int paused;
    char pad18[0x0C];
    int mode;
} Game;

typedef struct {
    char pad00[0x30];
    Vec4 position;
    char pad40[0xC0];
    short state;
    char pad102[0x4A2];
    Moby *weapon;
} Hero;

extern struct {
    Game *game;
} D_001F3FAC;
extern unsigned char D_00200B14;
extern char D_00223158[];
extern char D_00223168[];
extern char D_00223180[];
extern char D_00223190[];
extern char D_002231A8[];
extern char D_002231B8[];
extern char D_002231D0[];
extern char D_002231E8[];
extern char D_00223200[];
extern char D_PAL_L01_00224630[];
extern Hero D_00235140;

extern Moby *func_03BD38(void);
extern int func_084708(Zone *zone, Vec4 *point);
extern int func_0B3560(int text);
extern int func_0B3C38(char *voice, int text, unsigned int frames);
extern int func_0B3C68(int text);
extern int func_0B3CA0(int text);

static __inline__ unsigned char GetFlag(HelpState *state, int bit)
{
    return (state->flags >> bit) & 1;
}

static __inline__ unsigned char IsWeaponSeen(HelpState *state)
{
    return state->flags & 1;
}

static __inline__ void SetFlag(HelpState *state, int bit, int value)
{
    state->flags = (state->flags & ~(1 << bit)) | ((value & 1) << bit);
}

void func_18AFA0(HelpManager *manager)
{
    HelpState *state = manager->state;
    HelpParams *params = manager->params;
    Hero *hero = &D_00235140;
    Vec4 *position;
    int inside;

    state->elapsed += (1.0f / 25);
    if (!D_00200B14 && state->elapsed > 600.0f) {
        int paused = D_001F3FAC.game->paused;

        D_001F3FAC.game->paused = 0;
        func_0B3C68(-0x39);
        Show(D_00223158, -0x39);
        state->elapsed = 0.0f;
        D_001F3FAC.game->paused = paused;
    }

    if (!GetFlag(state, IdleDone)) {
        if (hero->state == 0x24) {
            SetFlag(state, IdleDone, 1);
        } else if (++state->idleTime >= 0x2EE0) {
            Show(D_00223168, -0x2D);
            SetFlag(state, IdleDone, 1);
        }
    }

    if (!IsWeaponSeen(state) && hero->weapon && hero->weapon->model->signature != 0x9707D8E6) {
        if (state->weapon)
            SetFlag(state, WeaponSeen, state->weapon != hero->weapon);
        else
            state->weapon = hero->weapon;
    }

    position = &hero->position;
    inside = func_084708(params->zone0, position);
    if (inside && !GetFlag(state, InZone0) && D_001F3FAC.game->mode != 2) {
        state->count0++;
        if (state->count0 == 1 || state->count0 >= 3) {
            func_0B3C68(-4);
            Show(D_00223180, -4);
        }
    }
    SetFlag(state, InZone0, inside);

    if (func_03BD38() == params->door) {
        SetFlag(state, AtDoor, 1);
    } else if (GetFlag(state, AtDoor) && params->door->state != 2) {
        SetFlag(state, AtDoor, 0);
        if (++state->doorCount >= 3) {
            func_0B3C68(-5);
            Show(D_00223190, -5);
        }
    }

    inside = func_084708(params->zone1, position);
    if (inside && !GetFlag(state, InZone1) && D_001F3FAC.game->mode != 2) {
        SetFlag(state, InZone1, 1);
        state->count1++;
        if (state->count1 == 1 || state->count1 >= 3) {
            func_0B3C68(-6);
            Show(D_002231A8, -6);
        }
    }
    SetFlag(state, InZone1, inside);

    if (params->target) {
        if (params->target->flags & 6) {
            params->target = 0;
        } else {
            inside = func_084708(params->zone2, position);
            if (inside && D_001F3FAC.game->mode != 2) {
                state->time2++;
                if (!GetFlag(state, InZone2) || state->time2 >= 500) {
                    state->time2 = 0;
                    func_0B3C68(-7);
                    Show(D_002231B8, -7);
                }
            }
            SetFlag(state, InZone2, inside);
        }
    }

    if (!IsWeaponSeen(state) && func_084708(params->zone3, position)) {
        Show(D_002231D0, -8);
        SetFlag(state, WeaponSeen, 1);
    }

    if (!GetFlag(state, SkipZone4)) {
        SetFlag(state, SkipZone4, hero->state == 0x1F);
        if (!GetFlag(state, SkipZone4)) {
            inside = func_084708(params->zone4, position);
            if (inside && !GetFlag(state, InZone4)) {
                state->count4++;
                if (state->count4 == 1 || state->count4 >= 4) {
                    func_0B3C68(-9);
                    Show(D_002231E8, -9);
                }
            }
            SetFlag(state, InZone4, inside);
        }
    }

    inside = func_084708(params->zone5, position);
    if (inside && !GetFlag(state, InZone5)) {
        if (++state->count5 >= 3) {
            func_0B3C68(-10);
            Show(D_00223200, -10);
        }
    }
    SetFlag(state, InZone5, inside);

    if (!func_0B3560(-11)) {
        if (D_001F3FAC.game->mode == 2)
            func_0B3CA0(-11);
        else if (func_084708(params->zone6, position))
            Show(D_PAL_L01_00224630, -11);
    }
    if (!func_0B3560(-0x9F)) {
        if (D_001F3FAC.game->mode != 2)
            func_0B3CA0(-0x9F);
        else if (func_084708(params->zone7, position))
            Show(0, -0x9F);
    }
}
