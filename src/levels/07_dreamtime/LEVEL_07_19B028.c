/* RAC5 role
 * Symbol: func_19B028
 * Name: Lvl07HelpUpdate
 * Kind: descriptive
 * Subsystem: Dreamtime / Help lines
 * Confidence: high
 * Behavior: Plays the spoken help lines of the level, each under its own
 *   condition. With gadget 0x12 owned it plays one line when the hero stands
 *   in the start volume, another when the hero has left it for 10 seconds, and
 *   a third after 30 seconds or when a watched object reaches state 2; without
 *   the gadget it shows message 0x300 at the locked volume. Two further lines
 *   follow when other watched objects are in given states or when mission bit
 *   2 of index 0x32 is set, each after 30 seconds. Flag bits remember which
 *   lines are still wanted.
 * Evidence: This is the update slot of the Lvl07Help class. func_086800
 *   tests a point against a volume, func_0B55C0 tells whether a line was
 *   already played, func_0B5C98 plays one and func_0D8FB0 shows a message.
 *   That func_025490 tests ownership of gadget 0x12 is inferred from its table
 *   lookup.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19B028; one complete USA placement
 */

/* LEVEL_07.REL:0x19B028 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0x30];
    Vec4 pos;
    char pad40[0x960];
    int mode;
} Hero;

typedef struct {
    char pad00[0x45];
    unsigned char state;
} Actor;

typedef struct {
    void *startVolume;
    Actor *second;
    char pad08[8];
    Actor *third;
    Actor *fourth;
    void *endVolume;
    void *lockedVolume;
} Setup;

typedef struct {
    unsigned int flags;
    float startTime;
    float leaveTime;
    float secondTime;
    float thirdTime;
    float endTime;
} State;

typedef struct {
    char pad00[0xC];
    Actor *actor;
} Holder;

typedef struct {
    char pad00[0x54];
    Setup *setup;
    State *state;
} Object;

extern Hero D_0024AA40;
extern Holder *D_0021D05C;
extern char D_00239428[];
extern char D_00239440[];
extern char D_00239458[];
extern char D_00239470[];
extern char D_00239488[];

extern int func_025490(int category, int selector);
extern int func_086800(const void *volume, const float *point);
extern char *func_1354B0(int key);
extern void func_0D8FB0(int mode, const char *text, const char *first_option, const char *second_option);
extern int func_0B5C98(char *line, int index, unsigned int flags);
extern int func_0B5CC8(int index);
extern int func_0B55C0(int index);
extern unsigned int func_027810(int index, unsigned int bit);

#define PLAY_LINE(line, index)                        \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 8 bytes shorter */ \
        func_0B5C98((line), (index), 0xFFFFFFFF);     \
    } while (0)

static __inline__ float *HeroPosition(void)
{
    Hero *hero = &D_0024AA40;

    return &hero->pos.x;
}

void func_19B028(Object *o)
{
    Setup *setup = o->setup;
    State *state = o->state;

    if (func_025490(0x12, -1) != 0) {
        if (func_086800(setup->startVolume, HeroPosition()) != 0) {
            state->startTime += 0.033333335f;
            if (60.0f <= state->startTime) {
                func_0B5CC8(-0x40);
                state->startTime = 0.0f;
            }
            if (func_0B55C0(-0x40) == 0) {
                PLAY_LINE(D_00239428, -0x40);
                state->flags |= 3;
                state->leaveTime = 0.0f;
                state->secondTime = 0.0f;
            }
        } else if (state->flags & 1) {
            if (D_0024AA40.mode == 0x12) {
                state->flags &= ~1;
                return;
            }
            state->leaveTime += 0.033333335f;
            if (10.0f <= state->leaveTime)
                PLAY_LINE(D_00239440, -0x41);
        }
        if (func_0B55C0(-0x42) == 0 && (state->flags & 2)) {
            state->secondTime += 0.033333335f;
            if (30.0f <= state->secondTime || setup->second->state == 2)
                PLAY_LINE(D_00239458, -0x42);
        }
    } else {
        if (func_086800(setup->lockedVolume, HeroPosition()) != 0)
            func_0D8FB0(0, func_1354B0(0x300), 0, 0);
    }
    if (func_0B55C0(-0x45) == 0 && setup->third->state == 10 && !(state->flags & 4) && setup->fourth->state == 0) {
        if (D_0021D05C->actor->state == 2)
            state->thirdTime = 0.0f;
        state->thirdTime += 0.033333335f;
        if (30.0f <= state->thirdTime)
            PLAY_LINE(D_00239470, -0x45);
    }
    if (func_027810(0x32, 2) != 0 && func_0B55C0(-0x46) == 0 && !(state->flags & 4)) {
        if (func_086800(setup->endVolume, HeroPosition()) != 0)
            state->flags |= 4;
        state->endTime += 0.033333335f;
        if (30.0f <= state->endTime)
            PLAY_LINE(D_00239488, -0x46);
    }
}
