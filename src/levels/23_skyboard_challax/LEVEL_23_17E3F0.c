/* RAC5 role
 * Symbol: func_17E3F0
 * Name: UpdateAirboardHints
 * Kind: descriptive
 * Subsystem: Skyboard / Tutorial hints
 * Confidence: high
 * Behavior: Shows the tutorial hints of the airboard and counts them in the
 *   saved flags. The basic hint is shown once at the start and up to four
 *   times after a basic event, the boost hint up to four times after a boost
 *   event. Collected items are added to a pending counter that is limited to
 *   15; while it is larger than the number of collect hints shown, that hint
 *   is shown again. The flight supplement hint follows when no other hint is
 *   active, at most twice and never more often than the basic hint.
 * Evidence: The four strings at D_001F4A28, D_001F4A40, D_001F4A58 and
 *   D_001F4A70 are ht_airboard_basic, ht_airboard_boost, ht_airboard_collect
 *   and ht_airboard_fly_supplement. func_025160 and func_0251D8 read and write
 *   masked bytes of the save flag table. Who sets the pending bytes at 0xB7,
 *   0xB9 and 0xBA of the state is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x17E3F0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x17E3F0 */
typedef struct {
    char pad00[0xB7];
    unsigned char basic_pending;
    char padB8;
    unsigned char boost_pending;
    unsigned char collect_pending;
} Tutorial;

typedef struct {
    char pad00[0x45];
    unsigned char state;
    char pad46[0x12];
    Tutorial *tutorial;
} Actor;

extern char D_001F4A28[];
extern char D_001F4A40[];
extern char D_001F4A58[];
extern char D_001F4A70[];

extern unsigned char func_025160(int index, unsigned char mask);
extern void func_0251D8(int index, unsigned char set, unsigned char clear);
extern int func_0AA340(int hint);
extern int func_0AAA18(char *line, int hint, unsigned int duration);
extern int func_0AB150(void);

/* Shows a hint line without a time limit. */
#define SHOW_HINT(line, hint) do { func_0AAA18((line), (hint), 0xFFFFFFFF); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 16 bytes shorter */

static __inline__ void LimitTo(unsigned char *value, unsigned char limit)
{
    if (*value > limit) {
        *value = limit;
    }
}

void func_17E3F0(Actor *actor)
{
    Tutorial *tutorial = actor->tutorial;
    unsigned char basic = func_025160(0x8C, 0xFF);
    unsigned char boost;
    unsigned char pending;
    unsigned char collect;
    unsigned char supplement;

    if (basic == 0) {
        if (actor->state == 3 && !func_0AA340(-0x8B)) {
            SHOW_HINT(D_001F4A28, -0x8B);
            func_0251D8(0x8C, 1, 0xFF);
        }
    } else if (basic < 4 && tutorial->basic_pending) {
        SHOW_HINT(D_001F4A28, -0x8B);
        basic++;
        func_0251D8(0x8C, basic, 0xFF);
        tutorial->basic_pending = 0;
    }

    boost = func_025160(0x8D, 0xFF);
    if (boost < 4 && tutorial->boost_pending) {
        SHOW_HINT(D_001F4A40, -0x8C);
        func_0251D8(0x8D, boost + 1, 0xFF);
        tutorial->boost_pending = 0;
    }

    pending = func_025160(0x8E, 0xF0) >> 4;
    if (tutorial->collect_pending) {
        pending += tutorial->collect_pending;
        tutorial->collect_pending = 0;
        LimitTo(&pending, 15);
        func_0251D8(0x8E, pending << 4, 0xF0);
    }

    collect = func_025160(0x8E, 0xF);
    if (collect < 4 && collect < pending) {
        SHOW_HINT(D_001F4A58, -0x8D);
        func_0251D8(0x8E, collect + 1, 0xF);
        func_0251D8(0x8E, 0, 0xF0);
    }

    supplement = func_025160(0x8F, 0xFF);
    if (!func_0AB150() && supplement < basic && supplement < 2) {
        SHOW_HINT(D_001F4A70, -0x8E);
        func_0251D8(0x8F, basic, 0xFF);
    }
}
