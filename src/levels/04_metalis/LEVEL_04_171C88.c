/* RAC5 role
 * Symbol: func_171C88
 * Name: UpdateDestructionDerby
 * Kind: descriptive
 * Subsystem: Metalis / Destruction derby
 * Confidence: medium
 * Behavior: State machine of the derby controller, driven by the byte at
 *   0x45. State 1 saves the hero position, closes or opens the door through
 *   func_1D4EA8, starts the movie if it has not been seen and goes to state 7.
 *   State 7 waits for the result of func_171F98 and goes on to state 8 with a
 *   30 tick timer or to state 4 or 5, and state 8 counts that timer down to
 *   state 3 with 90 ticks. State 6 opens the door again, passes the arena
 *   objects to func_085CC8, restores the hero position and goes to state 2.
 *   The other states do nothing.
 * Evidence: The body is DestructionDerby::update in the class table.
 *   func_0271B8 is the seen test for a movie bit of the level, func_026438
 *   starts a movie with a start callback, and D_0024F950 + 0x96C is copied to
 *   D_003AFF70 in state 1 and back in state 6. Whether func_1D4EA8 opens or
 *   closes the door for 1, and what result 1 and 2 mean, is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x171C88; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x171C88 */
struct Data {
    char pad00[0x44];
    unsigned char field44;
    unsigned char field45;
};

struct Group {
    char pad00[0x45];
    unsigned char count;
    char pad46[0xE];
    struct Moby **members;
    struct Data *data;
};

struct Vars {
    struct Group *door;
    struct Group *group;
    int movie;
    int skip;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    unsigned char result;
    char pad47[0xD];
    struct Vars *vars;
    char pad58[0x18];
    float timer;
};

struct Position {
    int cell;
    float height;
};

struct Game {
    char pad000[0x96C];
    struct Position position;
};

extern struct Game D_0024F950;
extern struct Position D_003AFF70;
extern int D_00234170;
extern void func_171B90(void *context);
extern void func_1D4EA8(struct Group *door, int open);
extern void func_03DAC0(void *value);
extern unsigned int func_0271B8(int index, unsigned int bit);
extern void func_026438(int movie, int a, void (*done)(void), void (*start)(void *context), void *context, int e, int f);
extern int func_171F98(struct Moby *moby);
extern void func_0262E0(void);
extern void func_025118(void);
extern void func_085CC8(struct Moby *moby);
extern void func_0B8850(void);
extern void func_0B7198(void);
extern void func_0B7EB8(void);
extern void func_08B080(unsigned int value);

static inline void SaveHeroPosition(struct Game *game)
{
    D_003AFF70 = game->position;
}

static inline int IsMovieSeen(int movie)
{
    int level = D_00234170;

    if (level == 22) {
        level = 3;
    } else if (level == 23) {
        level = 6;
    }
    return func_0271B8(level * 2 + 2, (unsigned char)movie);
}

void func_171C88(struct Moby *moby)
{
    struct Vars *vars = moby->vars;
    struct Group *group;
    struct Data *data;
    unsigned int count;
    unsigned int i;

    switch (moby->state) {
    case 1:
        vars = moby->vars;
        SaveHeroPosition(&D_0024F950);
        func_1D4EA8(vars->door, 1);
        func_03DAC0(0);
        moby->state = 7;
        if (vars->movie >= 0 && !IsMovieSeen(vars->movie)) {
            func_026438(vars->movie, 0, 0, func_171B90, 0, vars->skip, 1);
        }
        break;
    case 7:
        moby->result = func_171F98(moby);
        if (moby->result == 1) {
            moby->state = 8;
            moby->timer = 30.0f;
        } else if (moby->result == 2) {
            if (vars->movie == -1 || IsMovieSeen(vars->movie)) {
                moby->state = 4;
            } else {
                moby->state = 5;
            }
        }
        break;
    case 8:
        moby->timer -= 1.0f;
        if (moby->timer <= 0.0f) {
            moby->state = 3;
            moby->timer = 90.0f;
        }
        break;
    case 6:
        if (vars->movie >= 0 && !IsMovieSeen(vars->movie)) {
            if (moby->result == 1) {
                func_0262E0();
            } else {
                func_025118();
            }
        }
        vars = moby->vars;
        func_1D4EA8(vars->door, 0);
        data = vars->door->data;
        data->field44 = 0;
        data->field45 = 0;
        group = vars->group;
        if (group != 0) {
            count = group->count;
            for (i = 0; i < count; i++) {
                struct Moby **member = group->members;

                member += i;
                func_085CC8(*member);
            }
        }
        moby->state = 2;
        D_0024F950.position = D_003AFF70;
        func_0B8850();
        func_0B7198();
        func_0B7EB8();
        func_03DAC0((void *)1);
        func_08B080(2);
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}
