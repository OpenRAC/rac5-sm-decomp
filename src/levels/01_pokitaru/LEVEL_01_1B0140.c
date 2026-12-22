/* RAC5 role
 * Symbol: func_1B0140
 * Name: UpdateLevelSkillPoints
 * Kind: descriptive
 * Subsystem: Skill points / Level 1
 * Confidence: high
 * Behavior: Runs a three-state machine for two area challenges. In the idle
 *   state it starts the first challenge when the hero enters its start volume
 *   and records the time, or the second one, as long as the skill point is not
 *   yet awarded. The first is won by reaching the finish volume in less than
 *   0xAC8 time units and dropped on timeout or in the cancel volume; the
 *   second is won by reaching its finish volume without the failure byte being
 *   set. A third skill point is awarded when a counter reaches 26.
 * Evidence: The class callback table names this body SkillPoint_L01::update.
 *   func_0274B0 reads and func_0274D0 sets a bit of table entry 0x77,
 *   func_084708 is the point-in-volume test and D_00230F30 holds the start
 *   time, the failure byte and the counter. The conditions behind the byte and
 *   the counter are set elsewhere.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1B0140; one complete USA placement
 */

/* LEVEL_01.REL:0x1B0140 */
struct TriggerVolume;

typedef struct Hero {
    char pad_00[0x30];
    float pos[3];
} Hero;

typedef struct Game {
    char pad_00[0x59C];
    Hero *hero;
} Game;

typedef struct Volumes {
    const struct TriggerVolume *startA;
    const struct TriggerVolume *cancelA;
    const struct TriggerVolume *finishA;
    const struct TriggerVolume *startB;
    const struct TriggerVolume *cancelB;
    const struct TriggerVolume *finishB;
} Volumes;

typedef struct Obj {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    Volumes *volumes;
} Obj;

typedef struct Progress {
    unsigned int startTime;
    unsigned char failed;
    char pad_05[3];
    unsigned char count;
} Progress;

extern Game D_00235140;
extern unsigned int D_001F3FB8;
extern Progress D_00230F30;
extern char D_00227218[];

extern unsigned int func_0274B0(int index, unsigned int bit);
extern void func_0274D0(int index, unsigned char value, unsigned char bit);
extern int func_084708(const struct TriggerVolume *volume, const float *point);
extern void func_0B8F68(void *first, void *second);

#define AWARD(which) \
    do { \
        func_0B8F68(D_00227218, (void *)0x2B8); \
        func_0274D0(0x77, 0xFF, which); \
    } while (0)

void func_1B0140(Obj *o)
{
    Volumes *volumes;
    Game *game;

    volumes = o->volumes;
    game = &D_00235140;
    switch (o->state) {
    case 0:
        if (func_0274B0(0x77, 0) == 0 && func_084708(volumes->startA, game->hero->pos) != 0) {
            D_00230F30.startTime = D_001F3FB8;
            o->state = 1;
        } else if (func_0274B0(0x77, 1) == 0 && func_084708(volumes->startB, game->hero->pos) != 0) {
            D_00230F30.startTime = D_001F3FB8;
            D_00230F30.failed = 0;
            o->state = 2;
        }
        break;
    case 1:
        if (func_084708(volumes->finishA, game->hero->pos) != 0 && D_001F3FB8 - D_00230F30.startTime < 0xAC8) {
            AWARD(0);
            o->state = 0;
        }
        if (D_001F3FB8 - D_00230F30.startTime >= 0xAC8 || func_084708(volumes->cancelA, game->hero->pos) != 0)
            o->state = 0;
        break;
    case 2:
        if (func_084708(volumes->finishB, game->hero->pos) != 0 && D_00230F30.failed == 0) {
            AWARD(1);
            o->state = 0;
        } else if (D_00230F30.failed != 0 || func_084708(volumes->cancelB, game->hero->pos) != 0) {
            o->state = 0;
        }
        break;
    }
    if (func_0274B0(0x77, 2) == 0 && D_00230F30.count >= 0x1A)
        AWARD(2);
}
