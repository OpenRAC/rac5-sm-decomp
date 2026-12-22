/* RAC5 role
 * Symbol: func_042780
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
 * Evidence: func_05EB58 reports the end of a pose, func_042A18 and
 *   func_042A48 store the pose index and start it, and D_00124418 with
 *   D_00124420 holds the cooldown times. Which hero move this is, and the
 *   owner of the tracker record, are not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x042780; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x042780 */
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

extern Game *D_00104194;
extern const float D_00124418[];
extern const float D_00124420;
extern int D_00131510;
extern SkillTracker D_001375B0;

extern int func_05EB58(char *pose, int mode);
extern void func_0F7958(void);
extern int func_042A18(Hero *hero, unsigned int index, float blend, int first, int second, float rate);
extern int func_042A48(Hero *hero, float blend, unsigned int index);

static __inline__ int TrackerActive(void)
{
    return (unsigned char)(D_001375B0.step - 1) < 0x3F;
}

static __inline__ void CountPress(void)
{
    if (D_00131510 == 8) {
        if (TrackerActive()) {
            D_001375B0.count++;
        }
    }
}

static __inline__ void ResetPresses(void)
{
    if (D_00131510 == 8) {
        if (TrackerActive()) {
            D_001375B0.count = 0;
        }
    }
}

static __inline__ int TryRestart(Hero *hero)
{
    int restarted = 0;

    if (hero->cooldown == 0.0f) {
        unsigned int buttons = hero->buttons;

        if (D_00104194->control_mode == 2 ? buttons & 0x4100 : buttons & 0x4000) {
            restarted = 1;
            hero->level = 2;
            hero->cooldown = D_00124420;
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

void func_042780(Hero *hero)
{
    int restarted;
    int finished;

    if (hero->pose_index - 0x55 < 2) {
        restarted = TryRestart(hero);
        finished = func_05EB58(hero->pose, 0);
        if (finished || restarted) {
            if (hero->pose_index == 0x55) {
                hero->pose_index = 0x57;
            } else {
                hero->pose_index = 0x58;
            }
            if (finished) {
                func_042A48(hero, 0.0f, hero->pose_index);
            } else {
                ((void (*)(void *effect))func_0F7958)(hero->effect);
                func_042A18(hero, hero->pose_index, 0.15f, 0, 1, 0.0f);
            }
        }
    } else {
        TryRestart(hero);
        if (func_05EB58(hero->pose, 0)) {
            if (hero->cooldown == 0.0f) {
                ResetPresses();
                hero->cooldown = D_00124418[hero->level];
                hero->level = MinUnsigned(hero->level + 1, 2);
            }
            hero->next_state = 0x47;
        }
    }
}
