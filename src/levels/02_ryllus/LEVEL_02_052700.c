/* RAC5 role
 * Symbol: func_052700
 * Name: UpdateRestartableMove
 * Kind: inferred
 * Subsystem: Hero / Move states
 * Confidence: medium
 * Behavior: While the cooldown is zero, a press of the bound button (bit 14,
 *   or bits 8 and 14 in control mode 2) sets the level to 2, restarts the
 *   cooldown and counts the press for a level 8 tracker. In poses 0x55 and
 *   0x56 the end of the pose or such a press moves on to pose 0x57 or 0x58,
 *   with a short blend and an effect stop when it was cut short. In the other
 *   poses the end of the pose loads the cooldown from a table by level, raises
 *   the level to at most 2, clears the press count when the cooldown was zero,
 *   and sets the follow-up state to 0x47.
 * Evidence: func_0833A0 reports the end of a pose, func_052998 and
 *   func_0529C8 store the pose index and start it, and D_00223338 with
 *   D_00223340 holds the cooldown times. Which hero move this is, and the
 *   owner of the tracker record, are not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x052700; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x052700 */
typedef struct {
    char pad_00[0x24];
    int control_mode;
} Game;

typedef struct {
    char pad_000[0xD8];
    unsigned int buttons;
    char pad_0DC[0x26];
    short next_state;
    char pad_104[0x58];
    float cooldown;
    unsigned int level;
    char pad_164[0x1D0];
    void *effect;
    char pad_338[0x34];
    unsigned int pose_index;
    char pad_370[0x22C];
    char *pose;
} Hero;

typedef struct {
    char pad_00[0x0A];
    unsigned char count;
    char pad_0B[0x03];
    unsigned char step;
} SkillTracker;

extern Game *D_00208C2C;
extern const float D_00223338[];
extern const float D_00223340;
extern int D_0022F770;
extern SkillTracker D_00248430;

extern int func_0833A0(char *pose, int mode);
extern void func_13C1D0(void);
extern int func_052998(Hero *hero, unsigned int index, float blend, int first, int second, float rate);
extern int func_0529C8(Hero *hero, float blend, unsigned int index);

static __inline__ int TrackerActive(void)
{
    return (unsigned char)(D_00248430.step - 1) < 0x3F;
}

static __inline__ void CountPress(void)
{
    if (D_0022F770 == 8) {
        if (TrackerActive()) {
            D_00248430.count++;
        }
    }
}

static __inline__ void ResetPresses(void)
{
    if (D_0022F770 == 8) {
        if (TrackerActive()) {
            D_00248430.count = 0;
        }
    }
}

static __inline__ int TryRestart(Hero *hero)
{
    int restarted = 0;

    if (hero->cooldown == 0.0f) {
        unsigned int buttons = hero->buttons;

        if (D_00208C2C->control_mode == 2 ? buttons & 0x4100 : buttons & 0x4000) {
            restarted = 1;
            hero->level = 2;
            hero->cooldown = D_00223340;
            CountPress();
        }
    }
    return restarted;
}

static __inline__ unsigned int *MinRef(unsigned int *a, unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int MinUnsigned(unsigned int a, unsigned int b)
{
    return *MinRef(&a, &b);
}

void func_052700(Hero *hero)
{
    int restarted;
    int finished;

    if (hero->pose_index - 0x55 < 2) {
        restarted = TryRestart(hero);
        finished = func_0833A0(hero->pose, 0);
        if (finished || restarted) {
            if (hero->pose_index == 0x55) {
                hero->pose_index = 0x57;
            } else {
                hero->pose_index = 0x58;
            }
            if (finished) {
                func_0529C8(hero, 0.0f, hero->pose_index);
            } else {
                ((void (*)(void *effect))func_13C1D0)(hero->effect);
                func_052998(hero, hero->pose_index, 0.15f, 0, 1, 0.0f);
            }
        }
    } else {
        TryRestart(hero);
        if (func_0833A0(hero->pose, 0)) {
            if (hero->cooldown == 0.0f) {
                ResetPresses();
                hero->cooldown = D_00223338[hero->level];
                hero->level = MinUnsigned(hero->level + 1, 2);
            }
            hero->next_state = 0x47;
        }
    }
}
