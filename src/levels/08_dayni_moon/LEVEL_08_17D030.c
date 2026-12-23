/* RAC5 role
 * Symbol: func_17D030
 * Name: UpdateDestructionDerby
 * Kind: descriptive
 * Subsystem: Metalis / Destruction derby
 * Confidence: medium
 * Behavior: State machine of the derby controller, driven by the byte at
 *   0x45. State 1 saves the hero position, closes or opens the door through
 *   func_1F9E28, starts the movie if it has not been seen and goes to state 7.
 *   State 7 waits for the result of func_17D340 and goes on to state 8 with a
 *   30 tick timer or to state 4 or 5, and state 8 counts that timer down to
 *   state 3 with 90 ticks. State 6 opens the door again, passes the arena
 *   objects to func_08A858, restores the hero position and goes to state 2.
 *   The other states do nothing.
 * Evidence: The body is DestructionDerby::update in the class table.
 *   func_027B50 is the seen test for a movie bit of the level, func_027038
 *   starts a movie with a start callback, and D_002843D0 + 0x96C is copied to
 *   D_003E54A8 in state 1 and back in state 6. Whether func_1F9E28 opens or
 *   closes the door for 1, and what result 1 and 2 mean, is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x17D030; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x17D030 */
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

extern struct Game D_002843D0;
extern struct Position D_003E54A8;
extern int D_00264470;
extern void func_17CF38(void *context);
extern void func_1F9E28(struct Group *door, int open);
extern void func_0411A8(void *value);
extern unsigned int func_027B50(int index, unsigned int bit);
extern void func_027038(int movie, int a, void (*done)(void), void (*start)(void *context), void *context, int e, int f);
extern int func_17D340(struct Moby *moby);
extern void func_026EE0(void);
extern void func_025D18(void);
extern void func_08A858(struct Moby *moby);
extern void func_0BDF38(void);
extern void func_0BC880(void);
extern void func_0BD5A0(void);
extern void func_08FE38(unsigned int value);

static inline void SaveHeroPosition(struct Game *game)
{
    D_003E54A8 = game->position;
}

static inline int IsMovieSeen(int movie)
{
    int level = D_00264470;

    if (level == 22) {
        level = 3;
    } else if (level == 23) {
        level = 6;
    }
    return func_027B50(level * 2 + 2, (unsigned char)movie);
}

void func_17D030(struct Moby *moby)
{
    struct Vars *vars = moby->vars;
    struct Group *group;
    struct Data *data;
    unsigned int count;
    unsigned int i;

    switch (moby->state) {
    case 1:
        vars = moby->vars;
        SaveHeroPosition(&D_002843D0);
        func_1F9E28(vars->door, 1);
        func_0411A8(0);
        moby->state = 7;
        if (vars->movie >= 0 && !IsMovieSeen(vars->movie)) {
            func_027038(vars->movie, 0, 0, func_17CF38, 0, vars->skip, 1);
        }
        break;
    case 7:
        moby->result = func_17D340(moby);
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
                func_026EE0();
            } else {
                func_025D18();
            }
        }
        vars = moby->vars;
        func_1F9E28(vars->door, 0);
        data = vars->door->data;
        data->field44 = 0;
        data->field45 = 0;
        group = vars->group;
        if (group != 0) {
            count = group->count;
            for (i = 0; i < count; i++) {
                struct Moby **member = group->members;

                member += i;
                func_08A858(*member);
            }
        }
        moby->state = 2;
        D_002843D0.position = D_003E54A8;
        func_0BDF38();
        func_0BC880();
        func_0BD5A0();
        func_0411A8((void *)1);
        func_08FE38(2);
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 5:
        break;
    }
}
