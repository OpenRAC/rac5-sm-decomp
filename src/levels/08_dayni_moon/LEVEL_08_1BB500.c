/* RAC5 role
 * Symbol: func_1BB500
 * Name: UpdateMicrobotToss
 * Kind: recovered
 * Subsystem: Level 04 / MicrobotToss
 * Confidence: medium
 * Behavior: Runs one frame of the microbot toss round. State 1 starts it: it
 *   switches the arena on, clears flag 0x20 of two object lists, sets the icon
 *   of every player and becomes state 7. State 7 shows score and color of each
 *   player; when a player of class 0xDAC6B9D8 has reached the goal the state
 *   becomes 4, when another one has reached it the state becomes 3 with a
 *   timer of 30 and a skill point can be awarded. States 3, 4 and 7 keep the
 *   pool of tossed objects filled. State 6 closes the round: it removes all
 *   objects, resets the player count, releases a group and becomes state 2.
 * Evidence: The class callback table names this body MicrobotToss::update.
 *   The text next to the function is mt_got_a_skill_point and is passed to
 *   func_0C3E58 when the tracker D_002801B0 is active with a count of 0.
 *   func_1F9E28 switches the arena, func_1BBB18 refills the pool, func_0BD370
 *   and func_0BD1B0 store score and color. Which class is the player follows
 *   only from the two outcomes.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1BB500; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1BB500 */
typedef struct Obj Obj;

typedef struct {
    char pad_00[0x24];
    unsigned int hash;
} Class;

typedef struct {
    int unknown_00;
    int kind;
} Vars;

typedef struct {
    char pad_00[0xE4];
    unsigned int score;
} Score;

struct Obj {
    char pad_00[0x40];
    Class *class_40;
    char pad_44[0x10];
    Vars *vars;
    Score *score;
    char pad_5C[8];
    union {
        unsigned int all;
        struct {
            unsigned int low : 5;
            unsigned int hidden : 1;
        } bits;
    } flags;
};

typedef struct {
    Obj *o;
    void *callback;
} Player;

typedef struct {
    Player players[8];
    Obj **local;
    unsigned char count;
    unsigned char unknown_45;
} ArenaState;

typedef struct {
    char pad_00[0x54];
    Obj **members;
    ArenaState *state;
} Arena;

typedef struct {
    char pad_00[0x45];
    unsigned char count;
    char pad_46[0xE];
    struct {
        Obj *items[1];
    } *members;
} Group;

typedef struct {
    Obj *first[4];
    Obj *second[4];
    Arena *arena;
    char pad_24[0xC];
    Group *group;
    unsigned int goal;
} Config;

typedef struct {
    Obj *items[24];
    char pad_60;
    unsigned char item_count;
    unsigned char first_count;
    unsigned char second_count;
} Data;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Config *config;
    Data *data;
    char pad_5C[0x14];
    float timer;
} Game;

typedef struct {
    char pad_00[8];
    unsigned char count;
    char pad_09[3];
    unsigned char active;
} Progress;

extern Game *D_00251E14;
extern const int D_00264470;
extern char D_00270BD0[];
extern int D_00270CE0[];
extern Progress D_002801B0;

extern unsigned int func_027AD8(int index, unsigned int bit);
extern void func_027AF8(int index, unsigned char value, unsigned char bit);
extern void func_0411A8(void *value);
extern void func_0845F8(Obj *o, int notify);
extern void func_084758(Obj *o);
extern void func_08A858(Obj *o);
extern void func_08FE38(unsigned int value);
extern void func_0BD1B0(int index, int value, unsigned int digits);
extern void func_0BD210(void);
extern void func_0BD340(int index, int value);
extern void func_0BD370(int index, int value);
extern void func_0C3E58(void *first, void *second);
extern void func_1BBB18(Game *game);
extern void func_1F9E28(Arena *arena, int on);

static __inline__ int TrackerActive(void)
{
    return (unsigned char)(D_002801B0.active - 1) < 0x3F;
}

static __inline__ void AwardSkill(void)
{
    if (TrackerActive() && D_002801B0.count == 0) {
        func_0C3E58(D_00270BD0, (void *)0x2B8);
        func_027AF8(0x78, 0xFF, 4);
        D_002801B0.active = 0x40;
    }
}

static __inline__ void ShowScore(int index, unsigned int score, int color)
{
    func_0BD370(index, score);
    func_0BD1B0(index, color, 3);
}

static __inline__ void ShowIcons(Arena *arena)
{
    unsigned int count = arena->state->count;
    unsigned int i;

    for (i = 0; i < count; i++) {
        Obj *o = arena->state->players[i].o;
        Obj *local = arena->state->local ? *arena->state->local : 0;

        if (o == local) {
            func_0BD340(i, 0x23);
        } else {
            switch (o->vars->kind) {
            case 0:
                func_0BD340(i, 0x24);
                break;
            case 1:
                func_0BD340(i, 0x25);
                break;
            case 2:
                func_0BD340(i, 0x26);
                break;
            default:
                func_0BD340(i, 0x23);
                break;
            }
        }
    }
}

void func_1BB500(Game *game)
{
    Data *data = game->data;

    switch (game->state) {
    case 0:
    case 2:
    case 5:
        break;
    case 1: {
        Config *config = game->config;
        unsigned int i;
        unsigned int j;

        func_1F9E28(config->arena, 1);
        for (i = 0; i < data->first_count; i++)
            config->first[i]->flags.bits.hidden = 0;
        for (j = 0; j < data->second_count; j++)
            config->second[j]->flags.bits.hidden = 0;
        ShowIcons(config->arena);
        func_0411A8(0);
        game->state = 7;
        D_00251E14 = game;
        if (D_00264470 == 4 && func_027AD8(0x78, 4) == 0) {
            D_002801B0.active = 1;
            D_002801B0.count = 0;
        }
    }
        /* fall through */
    case 7: {
        Config *config = game->config;
        Arena *arena = config->arena;
        unsigned int count = arena->state->count;
        unsigned int i;

        for (i = 0; i < count; i++) {
            Obj *o = arena->state->players[i].o;
            unsigned int score = o->score->score;
            int color;

            if (o->class_40->hash == 0xDAC6B9D8)
                color = D_00270CE0[o->vars->kind];
            else
                color = D_00270CE0[3];
            if (score >= config->goal && o->class_40->hash == 0xDAC6B9D8) {
                game->state = 4;
            } else if (score >= config->goal) {
                /* an object of another class reached the goal: show its score and stop here */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                    game->state = 3;
                    game->timer = 30.0f;
                    ShowScore(i, score, color);
                    if (D_00264470 == 4) {
                        AwardSkill();
                    }
                } while (0);
                return;
            }
            ShowScore(i, score, color);
        }
    }
        /* fall through */
    case 3:
    case 4:
        func_1BBB18(game);
        break;
    case 6: {
        Config *config = game->config;
        ArenaState *state;
        Group *group;
        unsigned int i;

        func_1BBB18(game);
        func_1F9E28(config->arena, 0);
        for (i = 0; i < data->item_count; i++) {
            Obj *o = data->items[i];

            func_0845F8(o, 1);
            if ((o->flags.all & 6) != 0)
                func_084758(o);
        }
        data->item_count = 0;
        state = config->arena->state;
        state->count = 0;
        state->unknown_45 = 0;
        group = config->group;
        if (group != 0) {
            unsigned int count = group->count;
            unsigned int j;

            for (j = 0; j < count; j++)
                func_08A858(group->members->items[j]);
        }
        if (D_00251E14 == game)
            D_00251E14 = 0;
        func_0BD210();
        game->state = 2;
        func_0411A8((void *)1);
        func_08FE38(2);
        break;
    }
    }
}
