/* RAC5 role
 * Symbol: func_1A22D0
 * Name: UpdateLevel02HelpManager
 * Kind: descriptive
 * Subsystem: Moby classes / Level02HelpManager
 * Confidence: high
 * Behavior: Per-frame update of the tutorial messages of the second level.
 *   It shows a hint when the player starts in or enters certain zones, and
 *   repeats some hints when the player comes back several times, when a target
 *   stays in the same state for 1800 updates, or when the player changes to
 *   weapon 0x34 for the third time. It keeps counters and remembered states in
 *   its record.
 * Evidence: The class table names this method Level02HelpManager::update.
 *   func_08B060 tests a point in a zone, func_0BA548 shows a message with its
 *   voice line, and func_0BA578 and func_0B9E70 clear and read the mark of a
 *   shown message. The names of the target states are inferred from the voice
 *   line names only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A22D0; one complete USA placement
 */

/* LEVEL_02.REL:0x1A22D0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 axis[3];
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x1E];
    unsigned int flags;
    char pad_68[0x18];
} Moby;

typedef struct {
    unsigned char in_vehicle : 1;
    unsigned char rest : 7;
    unsigned char high;
} StartFlags;

typedef struct Zone Zone;

typedef struct {
    Zone *sprout_zone;
    Zone *wall_zone;
    Moby *sprout;
    Moby *launcher;
    Moby *guard;
    Zone *start_zone;
    Zone *done_zone;
    Zone *mode_zone;
} HelpParams;

typedef struct {
    unsigned int wall_count;
    unsigned int wrench_count;
    int unused_08;
    unsigned int open_time;
    unsigned int soil_count;
    unsigned int start_count;
    unsigned int glide_time;
    Moby *seed;
    unsigned char in_wall_zone;
    unsigned char exploded;
    unsigned char weapon;
    unsigned char sprout_state;
    unsigned char guard_done;
    unsigned char start_done;
    unsigned char started;
} HelpState;

typedef struct {
    char pad_00[0x54];
    HelpParams *params;
    HelpState *state;
} HelpManager;

typedef struct {
    char pad_00[0x24];
    int mode;
} Game;

typedef struct {
    char pad_00[0x30];
    Vec4 position;
    char pad_40[0xC0];
    short state;
    char pad_102[0x26A];
    int weapon;
} Hero;

typedef struct {
    char pad_00[0xC];
    Moby *mobys;
    char pad_10[0x14];
    unsigned int id;
    char pad_28[8];
    unsigned int count;
    char pad_34[0x10];
} MobyClass;

typedef struct {
    char pad_00[0x34];
    MobyClass *classes;
    unsigned int count;
} MobyTable;

extern Game *D_00208C2C;
extern MobyTable *D_0021BD50;
extern char D_0023AB48[];
extern char D_0023AB60[];
extern char D_0023AB70[];
extern char D_0023AB88[];
extern char D_0023ABA0[];
extern char D_0023ABB8[];
extern char D_0023ABD0[];
extern char D_0023ABE8[];
extern Hero D_0024C650;

extern int func_0199C0(Matrix *start, Matrix *view, StartFlags *flags, unsigned char *index);
extern int func_08B060(Zone *zone, Vec4 *point);
extern int func_0B9E70(int text);
extern int func_0BA548(char *voice, int text, unsigned int frames);
extern int func_0BA578(int text);
extern void *func_1D2090(void);

#define Show(voice, text) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 12 bytes shorter */ \
        func_0BA548(voice, text, 0xFFFFFFFF); \
    } while (0)

static __inline__ unsigned char IsOnFoot(StartFlags *flags)
{
    return !flags->in_vehicle;
}

static __inline__ MobyClass *FindClass(unsigned int id)
{
    MobyTable *table = D_0021BD50;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->classes[i].id == id)
            return &table->classes[i];
    }
    return 0;
}

void func_1A22D0(HelpManager *manager)
{
    HelpState *state = manager->state;
    HelpParams *params = manager->params;
    Hero *hero = &D_0024C650;
    Vec4 *position = &hero->position;
    int inside;
    int sprout_state;
    int weapon;

    if (!state->started) {
        state->started = 1;
        if (!state->start_done) {
            Matrix start;
            Matrix view;
            StartFlags flags;

            if (func_0199C0(&start, &view, &flags, 0) && IsOnFoot(&flags) && func_08B060(params->start_zone, &start.position)) {
                state->start_count++;
                if (state->start_count % 3 == 1) {
                    func_0BA578(-0x14);
                    Show(D_0023AB48, -0x14);
                }
            }
        }
    }
    if (!state->start_done) {
        state->start_done = func_08B060(params->done_zone, position);
        if (!state->start_done) {
            if (hero->state == 0x25) {
                state->glide_time++;
            } else {
                if (state->glide_time > 0 && state->glide_time < 15) {
                    func_0BA578(-0x14);
                    Show(D_0023AB48, -0x14);
                }
                state->glide_time = 0;
            }
        }
    }
    if (!func_0B9E70(-0x14) && func_08B060(params->start_zone, position))
        Show(D_0023AB48, -0x14);
    if (!func_0B9E70(-0x35) && D_00208C2C->mode != 2 && func_08B060(params->mode_zone, position))
        func_0BA548(0, -0x35, 0xFFFFFFFF);
    if (!state->guard_done) {
        state->guard_done = params->guard->state != 2;
        if (!state->guard_done) {
            sprout_state = params->sprout->state;
            if (sprout_state == 2 && state->sprout_state != 2) {
                state->soil_count++;
                if (state->soil_count >= 3) {
                    func_0BA578(-0xE);
                    Show(D_0023AB60, -0xE);
                }
            }
            if (sprout_state >= 3 && sprout_state <= 6) {
                state->open_time++;
                if (state->open_time == 1800) {
                    func_0BA578(-0xE);
                    Show(D_0023AB60, -0xE);
                }
            } else {
                state->open_time = 0;
            }
            if (sprout_state == 10 && state->sprout_state == 8) {
                MobyClass *seeds = FindClass(0xD057AC67);
                unsigned int i;

                for (i = 0; i < seeds->count; i++) {
                    if (seeds->mobys[i].flags & 1) {
                        state->seed = &seeds->mobys[i];
                        break;
                    }
                }
            }
            if (state->seed != 0 && (state->seed->flags & 6)) {
                state->exploded = 0;
                state->seed = 0;
            }
            if (!func_0B9E70(-0xC) && func_08B060(params->sprout_zone, position))
                Show(D_0023AB70, -0xC);
            if (!state->exploded) {
                state->exploded = sprout_state == 10;
                if (state->exploded) {
                    Show(D_0023AB88, -0xF);
                } else if (func_1D2090() == 0) {
                    inside = func_08B060(params->wall_zone, position);
                    if (inside && !state->in_wall_zone) {
                        state->wall_count++;
                        if (state->wall_count >= 3) {
                            func_0BA578(-0xD);
                            Show(D_0023ABA0, -0xD);
                        }
                    }
                    state->in_wall_zone = inside;
                }
            }
            if (state->exploded) {
                inside = func_08B060(params->wall_zone, position);
                if (inside && !state->in_wall_zone) {
                    state->wrench_count++;
                    if (state->wrench_count >= 3) {
                        func_0BA578(-0x10);
                        Show(D_0023ABB8, -0x10);
                    }
                }
                state->in_wall_zone = inside;
            }
            state->sprout_state = sprout_state;
        }
    }
    if (params->launcher->state == 10)
        Show(D_0023ABD0, -0x12);
    weapon = hero->weapon;
    if (state->weapon != 0x34 && weapon == 0x34) {
        state->soil_count++;
        if (state->soil_count >= 3) {
            func_0BA578(-0x13);
            Show(D_0023ABE8, -0x13);
        }
    }
    state->weapon = weapon;
}
