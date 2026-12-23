/* RAC5 role
 * Symbol: func_1AA6A0
 * Name: SkillPointL05_Update
 * Kind: descriptive
 * Subsystem: Progress / Skill points
 * Confidence: high
 * Behavior: Advances two independent skill point trackers stored in the
 *   global step bytes. The timed tracker starts its clock when the flag word
 *   of one linked object matches a pattern, expires after 1351 ticks (step
 *   0x80), and is awarded when a second object is in state 1 before that. The
 *   other tracker arms when a third object reaches state 4 or later with its
 *   failure mark cleared, is awarded at state 11, and is lost when the mark is
 *   set.
 * Evidence: The body is the update slot of SkillPoint_L05. Both awards pass
 *   the string mt_got_a_skill_point (D_00214468) and message 0x2B8 to
 *   func_0B7510 and set a bit in the progress table through func_026210. The
 *   three linked objects are not identified.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x1AA6A0; one complete USA placement
 */

/* LEVEL_05.REL:0x1AA6A0 */
typedef struct {
    char pad_00[0x44];
    unsigned int flags;
} Starter;

typedef struct {
    char pad_00[0x45];
    unsigned char state;
} Actor;

typedef struct {
    Starter *starter;
    Actor *timed;
    Actor *clean;
} State;

typedef struct {
    char pad_00[0x54];
    State *state;
} Obj;

typedef struct {
    unsigned int start_time;
    unsigned char failed;
    char pad_05[0x07];
    unsigned char clean_step;
    unsigned char timed_step;
} SkillPoints;

extern SkillPoints D_0021CC30;
extern unsigned int D_001E3338;
extern char D_00214468[];

extern void func_0B7510(void *first, void *second);
extern void func_026210(int index, unsigned char value, unsigned char bit);

static __inline__ void AwardSkillPoint(int bit)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
        func_0B7510(D_00214468, (void *)0x2B8);
        func_026210(0x79, 0xFF, bit);
    } while (0);
}

void func_1AA6A0(Obj *obj)
{
    State *state = obj->state;

    switch (D_0021CC30.timed_step) {
    case 0:
        break;
    case 1:
        if ((state->starter->flags & 0xFFFF00) == 0x10100) {
            D_0021CC30.timed_step = 2;
            D_0021CC30.start_time = D_001E3338;
        }
        break;
    case 2:
        if (D_001E3338 - D_0021CC30.start_time >= 0x547) {
            D_0021CC30.timed_step = 0x80;
        } else if (state->timed->state == 1) {
            AwardSkillPoint(1);
            D_0021CC30.timed_step = 0x40;
        }
        break;
    case 0x40:
    case 0x80:
        break;
    }
    switch (D_0021CC30.clean_step) {
    case 0:
        break;
    case 1:
        if (state->clean->state >= 4) {
            D_0021CC30.clean_step = 2;
            D_0021CC30.failed = 0;
        }
        break;
    case 2:
        if (D_0021CC30.failed != 0) {
            D_0021CC30.clean_step = 0x80;
        } else if (state->clean->state == 0xB) {
            AwardSkillPoint(0);
            D_0021CC30.clean_step = 0x40;
        }
        break;
    case 0x40:
    case 0x80:
        break;
    }
}
